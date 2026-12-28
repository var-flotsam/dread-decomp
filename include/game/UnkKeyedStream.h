#pragma once

// A stream of values written under pointer-sized keys: the start of a property bag (game/PropertyBag.h),
// as the writers see it that take a key instead of a string id. Each value has a record of where it is in
// the stream and a kind letter for its type ('f' float, 'b' bool, 's' string, 'v' vector, among others).
//
// Each writer calls std::find_if(out->begin(), out->end(), UnkKeyIs{key}) in its own body: one inline helper
// around it and the compiler rotates the search loop another way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkHashStream.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "types.h"

// Where one value is: its position in the stream, its key and its kind letter.
struct UnkKeyedRecord {
    u64 position;
    const void* key;  // 0x8
    u32 kind;         // 0x10

    UnkKeyedRecord(u64 position, const void* key, u32 kind) : position(position), key(key), kind(kind) {}
    UnkKeyedRecord(const UnkKeyedRecord& other) : position(other.position), key(other.key), kind(other.kind) {}
};
static_assert(sizeof(UnkKeyedRecord) == 0x18, "UnkKeyedRecord size");

// A position in the records.
struct UnkKeyedRecordIter {
    UnkKeyedRecord* record;

    UnkKeyedRecord& operator*() const { return *record; }
    UnkKeyedRecord* operator->() const { return record; }
    UnkKeyedRecordIter& operator++() {
        ++record;
        return *this;
    }
    bool operator==(const UnkKeyedRecordIter& other) const { return record == other.record; }
    bool operator!=(const UnkKeyedRecordIter& other) const { return record != other.record; }
};

// Whether a record is the one of `*key`.
struct UnkKeyIs {
    const void* const* key;

    bool operator()(const UnkKeyedRecord& record) const { return record.key == *key; }
};

struct UnkKeyedStream {
    base::global::CRntVector<UnkKeyedRecord> records;
    base::global::CRntFile stream;  // 0x28

    UnkKeyedRecordIter begin() { return {records.data}; }
    UnkKeyedRecordIter end() { return {records.data + records.count}; }
};
static_assert(__builtin_offsetof(UnkKeyedStream, stream) == 0x28, "UnkKeyedStream::stream");
