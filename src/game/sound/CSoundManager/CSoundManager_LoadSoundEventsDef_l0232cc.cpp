// sound::CSoundManager unit: creates a sound events definition (an array of owning pointers at +0x58 and
// a table at +0x80), runs its post-construction slot and loads it by key, destroying it when the load
// fails.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCache.h"
#include "base/UnkResKey.h"
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

struct UnkSoundOwnedPtr_b0038;
using UnkSoundOwnedArray_b0038 = base::global::CRntVector<UnkSoundOwnedPtr_b0038>;
void fn_7101028988(UnkSoundOwnedArray_b0038* self, u32 capacity, u32 flags);

struct UnkSoundEventsDef_l0232cc {
    void** vtable;
    u8 pad_0x8[0x50];
    u8 objects[0x28];  // 0x58, array of owning pointers
    void* table_values;  // 0x80
    void* table_keys;    // 0x88
    u32 table_count;     // 0x90
    u32 table_capacity;  // 0x94
    u32 table_step;      // 0x98
    u32 table_flags;     // 0x9c
    base::IAllocator* table_allocator;  // 0xa0

    void PostConstruct() { reinterpret_cast<void (*)(UnkSoundEventsDef_l0232cc*)>(vtable[3])(this); }
    void Destroy() { reinterpret_cast<void (*)(UnkSoundEventsDef_l0232cc*)>(vtable[2])(this); }
};

static inline void Construct(UnkSoundEventsDef_l0232cc* self) {
    fn_7100016ad8(self);
    self->vtable = g_unk_7101cac688 + 2;
    fn_7101028988(reinterpret_cast<UnkSoundOwnedArray_b0038*>(self->objects), 0x40, 0xb);
    self->table_values = nullptr;
    self->table_keys = nullptr;
    self->table_count = 0;
    self->table_capacity = 0;
    self->table_step = 10;
    self->table_flags = 0xe;
    self->table_allocator = GetDefaultAllocator();
}

// CLEANUP(steering): barrier: keeps the second null test of self after the load call
base::core::CAsset* fn_71010232cc(UnkResKey key) {
    UnkSoundEventsDef_l0232cc* self = static_cast<UnkSoundEventsDef_l0232cc*>(AllocateObject(0xa8, 0xc));
    Construct(self);
    if (self)
        self->PostConstruct();
    // Hides self from the compiler, so that the null path is not threaded past the second test.
    asm("" : "+r"(self));
    bool loaded = fn_71000171a0(self, reinterpret_cast<const char*>(&key), nullptr);
    if (self && !loaded) {
        self->Destroy();
        self = nullptr;
    }
    return reinterpret_cast<base::core::CAsset*>(self);
}
