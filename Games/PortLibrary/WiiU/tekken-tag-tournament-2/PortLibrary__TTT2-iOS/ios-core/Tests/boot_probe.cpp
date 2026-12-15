#include "../Native/MobilePerformance.h"
#include "cafe/export.h"
#include "cafe/generated.h"
#include "cafe/runtime.h"
#include "cafe/sysmem.h"
#include "cafe/vfs.h"
#include "cafe/ppc_ops.h"
#include "title/controllers.h"
#include "title/presentation.h"
#include "title/roster.h"
#include "title/solo_ghost.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
namespace cafe::os {
void init_heaps(uint32_t);
int run_main_thread(uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
}
extern "C" cafe::PPCFunc* cafe_ppc_lookup(uint32_t);
int main(int argc,char** argv) {
 using namespace cafe;
 if (argc!=4 || (strcmp(argv[1],"--load-only") && strcmp(argv[1],"--run"))) {
  fprintf(stderr,"usage: ios-boot-probe --load-only|--run GAME.wua SAVE_DIRECTORY\n"); return 2;
 }
 const bool run=!strcmp(argv[1],"--run");
 setenv("TTT2_GPU","null",1); setenv("TTT2_AUDIO","0",1);
 if (const char* profile=std::getenv("TTT2_MOBILE_PROFILE")) host::configure_mobile_performance(!strcmp(profile,"memory"));
 install_fault_handler();
 fprintf(stderr,"stage: VFS\n"); vfs::open_game(argv[2]); vfs::set_save_root(argv[3]);
 auto rpx=vfs::read_whole("/vol/code/Tekken.rpx"); if (!rpx) fatal("No compatible RPX in game source");
 fprintf(stderr,"stage: loader\n"); reserve_guest_memory(); init_system_heap();
 const auto image=load_image(*rpx); rpx.reset();
 fprintf(stderr,"stage: dispatch\n"); build_dispatch_table();
 if (!cafe_ppc_lookup(image.entry_point)) fatal("Entry not compiled");
 fprintf(stderr,"stage: OS heaps\n"); os::init_heaps(image.data_end);
 size_t missing=0, function_total=0, function_registered=0;
 for(size_t i=0;i<cafe_guest_import_count;++i) {
  const auto& imp=cafe_guest_imports[i]; if(!imp.is_data) { ++function_total; if(find_export(imp.module,imp.name)) ++function_registered; continue; }
  if(const auto* exp=find_data_export(imp.module,imp.name)) exp->initialize(imp.address);
  else { ++missing; fprintf(stderr,"missing data import %s:%s\n",imp.module,imp.name); }
 }
 fprintf(stderr,"import audit: %zu/%zu functions registered, %zu missing data imports\n",function_registered,function_total,missing);
 fprintf(stderr,"stage: title initialization\n");
 title::prepare_presentation(); title::prepare_controllers(); title::prepare_roster(); title::prepare_solo_ghost_battle();
 fprintf(stderr,"PASS: entry 0x%08X, %zu compiled entries, loader + dispatch + HLE initialization\n",image.entry_point,cafe_program_info.compiled_entries);
 if(!run) return 0;
 const auto args=system_alloc(8), name=system_alloc(11);
 memcpy(guest_pointer(name),"Tekken.rpx",11);
 ppc::st32(guest_base(),args,name); ppc::st32(guest_base(),args+4,0);
 fprintf(stderr,"stage: guest execution (headless)\n");
 const int result=os::run_main_thread(image.entry_point,1,args,image.stack_size,image.sda_base,image.sda2_base);
 fprintf(stderr,"guest main returned %d\n",result); std::fflush(stderr); std::_Exit(result);
}
