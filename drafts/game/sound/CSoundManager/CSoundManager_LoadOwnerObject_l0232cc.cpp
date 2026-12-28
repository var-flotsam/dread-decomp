// sound::CSoundManager unit: creates the sound owner object (a 0xa8-byte object with an array of owning
// pointers at +0x58 and a table at +0x80), runs its post-construction slot, loads it from a key and
// destroys it again when the load fails.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCache.h"
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

void fn_7101028988(void* self, u32 capacity, u32 flags);

struct UnkSoundOwner_l0232cc {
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

    void PostConstruct() { reinterpret_cast<void (*)(UnkSoundOwner_l0232cc*)>(vtable[3])(this); }
    void Destroy() { reinterpret_cast<void (*)(UnkSoundOwner_l0232cc*)>(vtable[2])(this); }
};

static inline UnkSoundOwner_l0232cc* LoadOwner_l0232cc(UnkSoundOwner_l0232cc* self, const char* key) {
    if (self)
        self->PostConstruct();
    UnkSoundOwner_l0232cc* owner = self;
    bool loaded = fn_71000171a0(owner, key, nullptr);
    if (loaded)
        return owner;
    if (owner)
        owner->Destroy();
    return nullptr;
}

void* fn_71010232cc(const char* key) {
    UnkSoundOwner_l0232cc* self = static_cast<UnkSoundOwner_l0232cc*>(AllocateObject(0xa8, 0xc));
    fn_7100016ad8(self);
    self->vtable = g_unk_7101cac688 + 2;
    fn_7101028988(self->objects, 0x40, 0xb);
    self->table_values = nullptr;
    self->table_keys = nullptr;
    self->table_count = 0;
    self->table_capacity = 0;
    self->table_step = 10;
    self->table_flags = 0xe;
    self->table_allocator = GetDefaultAllocator();
    return LoadOwner_l0232cc(self, key);
}
