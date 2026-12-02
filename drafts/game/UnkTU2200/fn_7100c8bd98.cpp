// Unit 2200 (CCutSceneDef hint): copy-constructs a keyed array (entries of two string ids and a word,
// plus string id keys). Names and layouts are placeholders.
#include <new>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkEntry_c8bd98 {
    CStrId a;  // 0x0
    CStrId b;  // 0x8
    u32 value;  // 0x10
    u32 pad_0x14;

    UnkEntry_c8bd98(const UnkEntry_c8bd98& o) : a(o.a), b(o.b), value(o.value) {}
};
static_assert(sizeof(UnkEntry_c8bd98) == 0x18, "layout");

struct UnkEntries_c8bd98 {
    UnkEntry_c8bd98* values;  // 0x0
    CStrId* keys;             // 0x8
    u32 count;                // 0x10
    u32 capacity;             // 0x14
    u32 step;                 // 0x18
    u32 flags;                // 0x1c
    u64 allocator;            // 0x20
};

void fn_7100c8bec8(UnkEntries_c8bd98*, u32);

void fn_7100c8bd98(UnkEntries_c8bd98* self, const UnkEntries_c8bd98* other) {
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100c8bec8(self, other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->values[i]) UnkEntry_c8bd98(other->values[i]);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->keys[i]) CStrId(other->keys[i]);
}
