#pragma once

// An array of string ids, moved by releasing its own ids and taking over the other's buffer; the value
// of an iterator over a keyed collection of (string id, array) pairs. Its move assignment is compiled into
// CAccessPointComponent's unit (fn_7100a749e4) and unit 2563's (fn_7100e5c990).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "types.h"

struct UnkIdArray_la749e4 {
    UnkElemArray<base::global::CStrId> items;

    // Releases every id; the buffer is kept.
    void Clear() {
        for (u32 i = 0; i < items.count; ++i)
            items.data[i].Reset();
        items.count = 0;
    }

    UnkIdArray_la749e4& operator=(UnkIdArray_la749e4&& other) {
        if (this != &other) {
            Clear();
            items.allocator = other.items.allocator;
            items.flags = other.items.flags;
            items.step = other.items.step;
            items.field_0x14 = other.items.field_0x14;
            items.count = other.items.count;
            items.capacity = other.items.capacity;
            items.data = other.items.data;
            other.items.data = nullptr;
            other.items.count = 0;
            other.items.capacity = 0;
        }
        return *this;
    }
};
static_assert(sizeof(UnkIdArray_la749e4) == 0x28, "UnkIdArray_la749e4 layout");

using UnkIdArrayValue_la749e4 = base::UnkIterValue<UnkIdArray_la749e4, base::global::CStrId>;
