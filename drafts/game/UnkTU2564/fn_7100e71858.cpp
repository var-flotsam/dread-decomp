#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2564.h"
#include "base/UnkCloneCalls.h"
#include "base/UnkPooledStrId.h"

struct UnkIdWords4;
template <class T>
struct UnkKeyedArray;
void fn_7100e71984(UnkKeyedArray<UnkIdWords4>* self, u32 capacity);

// Gives a slot that holds no id yet another reference to the other's string.
static inline void CopyId(base::global::CStrId* slot, const base::global::CStrId& other) {
    slot->data = other.data;
    if (&g_unk_7101d47108->empty != slot->data)
        ++slot->data->ref_count;
}

// A value of the array: an id and four words.
struct Unk1_7100e71858 {
    base::global::CStrId field_0x0;  // 0x0
    u32 field_0x8;                   // 0x8
    u32 field_0xc;                   // 0xc
    u32 field_0x10;                  // 0x10
    u32 field_0x14;                  // 0x14

    // Copies into raw storage.
    void CopyFrom(const Unk1_7100e71858& other) {
        CopyId(&field_0x0, other.field_0x0);
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
    }
};

// Parallel arrays of values and id keys.
struct Unk0_7100e71858 {
    Unk1_7100e71858* values;  // 0x0
    base::global::CStrId* keys;   // 0x8
    u32 count;                    // 0x10
    u32 capacity;                 // 0x14
    u32 field_0x18;               // 0x18
    u32 flags;                    // 0x1c
    void* allocator;              // 0x20
};

// Copy-constructs the keyed array from another.
void fn_7100e71858(Unk0_7100e71858* self, const Unk0_7100e71858* other) {
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->field_0x18 = other->field_0x18;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100e71984(reinterpret_cast<UnkKeyedArray<UnkIdWords4>*>(self), other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        self->values[i].CopyFrom(other->values[i]);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        CopyId(&self->keys[i], other->keys[i]);
}
