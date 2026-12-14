#ifndef OPENBLOOD_INCLUDE_OPENBLOOD_CRT_H
#define OPENBLOOD_INCLUDE_OPENBLOOD_CRT_H

#if defined(OPENBLOOD_TARGET_PS2)

typedef unsigned int size_t;

#ifdef __cplusplus
extern "C" {
#endif

void *memset(void *, int, size_t);
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
int memcmp(const void *, const void *, size_t);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, size_t);
int strcasecmp(const char *, const char *);
int strncasecmp(const char *, const char *, size_t);
size_t strlen(const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, size_t);
char *strcat(char *, const char *);
char *strchr(const char *, int);
char *strrchr(const char *, int);
char *strstr(const char *, const char *);
char *strpbrk(const char *, const char *);
char *strtok(char *, const char *);
size_t strcspn(const char *, const char *);
int atoi(const char *);
double atof(const char *);
double strtod(const char *, char **);
long atol(const char *);
unsigned long strtoul(const char *, char **, int);
int sprintf(char *, const char *, ...);
int vsprintf(char *, const char *, __builtin_va_list);
int sscanf(const char *, const char *, ...);
int printf(const char *, ...);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
void *bsearch(const void *, const void *, size_t, size_t, int (*)(const void *, const void *));
int rand();
void *malloc(size_t);
void free(void *);
float tanf(float);
float powf(float, float);
float fabsf(float);
float log10f(float);
float atan2f(float, float);
int isnan(double);
int toupper(int);
int tolower(int);
int isalnum(int);
int isdigit(int);
int isalpha(int);
int isspace(int);
char *setlocale(int, const char *);

#ifdef __cplusplus
}
#endif

#else

#include <ctype.h>
#include <locale.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#undef MAXFLOAT

#endif

#endif
