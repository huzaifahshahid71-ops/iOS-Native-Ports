#include "iso_reader.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <set>
#include <vector>
namespace fs = std::filesystem;
namespace ios_import {
namespace {
uint16_t u16(const unsigned char* p) { return uint16_t(p[0]) | uint16_t(p[1]) << 8; }
uint32_t u32(const unsigned char* p) { return uint32_t(u16(p)) | uint32_t(u16(p+2)) << 16; }
struct Entry { fs::path name; uint64_t offset, size; };
struct Reader {
 std::ifstream in;
 uint64_t length, base=0, total=0;
 std::vector<Entry> files;
 std::set<std::pair<uint32_t,uint32_t>> dirs;
 std::set<fs::path> names;
 Reader(const fs::path& p):in(p,std::ios::binary),length(fs::file_size(p)) { if(!in) throw std::runtime_error("Cannot open ISO"); }
 void read(uint64_t offset, void* ptr, size_t n) {
  if(offset>length || n>length-offset) throw std::runtime_error("ISO entry outside image");
  in.clear(); in.seekg(offset); if(!in.read(static_cast<char*>(ptr),n)) throw std::runtime_error("Cannot read ISO");
 }
 uint64_t pos(uint32_t sector) const {return base+uint64_t(sector)*2048;}
 void dir(uint32_t sector,uint32_t size,const fs::path& path,unsigned depth) {
  if(!size) return;
  if(depth>32 || size>16*1024*1024 || !dirs.emplace(sector,size).second) throw std::runtime_error("Invalid directory table");
  std::vector<unsigned char> data(size); read(pos(sector),data.data(),data.size());
  std::vector<size_t> pending{0}; std::set<size_t> seen;
  while(!pending.empty()) {
   auto o=pending.back(); pending.pop_back();
   if(o+14>data.size() || !seen.insert(o).second || seen.size()>100000) throw std::runtime_error("Invalid ISO directory entry");
   const auto* p=data.data()+o;
   if(u16(p)==0xffff && u16(p+2)==0xffff) continue;
   for(auto child:{u16(p),u16(p+2)}) if(child) pending.push_back(size_t(child)*4);
   auto n=p[13]; if(!n || o+14+n>data.size()) throw std::runtime_error("Invalid ISO filename");
   std::string name(reinterpret_cast<const char*>(p+14),n);
   if(name=="." || name==".." || name.find_first_of("/\\")!=std::string::npos || name.find(char(0))!=std::string::npos) throw std::runtime_error("Unsafe ISO filename");
   for(char& c:name) if(c>='A'&&c<='Z') c+=32;
   auto rel=path/name; if(name=="$systemupdate") continue;
   if(!names.insert(rel).second || names.size()>100000) throw std::runtime_error("Duplicate or excessive entries");
   auto s=u32(p+4), bytes=u32(p+8);
   if(p[12]&0x10) dir(s,bytes,rel,depth+1);
   else {
    auto offset=pos(s); if(offset>length || bytes>length-offset || bytes>length-total) throw std::runtime_error("Invalid ISO file extent");
    total+=bytes; files.push_back({rel,offset,bytes});
   }
  }
 }
 void scan() {
  unsigned char header[2048]; bool found=false;
  for(uint64_t b:{0ull,0x0FD90000ull,0x02080000ull,0x18300000ull}) {
   if(b+0x10800>length) continue; read(b+0x10000,header,sizeof(header));
   if(!memcmp(header,"MICROSOFT*XBOX*MEDIA",20)&&!memcmp(header+2028,"MICROSOFT*XBOX*MEDIA",20)) { base=b; found=true; break; }
  }
  if(!found) throw std::runtime_error("Not a supported Xbox 360 ISO/XISO");
  dir(u32(header+20),u32(header+24),{},0);
  for(auto req:{"default.xex","data/gamelogic.dll"}) {
   if(std::none_of(files.begin(),files.end(),[&](const Entry& e){return e.name==req && e.size>0;})) throw std::runtime_error("ISO is missing Default.xex or Data/GameLogic.dll");
  }
  for(const auto* req:{"default.xex","data/gamelogic.dll"}) {
   auto it=std::find_if(files.begin(),files.end(),[&](const Entry& e){return e.name==req;});
   if(it->size<4) throw std::runtime_error("Invalid Xbox executable size");
   char magic[4]; read(it->offset,magic,4);
   if(memcmp(magic,"XEX2",4)) throw std::runtime_error("Invalid Xbox 360 executable module");
  }
 }
};
}
bool ExtractISO(const fs::path& iso,const fs::path& dest,Progress progress,std::string& error) {
 try {
  Reader r(iso); r.scan();
  if(fs::exists(dest)) throw std::runtime_error("Import destination already exists");
  auto free=fs::space(dest.parent_path()).available;
  if(r.total>free || free-r.total<256ull*1024*1024) throw std::runtime_error("Not enough free storage to extract game");
  fs::create_directory(dest);
  std::vector<char> buf(2*1024*1024); uint64_t done=0; double last=-1;
  for(const auto& f:r.files) {
   auto out=dest/f.name; fs::create_directories(out.parent_path()); std::ofstream file(out,std::ios::binary);
   if(!file) throw std::runtime_error("Cannot create game file");
   for(uint64_t offset=0;offset<f.size;) {
    size_t n=std::min<uint64_t>(buf.size(),f.size-offset); r.read(f.offset+offset,buf.data(),n);
    if(!file.write(buf.data(),n)) throw std::runtime_error("Unable to write game data");
    offset+=n;done+=n;double p=double(done)/r.total;
    if(progress && p-last>=0.01) {last=p;progress(p);}
   }
   file.close(); if(!file) throw std::runtime_error("Unable to finish game file");
  }
  if(progress) progress(1); return true;
 } catch(const std::exception& e) { error=e.what(); return false; }
}
}
