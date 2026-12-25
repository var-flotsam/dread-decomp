// The default allocator's instance and the free functions around it (operator new and delete,
// which follow, allocate through it too).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include <new>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CRntVector.h"
#include "game/operator_new.h"

using base::UnkDefaultAllocator;

// Defined elsewhere in the engine (reached through the GOT).
extern u64 g_unk_7101d58ea8;
extern nn::os::MutexType g_unk_7101d58e88;
extern char g_unk_7101d58eb0[];
extern char g_unk_7101d58eb8[];
void fn_7100133010(char* a, char* b);

#if defined(__aarch64__)
static bool s_initialized;
// Only ever set to the function-local instance below. Clang's GlobalOpt relies on that: wherever
// the pointer is dereferenced, it reads the vtable from the instance itself, as the original does.
static UnkDefaultAllocator* s_current;
#else
// The port: the game's other code reaches the allocator in the image (the lifted entry points
// fn_71000839a0 and fn_7100083a50 read the pointer and the instance's vtable at 0x7101d58ed0), so
// the state is the image's: the flag, the pointer and the instance's storage after it.
extern bool g_unk_7101d58ec0;
extern UnkDefaultAllocator* g_unk_7101d58ed0;
extern char g_unk_7101d58ed8[];
static bool& s_initialized = g_unk_7101d58ec0;
static UnkDefaultAllocator*& s_current = g_unk_7101d58ed0;
#endif

// Creates the default allocator over [mem, mem + size) the first time it is called.
void InitDefaultAllocator(void* mem, u64 size) {
    if (s_initialized)
        return;
    char* end = (char*)mem + size;
#if defined(__aarch64__)
    static UnkDefaultAllocator s_default;
    s_current = &s_default;
#else
    static UnkDefaultAllocator* s_default = new (g_unk_7101d58ed8) UnkDefaultAllocator;
    s_current = s_default;
#endif
    s_current->vf_0x10(mem, end, "Default", g_unk_7101d58ea8);
    s_initialized = true;
    fn_71000668f8(&g_unk_7101d58e88);
    fn_7100133010(g_unk_7101d58eb0, g_unk_7101d58eb8);
}

base::IAllocator* GetDefaultAllocator() {
    return reinterpret_cast<base::IAllocator*>(s_current);
}

void fn_71000839c0(bool current_thread) {
    fn_71000830f0(s_current, 2, false);
    fn_710008314c(s_current, 2, current_thread ? nn::os::GetCurrentThread() : base::AnyThread());
}

void fn_7100083a10() {
    fn_71000830f0(s_current, 2, true);
    fn_710008314c(s_current, 2, base::AnyThread());
}

// realloc: grows by copying into a new block; never shrinks.
void* fn_7100083a70(void* ptr, u64 size) {
    if (!ptr) {
        if (!size)
            return nullptr;
        return s_current->vf_0x40(size, 8, 6);
    }
    if (!size) {
        s_current->vf_0x48(ptr);
        return nullptr;
    }
    u64 old_size = s_current->vf_0x50(ptr);
    if (old_size >= size)
        return ptr;
    void* p = s_current->vf_0x40(size, 8, 6);
    memcpy(p, ptr, old_size);
    s_current->vf_0x48(ptr);
    return p;
}

// Allocates `size` bytes, 8-aligned, with the given allocation flags.
void* AllocateArray(u64 size, u32 flags) {
    return s_current->vf_0x40(size, 8, flags);
}

// operator new and operator new[].
void* fn_7100083b60(u64 size) {
    return s_current->vf_0x40(size, 8, 2);
}

void* fn_7100083b80(u64 size) {
    return s_current->vf_0x40(size, 8, 2);
}

// Allocates from `allocator`, or from the default one without it.
void* AllocateFrom(u64 size, u32 flags, u64 align, base::IAllocator* allocator) {
    if (allocator)
        return allocator->Allocate(size, align, flags);
    return s_current->vf_0x40(size, align, flags);
}

// operator delete (nothing before the allocator exists) and operator delete[].
void fn_7100083c00(void* ptr) {
    if (s_current)
        s_current->vf_0x48(ptr);
}

void fn_7100083c30(void* ptr) {
    s_current->vf_0x48(ptr);
}
