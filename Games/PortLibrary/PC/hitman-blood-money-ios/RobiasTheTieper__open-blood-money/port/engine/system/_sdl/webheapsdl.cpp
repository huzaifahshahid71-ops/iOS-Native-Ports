#if defined(__EMSCRIPTEN__)

#include <stddef.h>
#include <stdlib.h>

static void *Allocate(size_t lSize, size_t lAlign)
{
    const size_t lRounded = (lSize ? lSize : 1) + lAlign - 1;
    void *pMemory = aligned_alloc(lAlign, lRounded - lRounded % lAlign);
    if (!pMemory)
        abort();
    return pMemory;
}

extern "C" void *obm_dawn_new(size_t lSize)
{
    return Allocate(lSize, alignof(max_align_t));
}

extern "C" void *obm_dawn_new_aligned(size_t lSize, size_t lAlign)
{
    return Allocate(lSize, lAlign < alignof(max_align_t) ? alignof(max_align_t) : lAlign);
}

extern "C" void obm_dawn_delete(void *pMemory)
{
    free(pMemory);
}

extern "C" void obm_dawn_delete2(void *pMemory, size_t)
{
    free(pMemory);
}

extern "C" void obm_dawn_delete3(void *pMemory, size_t, size_t)
{
    free(pMemory);
}

#endif
