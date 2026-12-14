#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_CUSTOMFORMATTER_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_CUSTOMFORMATTER_H

int ExamineFormatter(char *buff, char &ch, bool &bCustom);
void IOIformat(char *sOut, char *buffer, __builtin_va_list varList);

#endif
