// Unit 365: copy constructor of a dictionary of string ids to reference-counted resources.
// Names are placeholders.
#include <new>

#include "base/UnkCountedResource.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkCountedRef_l2a6d38.h"
#include "types.h"

using base::global::CStrId;
using UnkCountedRefArrays_l2a6d38 = base::global::CRntSmallDictionary<CStrId, UnkCountedRef_l2a6d38>;

void fn_71002a6d38(UnkCountedRefArrays_l2a6d38* self, u32 new_capacity);

void fn_71002a6ab8(UnkCountedRefArrays_l2a6d38* self, const UnkCountedRefArrays_l2a6d38* other) {
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_71002a6d38(self, other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        UnkCountedRef_l2a6d38* dst = self->values;
        const UnkCountedRef_l2a6d38* src = other->values;
        dst[i].ptr = nullptr;
        UnkCountedResource* res = src[i].ptr;
        if (res) {
            ++res->ref_count;
            UnkCountedResource* old = dst[i].ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            dst[i].ptr = res;
        }
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->keys[i]) CStrId(other->keys[i]);
}
