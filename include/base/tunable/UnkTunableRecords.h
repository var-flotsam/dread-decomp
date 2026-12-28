#pragma once

// The CTunable unit's array of 0x160-byte records, each named by a string id, and its search by name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkTunableRecord {
    base::global::CStrId name;        // 0x0
    base::global::CStrId field_0x8;   // 0x8
    base::global::CStrId field_0x10;  // 0x10
    UnkTunableLine line;              // 0x18
};
static_assert(sizeof(UnkTunableRecord) == 0x160, "UnkTunableRecord placeholder layout");

// A forward iterator over the records.
struct UnkTunableRecordIter {
    UnkTunableRecord* record;

    UnkTunableRecord& operator*() const { return *record; }
    UnkTunableRecordIter& operator++() {
        ++record;
        return *this;
    }
    bool operator==(const UnkTunableRecordIter& other) const { return record == other.record; }
    bool operator!=(const UnkTunableRecordIter& other) const { return record != other.record; }
};

struct UnkTunableRecords {
    UnkTunableRecord* data;  // 0x0
    u32 count;               // 0x8

    UnkTunableRecordIter begin() const { return {data}; }
    UnkTunableRecordIter end() const { return {data + count}; }

    // The record named `key`, or end().
    UnkTunableRecordIter Find(base::global::CStrId key) const {
        for (UnkTunableRecordIter it = begin(), last = end(); it != last; ++it)
            if ((*it).name.data == key.data)
                return it;
        return end();
    }
};
