#import <AudioToolbox/AudioToolbox.h>
#import <TargetConditionals.h>
#if TARGET_OS_IOS
#import <AVFoundation/AVFoundation.h>
#endif
#include "host/audio.h"
#include <array>
#include <atomic>
#include <mutex>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cmath>
namespace {
constexpr unsigned capacity=4096, chunk=512, buffers=3;
std::array<float,capacity*2> ring{};std::mutex mutex;unsigned readPos=0,used=0;AudioQueueRef queue=nullptr;std::atomic<bool> active{false};std::atomic<float> volume{1};std::atomic<uint64_t> received{0},nonzero{0},underruns{0};
void fill(AudioQueueRef q,AudioQueueBufferRef b){float* out=(float*)b->mAudioData;unsigned count=0;{std::lock_guard lock(mutex);count=std::min(used,chunk);float gain=volume.load();for(unsigned i=0;i<count;++i){unsigned j=((readPos+i)%capacity)*2;out[i*2]=ring[j]*gain;out[i*2+1]=ring[j+1]*gain;}readPos=(readPos+count)%capacity;used-=count;}std::fill(out+count*2,out+chunk*2,0.f);if(count<chunk&&active)++underruns;b->mAudioDataByteSize=chunk*2*sizeof(float);AudioQueueEnqueueBuffer(q,b,0,nullptr);}
void callback(void*,AudioQueueRef q,AudioQueueBufferRef b){fill(q,b);}
}
extern "C" void TTT2SetVolume(float v){volume.store(std::clamp(v,0.f,1.f));}
extern "C" int TTT2AudioActive(){return active.load();}
namespace cafe::host {
void open_audio(){if(active)return;if(const char* e=getenv("TTT2_AUDIO");e&&*e=='0')return;
#if TARGET_OS_IOS
NSError* error=nil;AVAudioSession* session=AVAudioSession.sharedInstance;[session setCategory:AVAudioSessionCategoryPlayback error:&error];if(error)fprintf(stderr,"TTT2 audio session category: %s\n",error.localizedDescription.UTF8String);error=nil;[session setActive:YES error:&error];if(error)fprintf(stderr,"TTT2 audio session activation: %s\n",error.localizedDescription.UTF8String);
#endif
AudioStreamBasicDescription f{};f.mSampleRate=kAudioRate;f.mFormatID=kAudioFormatLinearPCM;f.mFormatFlags=kAudioFormatFlagIsFloat|kAudioFormatFlagIsPacked;f.mBytesPerPacket=8;f.mFramesPerPacket=1;f.mBytesPerFrame=8;f.mChannelsPerFrame=2;f.mBitsPerChannel=32;
OSStatus rc=AudioQueueNewOutput(&f,callback,nullptr,nullptr,nullptr,0,&queue);if(rc==noErr)for(unsigned i=0;i<buffers;++i){AudioQueueBufferRef b=nullptr;rc=AudioQueueAllocateBuffer(queue,chunk*8,&b);if(rc)break;fill(queue,b);}if(rc==noErr)rc=AudioQueueStart(queue,nullptr);if(rc==noErr){active=true;fprintf(stderr,"TTT2 audio: Apple AudioQueue 48000 Hz stereo enabled\n");}else{fprintf(stderr,"TTT2 audio init failed: %d\n",(int)rc);if(queue)AudioQueueDispose(queue,true);queue=nullptr;}}
bool audio_device_active(){return active;}
uint32_t queued_audio_frames(){std::lock_guard lock(mutex);return active?used+buffers*chunk:0;}
void queue_audio(const float* f,uint32_t count){if(!active||!f)return;{std::lock_guard lock(mutex);if(count>capacity){f+=(count-capacity)*2;count=capacity;}if(used+count>capacity){unsigned drop=used+count-capacity;readPos=(readPos+drop)%capacity;used-=drop;}for(unsigned i=0;i<count;++i){unsigned j=((readPos+used+i)%capacity)*2;ring[j]=f[i*2];ring[j+1]=f[i*2+1];}used+=count;}auto total=received.fetch_add(count)+count;for(unsigned i=0;i<count*2;++i)if(std::fabs(f[i])>0.0001f){nonzero.fetch_add(1);break;}if(total/480000!=(total-count)/480000)fprintf(stderr,"TTT2 audio: %llu frames received, %llu non-silent blocks, %llu underruns\n",(unsigned long long)total,(unsigned long long)nonzero.load(),(unsigned long long)underruns.load());}
}
