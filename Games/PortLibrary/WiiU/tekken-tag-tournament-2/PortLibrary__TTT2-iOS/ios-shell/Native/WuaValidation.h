#pragma once
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
// Returns zero only for a matching Tekken executable and required directories.
int TTT2ValidateWua(const char *path, char *message, size_t capacity);
#ifdef __cplusplus
}
#endif
