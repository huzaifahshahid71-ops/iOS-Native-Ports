#include "title_update.h"
#include <iostream>
int main(int argc,char**argv){
 if(argc!=3)return 2;
 std::string error;
 if(!ios_tu::Stage(argv[1],argv[2],error)){std::cerr<<error<<"\n";return 1;}
 return 0;
}
