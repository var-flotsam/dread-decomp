// Unit 2566 (CMinimapManager::CTunableMinimapManager): appends a u32 key and a 0x118-byte record (moved in) to the
// keyed array, growing it by its step when full, and returns the new last record.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "game/UnkKeyed118Value.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntSmallDictionary;

// As src/game/CMinimapManager/CTunableMinimapManager_Reserve118_b49.cpp defines it.
struct UnkKeyed118Array_b49;

// Appends `record` (moved) under `key`; returns the new last record.
static inline UnkKeyed118Value* AddMove(CRntSmallDictionary<u32, UnkKeyed118Value>* records, const u32* key,
                                        UnkKeyed118Value* record) {
    if (records->count == records->capacity)
        fn_7100eae334(reinterpret_cast<UnkKeyed118Array_b49*>(records), records->step + records->count);
    u32* slot = &records->keys[records->count];
    *slot = *key;
    new (&records->values[records->count]) UnkKeyed118Value(static_cast<UnkKeyed118Value&&>(*record));
    u32 n = ++records->count;
    return n != 0 ? &records->values[n] - 1 : records->values;
}

struct UnkRecord118_leae988;
struct UnkRecordArray_leae988;

UnkRecord118_leae988* fn_7100eae988(UnkRecordArray_leae988* self, const u32* key, UnkRecord118_leae988* record) {
    return reinterpret_cast<UnkRecord118_leae988*>(
        AddMove(reinterpret_cast<CRntSmallDictionary<u32, UnkKeyed118Value>*>(self), key,
                reinterpret_cast<UnkKeyed118Value*>(record)));
}
