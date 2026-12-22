// Unit 1102 (CXParasiteAIComponent hint): growing the table of colour bindings and their keys to hold
// `capacity` entries; the bindings are moved over and the old ones destroyed. Names and layouts are placeholders.
#include <new>
#include <string.h>

#include "base/UnkDestructors.h"
#include "base/color/CColor4F.h"
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

using base::color::CColor4F;

struct UnkColorBindings_e640c;

struct UnkIds_l6ebca4 {
    u64 touch_id;
    u64 absorb_id;
};

struct UnkBinding_l6ebca4 {
    UnkIds_l6ebca4 ids;
    base::UnkStrIdMemberOf<g_file_path_pool> effect;
    CColor4F first;
    CColor4F second;

    UnkBinding_l6ebca4(UnkBinding_l6ebca4&& other)
        : ids(other.ids), effect(static_cast<base::UnkStrIdMemberOf<g_file_path_pool>&&>(other.effect)),
          first(other.first), second(other.second) {}
};
static_assert(sizeof(UnkBinding_l6ebca4) == 0x38, "");

using UnkBindingTable_l6ebca4 = base::global::CRntSmallDictionary<u32, UnkBinding_l6ebca4>;

void fn_71006ebca4(UnkColorBindings_e640c* bindings, u32 capacity) {
    auto* self = reinterpret_cast<UnkBindingTable_l6ebca4*>(bindings);
    if (self->capacity >= capacity)
        return;
    UnkBinding_l6ebca4* values = static_cast<UnkBinding_l6ebca4*>(
        self->allocator->Allocate((u64)capacity * sizeof(UnkBinding_l6ebca4), 8, self->flags));
    u32* keys = static_cast<u32*>(self->allocator->Allocate((u64)capacity * sizeof(u32), 8, self->flags));
    if (UnkBinding_l6ebca4* old = self->values) {
        UnkBinding_l6ebca4* dst = values;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++old) {
            new (dst) UnkBinding_l6ebca4(static_cast<UnkBinding_l6ebca4&&>(*old));
            old->~UnkBinding_l6ebca4();
        }
        self->allocator->Free(self->values);
    }
    if (self->keys) {
        memcpy(keys, self->keys, (u64)self->count * sizeof(u32));
        self->allocator->Free(self->keys);
    }
    self->values = values;
    self->keys = keys;
    self->capacity = capacity;
}
