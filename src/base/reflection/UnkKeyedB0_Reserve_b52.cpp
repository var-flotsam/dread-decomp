// Unit 83 of tools/tu_map.py (base::reflection): the reserve of a keyed array of 0xb0-byte records with
// string-id keys, a copy of fn_7100093dd0 (src/base/reflection/UnkReflAttrs_Reserve_b49.cpp) for the
// records of src/base/reflection/UnkReflKeyedB0_b44.cpp: each record moved (fn_7100097d18) and the old
// one destroyed (fn_71000e70c4), each key moved over and the old one released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;

struct UnkRecordB0_b44a1;  // the record as src/base/reflection/UnkReflKeyedB0_b44.cpp names it
// As src/game_s1/fn_71000dbc34.cpp declares it.
void fn_7100097d18(void* self, void* other);

namespace {
struct RecordB0 {
    u64 words[0xb0 / 8];
};
}  // namespace

using UnkKeyedB0Arrays_b52 = base::global::CRntSmallDictionary<CStrId, void>;

static void Reserve(UnkKeyedB0Arrays_b52* self, u32 capacity) {
    if (self->capacity < capacity) {
        RecordB0* values =
            static_cast<RecordB0*>(self->allocator->Allocate((u64)capacity * sizeof(RecordB0), 8, self->flags));
        CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)capacity * sizeof(CStrId), 8, self->flags));
        if (self->values) {
            RecordB0* src = static_cast<RecordB0*>(self->values);
            RecordB0* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                fn_7100097d18(dst, src);
                fn_71000e70c4(reinterpret_cast<UnkRecordB0_b44a1*>(src));
            }
            self->allocator->Free(self->values);
        }
        if (CStrId* old = self->keys) {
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
            self->allocator->Free(self->keys);
        }
        self->values = values;
        self->keys = ids;
        self->capacity = capacity;
    }
}

// As src/clones/clones_00.cpp declares it.
void fn_71000dcd2c(void* self, u32 capacity) {
    Reserve(static_cast<UnkKeyedB0Arrays_b52*>(self), capacity);
}
