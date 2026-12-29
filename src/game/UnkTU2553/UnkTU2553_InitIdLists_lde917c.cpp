// Unit 2553 (CGameManager::CTunableGameManager): gives the manager an empty list for each string id
// in the id registry (the function-local static of fn_7100de8f78).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkRefRegistry {
    u32 count;
    u8 data[256 * sizeof(CStrId)];  // capacity unknown
    UnkRefRegistry() : count(0) {}
    CStrId* begin() { return reinterpret_cast<CStrId*>(data); }
    CStrId* end() { return begin() + count; }
};

struct UnkCountedIds;
void fn_7100de4928(UnkCountedIds* self);  // the registry's destructor

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The registry in the unit's block, and its guard.
struct UnkRegistryStatics_7100de8f78 {
    u64 guard;
    u8 pad_0x8[0x6a8 - 0x8];
    UnkRefRegistry registry;  // 0x6a8
};
extern UnkRegistryStatics_7100de8f78 g_unk_71727bee30 __attribute__((visibility("hidden")));

static inline UnkRefRegistry& GetRegistry_de8f78() {
    UnkRegistryStatics_7100de8f78& statics = g_unk_71727bee30;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&statics.guard)) {
            new (&statics.registry) UnkRefRegistry;
            __cxa_atexit(reinterpret_cast<void (*)(void*)>(fn_7100de4928), &statics.registry, g_unk_7101a19000);
            __cxa_guard_release(&statics.guard);
        }
    }
    return statics.registry;
}

struct UnkOwnedList;
template <class V>
struct UnkIdMap;
void fn_7100e06048(UnkIdMap<UnkOwnedList>* self, u32 capacity);

// The list each id gets (UnkOwnedList's layout), value-initialised.
struct UnkIdList_de917c {
    void* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;
    bool field_0x14 = true;
    u32 flags = 0xf;
    base::IAllocator* allocator = GetDefaultAllocator();
};
static_assert(sizeof(UnkIdList_de917c) == 0x28, "UnkIdList_de917c layout");

struct UnkTU2553Manager {
    u8 pad_0x0[0x2450];
    UnkIdList_de917c* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
};

struct UnkGameManager;

void fn_7100de917c(UnkGameManager* manager) {
    auto* self = reinterpret_cast<UnkTU2553Manager*>(manager);
    for (const CStrId& id : GetRegistry_de8f78()) {
        if (self->count == self->capacity)
            fn_7100e06048(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(&self->values), self->step + self->count);
        new (&self->keys[self->count]) CStrId(id);
        new (&self->values[self->count]) UnkIdList_de917c();
        ++self->count;
    }
}
