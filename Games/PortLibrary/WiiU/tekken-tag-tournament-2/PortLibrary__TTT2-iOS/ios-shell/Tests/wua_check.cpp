#include "../Native/WuaValidation.h"
#include <cstdio>
int main(int argc,char** argv) {
    if(argc!=2){std::fprintf(stderr,"Usage: wua-check FILE\n");return 2;}
    char message[512];int rc=TTT2ValidateWua(argv[1],message,sizeof(message));
    std::puts(message);return rc;
}
