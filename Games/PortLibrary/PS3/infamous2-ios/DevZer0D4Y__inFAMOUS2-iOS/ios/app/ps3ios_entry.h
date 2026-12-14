/* Force-included (-include) into the program's main source on iOS, where its
 * main() is compiled as ps3_ios_entry() for ps3ios_shell.m to call. main()
 * has C linkage even in C++; the renamed function would not, so it is
 * declared extern "C" here first and its definition inherits that. */
#ifndef PS3IOS_ENTRY_H
#define PS3IOS_ENTRY_H
#ifdef __cplusplus
extern "C"
#endif
int ps3_ios_entry(int argc, char** argv);
#endif
