#pragma once

// The prop bag (UnkPropBagS7.h) seen as its record file: the entries' 0x18-byte records (position, key,
// kind), the file and the names. Writing a value for a string id puts it at the id's recorded position or
// at a new one and remembers the id; each value type's writer (fn_710033187c for floats and its copies) is
// compiled into the unit that uses it. Names and layouts are placeholders.
#include "base/UnkCloneRecords.h"
#include "base/UnkHashStream.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

#include <algorithm>

#include "UnkIter.h"
#include "UnkPropBagS7.h"

// The part of the string data read here: a 64-bit key at 0x30.
struct UnkStringDataKey {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

inline u64 KeyOf(const base::global::CStrId& id) {
    return reinterpret_cast<const UnkStringDataKey*>(id.data)->field_0x30;
}

struct UnkRecordEntry {
    u64 position;
    u64 key;
    u32 kind;

    UnkRecordEntry(u64 position, u64 key, u32 kind) : position(position), key(key), kind(kind) {}
    UnkRecordEntry(const UnkRecordEntry& other) : position(other.position), key(other.key), kind(other.kind) {}
};

struct UnkRecordWriter {
    base::global::CRntVector<UnkRecordEntry> entries;
    base::global::CRntFile file;
    base::UnkStrIdVec ids;

    UnkRecordEntry* End() { return entries.data + entries.count; }
    UnkRecordEntry* Find(const base::global::CStrId* id) {
        return std::find_if(UnkIter<UnkRecordEntry>{entries.data}, UnkIter<UnkRecordEntry>{End()},
                            [id](const UnkRecordEntry& e) { return e.key == KeyOf(*id); })
            .p;
    }
};
static_assert(__builtin_offsetof(UnkRecordWriter, file) == 0x28, "file");
static_assert(__builtin_offsetof(UnkRecordWriter, ids) == 0x60, "ids");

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
static inline void WriteValue(unk_prop_bag::UnkPropBag* bag, const base::global::CStrId& key, const T& value,
                              u32 kind) {
    UnkRecordWriter* self = reinterpret_cast<UnkRecordWriter*>(bag);
    const base::global::CStrId* id = &key;
    UnkRecordEntry* it = self->Find(id);
    u64 position = fn_710007c1a4(&self->file);
    if (it == self->End())
        self->entries.PushBackCopy(UnkRecordEntry(position, KeyOf(*id), kind));
    else
        position = it->position;
    CRntFile_Seek(&self->file, position, 0);
    CRntFile_WriteElements(&self->file, &value, sizeof(T), 1);
    base::UnkStrIdVec* ids = &self->ids;
    if (FindId(ids, *id) == &ids->data[ids->count])
        ids->PushBack(*id);
}
