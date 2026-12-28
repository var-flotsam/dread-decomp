#pragma once

// Unit 369's tracker (tools/tu_map.py): a list of objects per cell, and the listeners told when an object is
// added to its cell's list or taken out of it. The lists and the listeners hold an object as a u64: its
// address.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/DeferredSet.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkOwnedList;

struct UnkClone_fn_71002b1eac;
using UnkTrackerListeners = base::DeferredSet<base::DeferredCallback<u64>>;
extern template void base::refl_DeferredInvoke<UnkClone_fn_71002b1eac, u64>(UnkTrackerListeners*, const u64*);

UnkOwnedList* GrowOwnedListArrayAndGetListAt(base::global::CRntVector<UnkOwnedList>* self, u32 index);

struct UnkTrackedObject {
    u16 field_0x0;
    u16 cell;  // 0x2
};

using UnkTrackedObjectList = base::global::CRntVector<u64>;

struct UnkObjectTracker {
    base::global::CRntVector<UnkOwnedList> cells;  // 0x0
    UnkTrackerListeners added;                     // 0x28
    UnkTrackerListeners removed;                   // 0xa8

    // The list of the cell `object` is in.
    UnkTrackedObjectList* ListOf(u64 object) {
        u32 cell = reinterpret_cast<const UnkTrackedObject*>(object)->cell;
        return reinterpret_cast<UnkTrackedObjectList*>(GrowOwnedListArrayAndGetListAt(&cells, cell));
    }
};
static_assert(__builtin_offsetof(UnkObjectTracker, added) == 0x28, "UnkObjectTracker::added");
static_assert(__builtin_offsetof(UnkObjectTracker, removed) == 0xa8, "UnkObjectTracker::removed");

// Where `object` is in the list, or the end. The found element and the end are each returned where they are
// known: the callers' comparison with the end is made once per path.
inline u64* FindTracked(UnkTrackedObjectList* list, u64 object) {
    for (u32 i = 0; i < list->count; ++i)
        if (list->data[i] == object)
            return &list->data[i];
    return list->end();
}
