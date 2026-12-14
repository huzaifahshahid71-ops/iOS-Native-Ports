#include "cafe/generated.h"
#include "cafe/runtime.h"
#include "cafe/sysmem.h"
#include "wua.h"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>
#include <cstdarg>
namespace cafe {
void fatal(const char* fmt, ...) { va_list args; va_start(args,fmt); vfprintf(stderr,fmt,args); va_end(args); fputc('\n',stderr); std::exit(1); }
}
int main(int argc, char** argv) {
 if (argc!=2) return 2;
 auto archive=std::unique_ptr<ZArchiveReader>(ZArchiveReader::OpenFromFile(argv[1]));
 if (!archive) return 3;
 const auto layers=cafe::wua::game_layers(*archive);
 if (layers.empty()) return 4;
 const auto node=cafe::wua::find(*archive,layers,"code/Tekken.rpx");
 if (node==ZARCHIVE_INVALID_NODE) return 5;
 auto size=archive->GetFileSize(node);
 if (size==0 || size>128*1024*1024) return 6;
 std::vector<uint8_t> bytes(size);
 if (archive->ReadFromFile(node,0,size,bytes.data())!=size) return 7;
 printf("WUA layer: %s; RPX bytes: %llu\n",layers.front().c_str(),(unsigned long long)size);
 cafe::reserve_guest_memory(); cafe::init_system_heap();
 const auto image=cafe::load_image(bytes);
 if (image.entry_point!=cafe_program_info.entry_point || !cafe::guest_memory_committed(image.entry_point,4)) return 8;
 const auto arg=cafe::system_alloc(32); if(!cafe::guest_memory_committed(arg,32)) return 9;
 printf("PASS: RPX hash, relocation, guest memory, entry=0x%08x, data_end=0x%08x, system heap\n",image.entry_point,image.data_end);
 return 0;
}
