#pragma once
#import <Metal/Metal.h>
#include <stdbool.h>

// Samples-passed counters stay on the GPU until copied into the guest report.
bool visibility_init(id<MTLDevice> device);
void visibility_reset(id<MTLCommandBuffer> commands);
void visibility_pass_descriptor(id<MTLCommandBuffer> commands, MTLRenderPassDescriptor *pass);
void visibility_pass_begin(id<MTLRenderCommandEncoder> encoder);
bool visibility_pass_needs_split(void);
void visibility_draw_begin(id<MTLRenderCommandEncoder> encoder);
void visibility_draw_end(id<MTLRenderCommandEncoder> encoder);
void visibility_pass_end(id<MTLCommandBuffer> commands);
void visibility_skipped_draw(void);
// Publish both fields on the GPU: a CPU timestamp written earlier can expose a stale sample count to polling code.
bool visibility_report(id<MTLCommandBuffer> commands, id<MTLBuffer> destination, NSUInteger offset, uint64_t timestamp);
uint64_t visibility_batch_count(void);
void visibility_shutdown(void);
