#include "title_update.h"
#include <array>
#include <algorithm>
#include <fstream>
#include <vector>
#include <stdexcept>
namespace fs=std::filesystem;
namespace ios_tu {
namespace {
bool Same(const fs::path& a,const fs::path& b) {
 if(!fs::is_regular_file(a)||!fs::is_regular_file(b)||fs::file_size(a)!=fs::file_size(b))return false;
 std::ifstream x(a,std::ios::binary),y(b,std::ios::binary);
 if(!x||!y)return false;
 std::array<char,65536> m{},n{};
 while(x.read(m.data(),m.size())||x.gcount()) {
  auto c=x.gcount();y.read(n.data(),c);
  if(y.gcount()!=c||!std::equal(m.begin(),m.begin()+c,n.begin()))return false;
 }
 return x.eof()&&!x.bad()&&!y.bad();
}
fs::path ModulePath(const fs::path& root,const char* canonical,const char* lower) {
 auto a=root/canonical,b=root/lower;
 if(fs::is_regular_file(a))return a;
 if(fs::is_regular_file(b))return b;
 throw std::runtime_error(std::string("Missing game module: ")+canonical);
}
}
bool Stage(const fs::path& bundled,const fs::path& game,std::string& error) {
 std::vector<fs::path> created;
 try {
  auto xex=ModulePath(game,"Default.xex","default.xex");
  auto dll=ModulePath(game,"Data/GameLogic.dll","data/gamelogic.dll");
  auto xp=xex;xp.replace_extension(".xexp");
  auto dp=dll;dp.replace_extension(".dllp");
  const std::array<std::pair<fs::path,fs::path>,2> pair={{{bundled/"Default.xexp",xp},{bundled/"Data/GameLogic.dllp",dp}}};
  for(const auto& [src,dst]:pair) {
   if(!fs::is_regular_file(src)||fs::file_size(src)==0)throw std::runtime_error("Both bundled title update modules are required");
   if(fs::exists(dst)&&!Same(src,dst))throw std::runtime_error("Existing title update differs; keep your game data and verify compatibility before replacing it");
  }
  for(const auto& [src,dst]:pair) {
   if(fs::exists(dst))continue;
   auto tmp=dst;tmp+=".portlibrary-tmp";
   if(fs::exists(tmp))throw std::runtime_error("Interrupted title update staging: inspect temporary file");
   created.push_back(tmp);
   fs::copy_file(src,tmp,fs::copy_options::none);
   if(!Same(src,tmp))throw std::runtime_error("Title update copy verification failed");
   fs::rename(tmp,dst);created.push_back(dst);
  }
  return true;
 }catch(const std::exception& e) {
  for(const auto& p:created){std::error_code ec;fs::remove(p,ec);}
  error=e.what();return false;
 }
}
}
