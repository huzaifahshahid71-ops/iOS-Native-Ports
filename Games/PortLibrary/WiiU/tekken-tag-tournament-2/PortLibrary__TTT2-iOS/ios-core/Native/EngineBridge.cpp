#include "EngineBridge.h"
#include "MobilePerformance.h"
#include "cafe/export.h"
#include "cafe/generated.h"
#include "cafe/runtime.h"
#include "cafe/sysmem.h"
#include "cafe/vfs.h"
#include "cafe/input.h"
#include "cafe/ppc_ops.h"
#include "host/window.h"
#include "host/audio.h"
#include "title/controllers.h"
#include "title/presentation.h"
#include "title/roster.h"
#include "title/solo_ghost.h"
#include <atomic>
#include <thread>
#include <string>
#include <cstring>
#include <filesystem>
namespace cafe::os { void init_heaps(uint32_t); int run_main_thread(uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t); }
namespace { std::atomic<int> state{0}; std::atomic<int> renderHeight{720}; }
extern "C" void TTT2SetResolution(int height){ if(state==0)renderHeight.store(height==1080?1080:720); }
extern "C" int TTT2EngineStatus(){ return state.load(); }
extern "C" void TTT2SetPad(uint32_t b,float lx,float ly,float rx,float ry){cafe::os::set_gamepad_state({b,lx,ly,rx,ry});}
extern "C" int TTT2StartEngine(const char* game,const char* save,int memory){
 if(!game||!save||!cafe::host::window_open())return -1;
 int expected=0;if(!state.compare_exchange_strong(expected,1))return -2;
 cafe::host::open_audio();
 std::string g(game),s(save);
 std::thread([g,s,memory]{using namespace cafe;try {
  host::configure_mobile_performance(memory!=0);auto display=host::display::active();display.scale=renderHeight==1080?1.5f:1.f;host::display::set_active(display);setenv("TTT2_GPU","vulkan",1);
  auto root=std::filesystem::path(s).parent_path(); auto cache=root/"cache";auto data=root/"data";auto config=root/"config";
  std::filesystem::create_directories(cache);std::filesystem::create_directories(data);std::filesystem::create_directories(config);
  setenv("XDG_CACHE_HOME",cache.c_str(),1);setenv("XDG_DATA_HOME",data.c_str(),1);setenv("XDG_CONFIG_HOME",config.c_str(),1);
  vfs::open_game(g);vfs::set_save_root(s);auto rpx=vfs::read_whole("/vol/code/Tekken.rpx");if(!rpx){state=-3;return;}
  reserve_guest_memory();init_system_heap();auto image=load_image(*rpx);rpx.reset();build_dispatch_table();os::init_heaps(image.data_end);
  for(size_t i=0;i<cafe_guest_import_count;++i){const auto& imp=cafe_guest_imports[i];if(imp.is_data)if(auto* e=find_data_export(imp.module,imp.name))e->initialize(imp.address);}
  title::prepare_presentation();title::prepare_controllers();title::prepare_roster();title::prepare_solo_ghost_battle();
  auto args=system_alloc(8), name=system_alloc(11);memcpy(guest_pointer(name),"Tekken.rpx",11);ppc::st32(guest_base(),args,name);ppc::st32(guest_base(),args+4,0);
  state=2;os::run_main_thread(image.entry_point,1,args,image.stack_size,image.sda_base,image.sda2_base);state=3;
 }catch(...){state=-4;}}).detach();return 0;
}
