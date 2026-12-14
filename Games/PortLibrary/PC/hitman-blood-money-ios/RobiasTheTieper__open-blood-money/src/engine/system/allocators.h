#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ALLOCATORS_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ALLOCATORS_H

#include "openblood/engine_types.h"
#include "engine/system/sysmem.h"
#include "openblood/crt.h"

void *operator new(size_t size, EAllocType memory);
void *operator new(size_t size);
void *operator new[](size_t size);
void *operator new[](size_t size, EAllocType memory);
void operator delete(void *p);
void operator delete[](void *p);

#endif
