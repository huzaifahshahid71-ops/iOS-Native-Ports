#include "WuaValidation.h"
#include "wua.h"
#include <CommonCrypto/CommonDigest.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
constexpr char expected[] = "fc0270465d384386f67804e48716e30bfbe85a5a1004e3a6bfe3ac75f9de5019";
constexpr uint64_t maxmeta = 64ull*1024*1024;
uint64_t be(const uint8_t* p, size_t n) {
    uint64_t v=0; while(n--) v=(v<<8)|*p++; return v;
}
std::vector<uint8_t> read(std::ifstream& f,uint64_t at,size_t n) {
    std::vector<uint8_t> data(n);
    f.seekg(at); f.read(reinterpret_cast<char*>(data.data()),n);
    if(!f || static_cast<size_t>(f.gcount())!=n) throw std::runtime_error("Truncated WUA metadata");
    return data;
}
struct Section { uint64_t offset,size; };
void structural_check(const char* path) {
    std::ifstream f(path,std::ios::binary);
    if(!f) throw std::runtime_error("Cannot open archive");
    f.seekg(0,std::ios::end);
    auto length=f.tellg();
    if(length<144) throw std::runtime_error("Archive too small");
    uint64_t end=static_cast<uint64_t>(length)-144;
    auto foot=read(f,end,144);
    if(be(foot.data()+128,8)!=static_cast<uint64_t>(length) || be(foot.data()+136,4)!=0x61bf3a01 || be(foot.data()+140,4)!=0x169f52d6) throw std::runtime_error("Invalid WUA footer");
    std::array<Section,6> s{};
    for(size_t i=0;i<s.size();i++){
        s[i]={be(foot.data()+16*i,8),be(foot.data()+16*i+8,8)};
        if(s[i].offset>end || s[i].size>end-s[i].offset) throw std::runtime_error("Archive section outside file");
        if(i && s[i].size>maxmeta) throw std::runtime_error("Archive metadata exceeds safety limit");
    }
    if(!s[1].size || s[1].size%40 || !s[2].size || !s[3].size || s[3].size%16) throw std::runtime_error("Invalid archive tables");
    auto records=read(f,s[1].offset,s[1].size), names=read(f,s[2].offset,s[2].size), tree=read(f,s[3].offset,s[3].size);
    uint64_t nodecount=tree.size()/16, fileEnd=0;
    for(uint64_t i=0;i<nodecount;i++){
        const auto* p=tree.data()+16*i;
        auto flags=be(p,4), name=flags&0x7fffffff;
        bool isFile=flags&0x80000000;
        if(i==0 && isFile) throw std::runtime_error("Invalid root");
        if(name==0x7fffffff && i!=0) throw std::runtime_error("Invalid empty node name");
        if(name!=0x7fffffff){
            if(name>=names.size()) throw std::runtime_error("Name offset outside table");
            uint64_t n=names[name]&0x7f, hdr=1;
            if(names[name]&0x80){
                if(name+1>=names.size()) throw std::runtime_error("Invalid name header");
                n|=uint64_t(names[name])<<7; hdr=2;
            }
            if(n>names.size()-name || hdr>names.size()-name || n>names.size()-name-hdr) throw std::runtime_error("Name outside table");
        }
        auto a=be(p+4,4), b=be(p+8,4), c=be(p+12,4);
        if(isFile){
            auto at=a|((c&0xffff)<<32), size=b|((c>>16)<<32);
            fileEnd=std::max(fileEnd,at+size);
        } else if(a>nodecount || b>nodecount-a) throw std::runtime_error("Directory outside tree");
    }
    uint64_t blocks=(fileEnd+65535)/65536;
    if(blocks>records.size()/40*16) throw std::runtime_error("Files exceed block table");
    for(uint64_t i=0;i<blocks;i+=16){
        auto* rec=records.data()+i/16*40;
        uint64_t offset=be(rec,8);
        for(uint64_t j=0;j<std::min<uint64_t>(16,blocks-i);j++){
            auto size=be(rec+8+2*j,2)+1;
            if(offset>s[0].size || size>s[0].size-offset) throw std::runtime_error("Compressed block outside data");
            offset+=size;
        }
    }
}
std::string validate(const char* path){
    structural_check(path);
    std::unique_ptr<ZArchiveReader> a(ZArchiveReader::OpenFromFile(path));
    if(!a) throw std::runtime_error("Cannot open ZArchive");
    auto layers=cafe::wua::game_layers(*a);
    if(layers.empty()) throw std::runtime_error("Tekken.rpx not found");
    // Some valid merged WUAs use the placeholder 0000000000000000_v0.
    // Folder names are not authoritative; check the embedded title metadata.
    bool base=false, merged=false;
    for(auto layer:layers){
        std::transform(layer.begin(),layer.end(),layer.begin(),[](unsigned char c){return char(std::tolower(c));});
        if(layer.starts_with("000500001010f800_v")) base=true;
        else if(layer=="0000000000000000_v0") merged=true;
        else if(!layer.starts_with("0005000e1010f800_v")) throw std::runtime_error("Not the required European title ID");
    }
    if(!base && !merged) throw std::runtime_error("European base game missing");
    auto rpx=cafe::wua::find(*a,layers,"code/Tekken.rpx");
    if(!a->IsFile(rpx)) throw std::runtime_error("Executable missing");
    if(!a->IsDirectory(cafe::wua::find(*a,layers,"content/hdd")) || !a->IsFile(cafe::wua::find(*a,layers,"meta/meta.xml"))) throw std::runtime_error("Required game content/meta missing");
    auto read_meta=[&](const char* file){
        auto node=cafe::wua::find(*a,layers,file);
        if(!a->IsFile(node)) throw std::runtime_error("Missing title metadata");
        auto n=a->GetFileSize(node);
        if(!n || n>1024*1024) throw std::runtime_error("Invalid title metadata size");
        std::string xml(n,'\0');
        if(a->ReadFromFile(node,0,n,xml.data())!=n) throw std::runtime_error("Cannot read title metadata");
        return xml;
    };
    auto field=[](const std::string& xml,const std::string& key){
        std::string prefix="<"+key, close="</"+key+">";
        size_t at=xml.find(prefix);
        while(at!=std::string::npos){
            size_t k=at+prefix.size();
            if(k<xml.size() && (xml[k]=='>' || std::isspace(static_cast<unsigned char>(xml[k])))){
                auto start=xml.find('>',k);
                if(start==std::string::npos) break;
                auto end=xml.find(close,start+1);
                if(end==std::string::npos) break;
                auto value=xml.substr(start+1,end-start-1);
                auto lo=value.find_first_not_of(" \t\r\n"), hi=value.find_last_not_of(" \t\r\n");
                if(lo==std::string::npos) return std::string{};
                value=value.substr(lo,hi-lo+1);
                std::transform(value.begin(),value.end(),value.begin(),[](unsigned char c){return char(std::tolower(c));});
                return value;
            }
            at=xml.find(prefix,k);
        }
        return std::string{};
    };
    const auto meta=read_meta("meta/meta.xml");
    const auto app=read_meta("code/app.xml");
    if(field(meta,"title_id")!="000500001010f800" || field(app,"title_id")!="000500001010f800" ||
       field(meta,"product_code")!="wup-p-aknp" || field(meta,"region")!="00000004")
        throw std::runtime_error("Embedded metadata does not match Tekken Europe");
    if(field(meta,"title_version")!="16" || field(app,"title_version")!="0010")
        throw std::runtime_error("Embedded metadata does not match update v16");
    auto size=a->GetFileSize(rpx);
    if(!size || size>128ull*1024*1024) throw std::runtime_error("Unexpected executable size");
    CC_SHA256_CTX sha; CC_SHA256_Init(&sha);
    std::vector<uint8_t> chunk(1024*1024);
    for(uint64_t at=0;at<size;){
        auto count=std::min<uint64_t>(chunk.size(),size-at);
        if(a->ReadFromFile(rpx,at,count,chunk.data())!=count) throw std::runtime_error("Cannot read executable");
        CC_SHA256_Update(&sha,chunk.data(),static_cast<CC_LONG>(count)); at+=count;
    }
    unsigned char digest[CC_SHA256_DIGEST_LENGTH]; CC_SHA256_Final(digest,&sha);
    char hex[65]={};
    for(size_t i=0;i<32;i++)std::snprintf(hex+i*2,3,"%02x",digest[i]);
    if(std::string(hex)!=expected) throw std::runtime_error(std::string("Executable revision mismatch (SHA-256 ")+hex+"). Europe v16 required.");
    return "Europe title and exact v16 executable hash verified. Full assets and engine not tested.";
}
}
extern "C" int TTT2ValidateWua(const char* path,char* message,size_t capacity) {
    if(!path || !message || capacity==0) return 1;
    try {auto s=validate(path);std::snprintf(message,capacity,"%s",s.c_str());return 0;}
    catch(const std::exception& e){std::snprintf(message,capacity,"%s",e.what());return 1;}
    catch(...){std::snprintf(message,capacity,"Unknown archive error");return 1;}
}
