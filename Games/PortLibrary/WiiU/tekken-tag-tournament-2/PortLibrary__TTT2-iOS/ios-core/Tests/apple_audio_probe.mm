#include "host/audio.h"
#include "../Native/EngineBridge.h"
#include <array>
#include <cmath>
#include <thread>
#include <chrono>
#include <cstdio>
int main(){using namespace cafe::host;TTT2SetVolume(0);open_audio();if(!audio_device_active())return 1;std::array<float,288> samples{};for(unsigned i=0;i<144;++i)samples[2*i]=samples[2*i+1]=.05f*std::sin(i*.06f);for(int n=0;n<333;++n){queue_audio(samples.data(),144);std::this_thread::sleep_for(std::chrono::milliseconds(3));}auto before=queued_audio_frames();std::this_thread::sleep_for(std::chrono::milliseconds(150));auto after=queued_audio_frames();printf("AudioQueue active=%d before=%u after=%u\n",TTT2AudioActive(),before,after);return after<=before&&after<=1536?0:2;}
