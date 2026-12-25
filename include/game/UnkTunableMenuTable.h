#pragma once

// The table a tunable menu collects (CTunableMenuHelperClass, tools/tu_map.py) and the tunable manager takes:
// arrays of tunable values and their ids, side by side, laid out as base::global::CRntSmallDictionary. With it go
// the positions its walk uses (unit 111, base::tunable::CTunable).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "types.h"

// A tunable value (0x160 bytes), destroyed by fn_7100133be4.
struct UnkTunableMenuValue {
    u8 data[0x160];
    ~UnkTunableMenuValue() { fn_7100133be4(reinterpret_cast<UnkIdsString_133be4*>(this)); }
};

using UnkTunableMenuValues = base::global::CRntVector<UnkTunableMenuValue>;

// A position in the table: kind 2 points at an id and its values, kind 1 holds a pair of its own.
struct UnkTunableMenuIterator {
    union {
        struct {
            base::global::CStrId* key;
            UnkTunableMenuValues* values;
        } at;
        struct {
            base::global::CStrId key;
            UnkTunableMenuValues values;
        } own;
    };
    u32 kind;

    // The words of the pair that `at` does not cover are left unset, as in the original.
    UnkTunableMenuIterator(base::global::CStrId* key, UnkTunableMenuValues* values) {
        kind = 2;
        at.key = key;
        at.values = values;
    }
    ~UnkTunableMenuIterator() {
        switch (kind) {
        case 1:
            own.values.Free();
            own.key.Reset();
            [[fallthrough]];
        case 2:
            kind = 0;
        }
    }
    bool operator!=(const UnkTunableMenuIterator& o) const { return at.key != o.at.key; }
    UnkTunableMenuValues& operator*() { return kind == 2 ? *at.values : own.values; }
    UnkTunableMenuIterator& operator++() {
        ++at.key;
        ++at.values;
        return *this;
    }
};
static_assert(sizeof(UnkTunableMenuIterator) == 0x38, "UnkTunableMenuIterator layout");

struct UnkTunableMenuTable;
UnkTunableMenuIterator fn_71001336dc(const UnkTunableMenuTable* self);  // the first position
UnkTunableMenuIterator fn_71001336f0(const UnkTunableMenuTable* self);  // the end position
struct UnkRecordArrays_l097ab8;
void fn_7101097ab8(UnkRecordArrays_l097ab8* self);  // clears the table

struct UnkTunableMenuTable {
    UnkTunableMenuValues* values = nullptr;
    base::global::CStrId* keys = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;
    u32 flags = 2;
    base::IAllocator* allocator = GetDefaultAllocator();

    UnkTunableMenuTable() {}
    ~UnkTunableMenuTable() {
        fn_7101097ab8(reinterpret_cast<UnkRecordArrays_l097ab8*>(this));
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
    UnkTunableMenuIterator begin() { return fn_71001336dc(this); }
    UnkTunableMenuIterator end() { return fn_71001336f0(this); }
};
static_assert(sizeof(UnkTunableMenuTable) == 0x28, "UnkTunableMenuTable layout");

// Collects the menu's table (src/game/CTunableMenuHelperClass).
struct UnkTunableMenuHelper_b0105;
UnkTunableMenuTable fn_7100ade544(UnkTunableMenuHelper_b0105* self);
