// Unit 2563 (CMinimapData hint): copy constructor of a keyed array of 0x28-byte entries with string id
// keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapEntry_e5b944 {
    base::math::Vector3 field_0x0;
    base::math::Vector3 field_0xc;
    CStrId id;  // 0x18
    u16 field_0x20;
    u8 pad_0x22[6];

    UnkMinimapEntry_e5b944(const UnkMinimapEntry_e5b944& o)
        : field_0x0(o.field_0x0), field_0xc(o.field_0xc), id(o.id), field_0x20(o.field_0x20) {}
};
static_assert(sizeof(UnkMinimapEntry_e5b944) == 0x28, "placeholder layout");

struct UnkMinimapEntries_e5b944 {
    UnkMinimapEntry_e5b944* values;  // 0x0
    CStrId* keys;                    // 0x8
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
    for (u64 i = 0; i < self->count; ++i)
        new (&self->values[i]) UnkMinimapEntry_e5b944(other->values[i]);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->keys[i]) CStrId(other->keys[i]);
}
