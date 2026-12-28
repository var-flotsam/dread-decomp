#pragma once

// Writing a value into a property bag (game/PropertyBag.h): the value goes to its id's recorded position in
// the stream, or to a new one with a new record, and the id is remembered. Each value type's writer
// (fn_710033187c for floats and its copies) is compiled into the unit that uses it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

#include <algorithm>

#include "UnkIter.h"
#include "PropertyBagS7.h"

// The part of the string data read here: a 64-bit key at 0x30.
struct UnkStringDataKey {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

inline u64 KeyOf(const base::global::CStrId& id) {
    return reinterpret_cast<const UnkStringDataKey*>(id.data)->field_0x30;
}

// The record of the value written under `id`, or the end.
inline PropertyRecord* FindRecord(PropertyBag* bag, const base::global::CStrId* id) {
    PropertyRecord* end = bag->records.data + bag->records.count;
    return std::find_if(UnkIter<PropertyRecord>{bag->records.data}, UnkIter<PropertyRecord>{end},
                        [id](const PropertyRecord& r) { return r.key == KeyOf(*id); })
        .p;
}

// The first of `ids` with the same string as `id`, or the end.
inline base::global::CStrId* FindId(base::UnkStrIdVec* ids, const base::global::CStrId& id) {
    base::global::CStrId* data = ids->data;
    u32 n = ids->count;
    for (u32 i = 0; i < n; ++i)
        if (data[i].data == id.data)
            return &data[i];
    return &data[n];
}

// Writes `value` for `key` with the record kind `kind` (a type letter: 'f', 'b', 'i', 'v').
template <class T>
static inline void WriteValue(PropertyBag* bag, const base::global::CStrId& key, const T& value, u32 kind) {
    const base::global::CStrId* id = &key;
    PropertyRecord* it = FindRecord(bag, id);
    u64 position = fn_710007c1a4(&bag->stream);
    if (it == bag->records.data + bag->records.count)
        bag->records.PushBackCopy(PropertyRecord(position, KeyOf(*id), kind));
    else
        position = it->position;
    CRntFile_Seek(&bag->stream, position, 0);
    CRntFile_WriteElements(&bag->stream, &value, sizeof(T), 1);
    // The ids as base::UnkStrIdVec: the original grows them through the out-of-line Reserve (fn_710000542c).
    base::UnkStrIdVec* ids = reinterpret_cast<base::UnkStrIdVec*>(&bag->names);
    if (FindId(ids, *id) == &ids->data[ids->count])
        ids->PushBack(*id);
}
