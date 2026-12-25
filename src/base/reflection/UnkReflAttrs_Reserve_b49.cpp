// From unit 70 of tools/tu_map.py (the attributes of src/base/reflection/Attributes.cpp): the
// reserve of the attribute arrays (CBlackboard.h's UnkPropertyArrays: 0x18-byte reflected values
// and their keys' string ids), fn_7100093dd0. Larger arrays are allocated, each value copied
// (fn_71000a179c) and destroyed (fn_71000a1c60), each key moved over (the old one left empty, then
// released), and the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;
using base::reflection::UnkReflValue;

void fn_7100093dd0(UnkPropertyArrays* self, u32 capacity) {
    if (self->capacity < capacity) {
        UnkReflValue* values = static_cast<UnkReflValue*>(
            self->allocator->Allocate((u64)capacity * sizeof(UnkReflValue), 8, self->flags));
        CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)capacity * sizeof(CStrId), 8, self->flags));
        if (self->values) {
            UnkReflValue* src = static_cast<UnkReflValue*>(self->values);
            UnkReflValue* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                fn_71000a179c(dst, src);
                fn_71000a1c60(src);
            }
            self->allocator->Free(self->values);
        }
        if (CStrId* old = self->ids) {
            // A 64-bit index for the new array beside the 32-bit counter (as fn_710000542c).
            u64 j = 0;
            for (u32 i = 0; i < self->count; ++i, ++j, ++old) {
                __builtin_memcpy(&ids[j], old, sizeof(CStrId));
                StringPool* pool = g_string_pool;
                old->data = &pool->empty;
                if ((pool = g_string_pool)) {
                    if (old->data != &pool->empty) {
                        --old->data->ref_count;
                        if (old->data->ref_count == 0) {
                            StringPool_Release(pool, old->data);
                            pool = g_string_pool;
                        }
                    }
                    old->data = &pool->empty;
                }
            }
            self->allocator->Free(self->ids);
        }
        self->values = values;
        self->ids = ids;
        self->capacity = capacity;
    }
}
