// A replay's video on macOS and iOS (port/include/port/video_export.h): AVFoundation's AVAssetWriter, with the
// system's H.264 (VideoToolbox, the hardware encoder) and AAC encoders, into an MP4. No codec is shipped with
// Paper Cut (docs/THIRD_PARTY.md). The frames go in as BGRA pixel buffers (the writer makes them YUV), the sound
// as 48 kHz 16-bit stereo PCM; all on the export's own thread, which waits while an input isn't ready for more
// (the inputs aren't real-time: nothing is dropped).
#import <AVFoundation/AVFoundation.h>
#import <CoreMedia/CoreMedia.h>
#import <CoreVideo/CoreVideo.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "port/video_export.h"

@interface PortVideoWriter : NSObject
@property(nonatomic, strong) AVAssetWriter* writer;
@property(nonatomic, strong) AVAssetWriterInput* videoInput;
@property(nonatomic, strong) AVAssetWriterInputPixelBufferAdaptor* adaptor;
@property(nonatomic, strong) AVAssetWriterInput* audioInput;
@property(nonatomic, copy) NSString* path;
@property(nonatomic) int width;
@property(nonatomic) int height;
@property(nonatomic) int fps;
@property(nonatomic) long long audioFrames;
@property(nonatomic) CMAudioFormatDescriptionRef audioFormat; // (CF: released in dealloc)
@end

@implementation PortVideoWriter
- (void)dealloc {
    if (_audioFormat != NULL) {
        CFRelease(_audioFormat);
    }
}
@end

static void say(char* err, size_t errSize, const char* what, NSError* error) {
    if (err != NULL && errSize > 0) {
        snprintf(err, errSize, "AVFoundation: %s%s%s", what, error != nil ? ": " : "",
                 error != nil ? error.localizedDescription.UTF8String : "");
    }
}

/* an input ready for more, waited for (up to 10 s: a writer that stopped says so instead of hanging) */
static int ready(PortVideoWriter* w, AVAssetWriterInput* input) {
    int waited = 0;
    while (!input.readyForMoreMediaData) {
        if (w.writer.status != AVAssetWriterStatusWriting || waited++ > 10000) {
            printf("[video] AVFoundation: the writer stopped taking %s (%s)\n",
                   input == w.videoInput ? "frames" : "sound",
                   w.writer.error != nil ? w.writer.error.localizedDescription.UTF8String : "no reason given");
            return 0;
        }
        usleep(1000);
    }
    return 1;
}

static int appleVideo(void* self, const unsigned char* rgba, unsigned index) {
    @autoreleasepool {
        PortVideoWriter* w = (__bridge PortVideoWriter*)self;
        CVPixelBufferRef pixels = NULL;
        size_t y, x, stride;
        unsigned char* base;
        BOOL ok;
        if (!ready(w, w.videoInput)) {
            return 0;
        }
        if (w.adaptor.pixelBufferPool == NULL ||
            CVPixelBufferPoolCreatePixelBuffer(kCFAllocatorDefault, w.adaptor.pixelBufferPool, &pixels) !=
                kCVReturnSuccess) {
            printf("[video] AVFoundation: no pixel buffer for frame %u\n", index);
            return 0;
        }
        CVPixelBufferLockBaseAddress(pixels, 0);
        base = (unsigned char*)CVPixelBufferGetBaseAddress(pixels);
        stride = CVPixelBufferGetBytesPerRow(pixels);
        for (y = 0; y < (size_t)w.height; y++) {
            const unsigned char* src = rgba + y * (size_t)w.width * 4;
            unsigned char* dst = base + y * stride;
            for (x = 0; x < (size_t)w.width; x++) {
                dst[x * 4 + 0] = src[x * 4 + 2];
                dst[x * 4 + 1] = src[x * 4 + 1];
                dst[x * 4 + 2] = src[x * 4 + 0];
                dst[x * 4 + 3] = 255;
            }
        }
        CVPixelBufferUnlockBaseAddress(pixels, 0);
        ok = [w.adaptor appendPixelBuffer:pixels withPresentationTime:CMTimeMake((int64_t)index, w.fps)];
        CVPixelBufferRelease(pixels);
        if (!ok) {
            printf("[video] AVFoundation: frame %u not written\n", index);
        }
        return ok ? 1 : 0;
    }
}

static int appleAudio(void* self, const short* stereo, unsigned frames) {
    @autoreleasepool {
        PortVideoWriter* w = (__bridge PortVideoWriter*)self;
        CMBlockBufferRef block = NULL;
        CMSampleBufferRef sample = NULL;
        const size_t bytes = (size_t)frames * 4;
        BOOL ok = NO;
        if (w.audioInput == nil) {
            return 1; /* (a video without sound: said when it opened) */
        }
        if (!ready(w, w.audioInput)) {
            return 0;
        }
        if (CMBlockBufferCreateWithMemoryBlock(kCFAllocatorDefault, NULL, bytes, kCFAllocatorDefault, NULL, 0, bytes,
                                               kCMBlockBufferAssureMemoryNowFlag, &block) == kCMBlockBufferNoErr &&
            CMBlockBufferReplaceDataBytes(stereo, block, 0, bytes) == kCMBlockBufferNoErr &&
            CMAudioSampleBufferCreateReadyWithPacketDescriptions(
                kCFAllocatorDefault, block, w.audioFormat, (CMItemCount)frames,
                CMTimeMake(w.audioFrames, PORT_VIDEO_AUDIO_RATE), NULL, &sample) == noErr) {
            ok = [w.audioInput appendSampleBuffer:sample];
        }
        if (sample != NULL) {
            CFRelease(sample);
        }
        if (block != NULL) {
            CFRelease(block);
        }
        w.audioFrames += frames;
        if (!ok) {
            printf("[video] AVFoundation: sound not written\n");
        }
        return ok ? 1 : 0;
    }
}

static int appleClose(void* self, int keep, char* err, size_t errSize) {
    @autoreleasepool {
        PortVideoWriter* w = (__bridge_transfer PortVideoWriter*)self; /* (released at the end of this) */
        int ok = 1;
        if (keep) {
            dispatch_semaphore_t done = dispatch_semaphore_create(0);
            [w.videoInput markAsFinished];
            [w.audioInput markAsFinished];
            [w.writer finishWritingWithCompletionHandler:^{
              dispatch_semaphore_signal(done);
            }];
            dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
            if (w.writer.status != AVAssetWriterStatusCompleted) {
                say(err, errSize, "the file couldn't be finished", w.writer.error);
                ok = 0;
            }
        } else {
            [w.writer cancelWriting];
        }
        if (!keep || !ok) {
            [[NSFileManager defaultManager] removeItemAtPath:w.path error:nil];
        }
        return ok;
    }
}

int portVideoEncoderSystem(PortVideoEncoder* out, const char* path, int width, int height, int fps, char* err,
                           size_t errSize) {
    @autoreleasepool {
        PortVideoWriter* w = [[PortVideoWriter alloc] init];
        NSError* error = nil;
        NSURL* url;
        NSDictionary* video;
        NSDictionary* sound;
        AudioStreamBasicDescription pcm;
        CMAudioFormatDescriptionRef format = NULL;
        w.path = [NSString stringWithUTF8String:path];
        w.width = width;
        w.height = height;
        w.fps = fps;
        url = [NSURL fileURLWithPath:w.path];
        [[NSFileManager defaultManager] removeItemAtPath:w.path error:nil]; /* (the writer won't write over one) */
        w.writer = [AVAssetWriter assetWriterWithURL:url fileType:AVFileTypeMPEG4 error:&error];
        if (w.writer == nil) {
            say(err, errSize, "the file can't be made", error);
            return 0;
        }
        video = @{
            AVVideoCodecKey : AVVideoCodecTypeH264,
            AVVideoWidthKey : @(width),
            AVVideoHeightKey : @(height),
            AVVideoCompressionPropertiesKey : @{
                AVVideoAverageBitRateKey : @(height >= 1080 ? 18000000 : 8000000),
                AVVideoProfileLevelKey : AVVideoProfileLevelH264HighAutoLevel,
                AVVideoExpectedSourceFrameRateKey : @(fps),
            },
            AVVideoColorPropertiesKey : @{
                AVVideoColorPrimariesKey : AVVideoColorPrimaries_ITU_R_709_2,
                AVVideoTransferFunctionKey : AVVideoTransferFunction_ITU_R_709_2,
                AVVideoYCbCrMatrixKey : AVVideoYCbCrMatrix_ITU_R_709_2,
            },
        };
        w.videoInput = [AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:video];
        w.videoInput.expectsMediaDataInRealTime = NO;
        w.adaptor = [AVAssetWriterInputPixelBufferAdaptor
            assetWriterInputPixelBufferAdaptorWithAssetWriterInput:w.videoInput
                                       sourcePixelBufferAttributes:@{
                                           (id)kCVPixelBufferPixelFormatTypeKey : @(kCVPixelFormatType_32BGRA),
                                           (id)kCVPixelBufferWidthKey : @(width),
                                           (id)kCVPixelBufferHeightKey : @(height),
                                       }];
        if (![w.writer canAddInput:w.videoInput]) {
            say(err, errSize, "no H.264 encoder for this size", nil);
            return 0;
        }
        [w.writer addInput:w.videoInput];
        sound = @{
            AVFormatIDKey : @(kAudioFormatMPEG4AAC),
            AVSampleRateKey : @(PORT_VIDEO_AUDIO_RATE),
            AVNumberOfChannelsKey : @2,
            AVEncoderBitRateKey : @192000,
        };
        w.audioInput = [AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeAudio outputSettings:sound];
        w.audioInput.expectsMediaDataInRealTime = NO;
        memset(&pcm, 0, sizeof(pcm));
        pcm.mSampleRate = PORT_VIDEO_AUDIO_RATE;
        pcm.mFormatID = kAudioFormatLinearPCM;
        pcm.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
        pcm.mBytesPerPacket = 4;
        pcm.mFramesPerPacket = 1;
        pcm.mBytesPerFrame = 4;
        pcm.mChannelsPerFrame = 2;
        pcm.mBitsPerChannel = 16;
        if ([w.writer canAddInput:w.audioInput] &&
            CMAudioFormatDescriptionCreate(kCFAllocatorDefault, &pcm, 0, NULL, 0, NULL, NULL, &format) == noErr) {
            [w.writer addInput:w.audioInput];
            w.audioFormat = format;
        } else {
            printf("[video] AVFoundation: no AAC encoder: the video has no sound\n");
            w.audioInput = nil;
        }
        if (![w.writer startWriting]) {
            say(err, errSize, "the encoder won't start", w.writer.error);
            [[NSFileManager defaultManager] removeItemAtPath:w.path error:nil];
            return 0;
        }
        [w.writer startSessionAtSourceTime:kCMTimeZero];
        out->self = (__bridge_retained void*)w;
        out->video = appleVideo;
        out->audio = appleAudio;
        out->close = appleClose;
        out->name = "AVFoundation (H.264, AAC)";
        return 1;
    }
}
