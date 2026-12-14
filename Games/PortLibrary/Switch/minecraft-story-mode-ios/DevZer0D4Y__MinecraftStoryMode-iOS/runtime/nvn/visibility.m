#import "visibility.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { VIS_RESET, VIS_SAMPLE, VIS_REPORT, VIS_SKIPPED, VIS_SLOTS = 8192 };
typedef struct {
    uint32_t op, slot;
    uint64_t offset, timestamp;
    uint32_t trace, skipped;
} VisEvent;
typedef struct { uint64_t serial; uint32_t skipped, pad; } VisTrace;
_Static_assert(sizeof(VisEvent) == 32, "Metal event layout");

static id<MTLDevice> vis_device;
static id<MTLComputePipelineState> resolve_pipeline;
static id<MTLBuffer> total, slots, report_destination;
static __weak id<MTLCommandBuffer> slot_commands;
static NSUInteger next_slot;
static bool active, attempted, force_visible;
bool mcsm_test_force_visible;
static uint64_t reports, batches;
static uint32_t missing;
static VisEvent *events;
static size_t event_count, event_capacity;
static VisTrace *traces;
static size_t trace_count, trace_capacity;

static void event(VisEvent value) {
    if (event_count == event_capacity) {
        event_capacity = event_capacity ? event_capacity * 2 : 256;
        events = realloc(events, event_capacity * sizeof *events);
        if (!events) abort();
    }
    events[event_count++] = value;
}

bool visibility_init(id<MTLDevice> device) {
    if (attempted) return resolve_pipeline && total && slots;
    attempted = true;
    vis_device = device;
    const char *mode = getenv("MCSM_VISIBILITY");
    force_visible = mode && !strcmp(mode, "force-visible");
    NSError *error = nil;
    NSString *source = @"#include <metal_stdlib>\nusing namespace metal;\n"
        "struct Event { uint op, slot; ulong offset, timestamp; uint trace, skipped; };\n"
        "kernel void resolve_samples(device const ulong *samples [[buffer(0)]], device ulong &total [[buffer(1)]], "
        "device const Event *events [[buffer(2)]], constant uint2 &control [[buffer(3)]], "
        "device ulong2 *reports [[buffer(4)]], device ulong2 *traces [[buffer(5)]]) {\n"
        " ulong sum = total;\n"
        " for (uint i = 0; i < control.x; i++) { Event e = events[i];\n"
        "  if (e.op == 0) sum = 0;\n"
        "  else if (e.op == 1) sum += samples[e.slot];\n"
        "  else if (e.op == 3) sum++;\n"
        "  else { if (control.y) sum += 65536ul; ulong2 result(sum, e.timestamp);\n"
        "   reports[e.offset / 16] = result; if (e.trace != 0xffffffffu) traces[e.trace] = result; }\n"
        " } total = sum;\n}\n";
    id<MTLLibrary> library = [device newLibraryWithSource:source options:nil error:&error];
    if (library) resolve_pipeline = [device newComputePipelineStateWithFunction:[library newFunctionWithName:@"resolve_samples"] error:&error];
    if (!resolve_pipeline) {
        fprintf(stderr, "[visibility] cannot compile counters: %s\n", error.localizedDescription.UTF8String);
        return false;
    }
    total = [device newBufferWithLength:256 options:MTLResourceStorageModePrivate];
    slots = [device newBufferWithLength:VIS_SLOTS * 8 options:MTLResourceStorageModeShared];
    if (total && slots) fprintf(stderr, "[visibility] batched GPU samples-passed counters enabled (%s; count and timestamp published together)\n",
                               force_visible ? "force-visible diagnostic" : "measured");
    return total && slots;
}

void visibility_reset(id<MTLCommandBuffer> commands) {
    (void)commands;
    if (!total) return;
    active = true;
    missing = 0;
    event((VisEvent){.op = VIS_RESET});
}

void visibility_pass_descriptor(id<MTLCommandBuffer> commands, MTLRenderPassDescriptor *pass) {
    if (!slots) return;
    if (slot_commands != commands || next_slot == VIS_SLOTS) {
        slots = [vis_device newBufferWithLength:VIS_SLOTS * 8 options:MTLResourceStorageModeShared];
        slot_commands = commands;
        next_slot = 0;
    }
    // Attach even before the first reset: a query may begin halfway through this pass.
    pass.visibilityResultBuffer = slots;
}

void visibility_pass_begin(id<MTLRenderCommandEncoder> encoder) { (void)encoder; }
bool visibility_pass_needs_split(void) { return active && next_slot == VIS_SLOTS; }

void visibility_draw_begin(id<MTLRenderCommandEncoder> encoder) {
    if (!active) return;
    if (next_slot == VIS_SLOTS) abort();  // caller checks before opening/binding the pass
    NSUInteger slot = next_slot++;
    ((uint64_t *)slots.contents)[slot] = 0;
    [encoder setVisibilityResultMode:MTLVisibilityResultModeCounting offset:slot * 8];
    event((VisEvent){.op = VIS_SAMPLE, .slot = (uint32_t)slot});
}

void visibility_draw_end(id<MTLRenderCommandEncoder> encoder) {
    if (active) [encoder setVisibilityResultMode:MTLVisibilityResultModeDisabled offset:0];
}

void visibility_skipped_draw(void) {
    if (!active) return;
    event((VisEvent){.op = VIS_SKIPPED});  // unavailable shaders cannot establish occlusion
    if (missing != UINT32_MAX) missing++;
}

bool visibility_report(id<MTLCommandBuffer> commands, id<MTLBuffer> destination, NSUInteger offset, uint64_t timestamp) {
    // Normal reports all go to the shared guest heap. A different destination
    // requests a batch boundary (rare reports outside that heap).
    if (report_destination && report_destination != destination) return false;
    if (!active) visibility_reset(commands);
    report_destination = destination;
    uint64_t serial = ++reports;
    uint32_t trace = UINT32_MAX;
    if (serial <= 8 || (serial & 4095) == 0) {
        if (trace_count == trace_capacity) {
            trace_capacity = trace_capacity ? trace_capacity * 2 : 16;
            traces = realloc(traces, trace_capacity * sizeof *traces);
            if (!traces) abort();
        }
        trace = (uint32_t)trace_count;
        traces[trace_count++] = (VisTrace){serial, missing, 0};
    }
    event((VisEvent){.op = VIS_REPORT, .offset = offset, .timestamp = timestamp, .trace = trace, .skipped = missing});
    missing = 0;
    return true;
}

void visibility_pass_end(id<MTLCommandBuffer> commands) {
    if (!event_count) return;
    // Reset/report boundaries select different per-draw slots without ending the
    // render pass. Replay their order in one GPU batch after the pass completes.
    id<MTLBuffer> metadata = [vis_device newBufferWithBytes:events length:event_count * sizeof *events options:MTLResourceStorageModeShared];
    id<MTLBuffer> trace_buffer = trace_count ? [vis_device newBufferWithLength:trace_count * 16 options:MTLResourceStorageModeShared] : nil;
    uint32_t control[2] = {(uint32_t)event_count, force_visible || mcsm_test_force_visible};
    id<MTLComputeCommandEncoder> compute = [commands computeCommandEncoder];
    [compute setComputePipelineState:resolve_pipeline];
    [compute setBuffer:slots offset:0 atIndex:0];
    [compute setBuffer:total offset:0 atIndex:1];
    [compute setBuffer:metadata offset:0 atIndex:2];
    [compute setBytes:control length:sizeof control atIndex:3];
    [compute setBuffer:report_destination ?: total offset:0 atIndex:4];
    [compute setBuffer:trace_buffer ?: total offset:0 atIndex:5];
    [compute dispatchThreads:MTLSizeMake(1, 1, 1) threadsPerThreadgroup:MTLSizeMake(1, 1, 1)];
    [compute endEncoding];
    if (trace_buffer) {
        NSData *info = [NSData dataWithBytes:traces length:trace_count * sizeof *traces];
        NSUInteger count = trace_count;
        [commands addCompletedHandler:^(id<MTLCommandBuffer> done) {
            if (done.status != MTLCommandBufferStatusCompleted) return;
            const uint64_t *values = trace_buffer.contents;
            const VisTrace *records = info.bytes;
            for (NSUInteger i = 0; i < count; i++)
                fprintf(stderr, "[visibility] report %llu samples %llu timestamp %llu skipped %u\n",
                        (unsigned long long)records[i].serial, (unsigned long long)values[i * 2],
                        (unsigned long long)values[i * 2 + 1], records[i].skipped);
        }];
    }
    event_count = trace_count = 0;
    report_destination = nil;
    batches++;
}

uint64_t visibility_batch_count(void) { return batches; }

void visibility_shutdown(void) {
    active = false;
    missing = 0;
    slots = [vis_device newBufferWithLength:VIS_SLOTS * 8 options:MTLResourceStorageModeShared];
    report_destination = nil;
    slot_commands = nil;
    next_slot = event_count = trace_count = 0;
    reports = batches = 0;
}
