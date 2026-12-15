// Unit 2563 (CMinimapData hint): copy constructor of a keyed array of 0x28-byte entries with shared
// string-data keys. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkMinimapEntry_e5b944 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    StringPoolEntry* name;
    u16 field_0x20;
    u8 pad_0x22[6];
};
static_assert(sizeof(UnkMinimapEntry_e5b944) == 0x28, "placeholder layout");

struct UnkMinimapEntries_e5b944 {
    UnkMinimapEntry_e5b944* values;  // 0x0
    StringPoolEntry** keys;          // 0x8
    u32 count;                       // 0x10
    u32 capacity;                    // 0x14
    u32 step;                        // 0x18
    u32 flags;                       // 0x1c
    u64 allocator;                   // 0x20
};

void fn_7100e5b944(UnkMinimapEntries_e5b944* self, const UnkMinimapEntries_e5b944* other) {
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100e5ba88(self, other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        const UnkMinimapEntry_e5b944* src = &other->values[i];
        UnkMinimapEntry_e5b944* dst = &self->values[i];
        dst->field_0x0 = src->field_0x0;
        dst->field_0x4 = src->field_0x4;
        dst->field_0x8 = src->field_0x8;
        dst->field_0xc = src->field_0xc;
        dst->field_0x10 = src->field_0x10;
        dst->field_0x14 = src->field_0x14;
        StringPoolEntry* name = src->name;
        dst->name = name;
        if (&g_string_pool->empty != name)
            ++name->ref_count;
        dst->field_0x20 = src->field_0x20;
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        StringPoolEntry* key = other->keys[i];
        self->keys[i] = key;
        if (&g_string_pool->empty != key)
            ++key->ref_count;
    }
}
