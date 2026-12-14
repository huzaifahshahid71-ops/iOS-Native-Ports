#include "engine/ScriptInterfaces/customformatter.h"

// 0x00267c98: ExamineFormatter (100 bytes)
int ExamineFormatter(char *buff, char &ch, bool &bCustom) {
    for (;;) {
        unsigned char c = *buff;
        ch = c;
        switch (ch) {
        case 'C':
        case 'S':
        case 'c':
        case 'n':
        case 'p':
        case 's':
            bCustom = false;
            return 4;
        case 0:
            bCustom = false;
            ch = 0;
            return 0;
        case 'A':
        case 'E':
        case 'G':
        case 'N':
        case 'X':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'i':
        case 'o':
        case 'u':
        case 'x':
            bCustom = true;
            return 8;
        }
        buff++;
    }
}

// 0x00267cfc: IOIformat (8 bytes)
void IOIformat(char *sOut, char *buffer, __builtin_va_list varList) {
}
