#include "iso_reader.h"
#include <iostream>
int main(int argc,char**argv) {
 if(argc!=3) return 2;
 std::string error;
 if(!ios_import::ExtractISO(argv[1],argv[2],[](double p){if(p==1) std::cout<<"Extraction complete\n";},error)){std::cerr<<error<<"\n";return 1;}
 return 0;
}
