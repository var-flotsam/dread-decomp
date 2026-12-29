// CMultiModelUpdaterComponent's unit (tools/tu_map.py unit 1426): fn_7100938ebc selects the model
// named by a string id, as the reflected setter fn_7100939440
// (CMultiModelUpdaterComponent_ReflSet_A5_b67.cpp) does inline: when it differs from the current one
// (+0x210), the model map (entries of 0x20 at +0x1e8, keys at +0x1f0, count at +0x1f8) has it and
// fn_7100938fcc accepts the entry, it takes the name; it returns whether it did.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CMultiModelUpdaterComponent.h"
#include "game/UnkMultiModel_A5_b67.h"
#include "game/UnkModelValue_b0119.h"
#include "types.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntVector.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkMultiModel_b0119;

bool CMultiModelUpdaterComponent_SelectModelByName(UnkMultiModel_b0119* updater, const CStrId& name) {
    UnkMultiModel_A5_b67* self = reinterpret_cast<UnkMultiModel_A5_b67*>(updater);
    if (self->name.data == name.data)
        return false;
    UnkModelEntry_A5_b67* it = self->Find(name.data);
    if (it == self->values + self->count)
        return false;
    if (!fn_7100938fcc(self, it))
        return false;
    self->name = name;
    return true;
}

// CMultiModelUpdaterComponent's unit (tools/tu_map.py unit 1426): fn_7100939678 grows the model
// map's two arrays (0x20-byte entries, string-id keys) to a new capacity: each entry is
// copy-constructed into the new array (fn_7100939804) and destroyed (fn_7100938dec), each key moved;
// the old arrays are freed. Names and layouts are placeholders.

// Its keys are string ids, each moved, the old one left holding the empty id and then released in
// two steps (as CStrId::Reset).
using UnkModelMap_b0119 = base::global::CRntSmallDictionary<base::UnkPooledString, UnkModelValue_b0119>;

void fn_7100939678(UnkModelMap_b0119* self, u32 capacity) {
    if (self->capacity >= capacity)
        return;
    auto* values = static_cast<UnkModelValue_b0119*>(
        self->allocator->Allocate((u64)capacity * sizeof(UnkModelValue_b0119), 8, self->flags));
    auto* keys = static_cast<base::UnkPooledString*>(
        self->allocator->Allocate((u64)capacity * sizeof(base::UnkPooledString), 8, self->flags));
    if (self->values) {
        UnkModelValue_b0119* src = self->values;
        UnkModelValue_b0119* dst = values;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            fn_7100939804(dst, src);
            fn_7100938dec(reinterpret_cast<base::core::CAssetLink*>(src));
        }
        self->allocator->Free(self->values);
    }
    if (self->keys) {
        base::UnkPooledString* src = self->keys;
        u64 j = 0;
        for (u32 i = 0; i < self->count; ++i, ++j, ++src) {
            keys[j].data = src->data;
            StringPool* pool = g_string_pool;
            src->data = &pool->empty;
            if ((pool = g_string_pool)) {
                if (src->data != &pool->empty) {
                    --src->data->ref_count;
                    if (src->data->ref_count == 0) {
                        StringPool_Release(pool, src->data);
                        pool = g_string_pool;
                    }
                }
                src->data = &pool->empty;
            }
        }
        self->allocator->Free(self->keys);
    }
    self->values = values;
    self->keys = keys;
    self->capacity = capacity;
}
