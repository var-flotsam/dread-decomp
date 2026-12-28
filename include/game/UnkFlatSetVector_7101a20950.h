#pragma once

// The callback-set array of game/UnkCallbackSetVector.h (sets of vtable 0x7101a20950) with the vtable as a plain
// field: the "set at index" functions zero a new element, then construct it (fn_7101113df0, fn_7101113f5c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/UnkCallbackSetVectorFwd.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkFlatSetElem_7101a20950 {
    void* vtable;
    ErasedValueVector path;  // 0x8
    u32 field_0x30;
    base::CountedRef owner;  // 0x38
    u32 field_0x40;

    void Construct() {
        vtable = &g_unk_7101a20998[2];
        path.data = nullptr;
        path.count = 0;
        path.capacity = 0;
        path.step = 10;
        path.grow_on_access = true;
        path.flags = 0xf;
        path.allocator = GetDefaultAllocator();
        field_0x30 = 0;
        vtable = &g_unk_7101a20950[2];
        owner.ptr = nullptr;
    }
};
static_assert(sizeof(UnkFlatSetElem_7101a20950) == 0x48, "UnkFlatSetElem_7101a20950 layout");

struct UnkFlatSetVector_7101a20950 {
    UnkFlatSetElem_7101a20950* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;

    void Reserve(u32 n) { fn_71011143d8(reinterpret_cast<UnkCallbackSetVector*>(this), n); }

    // Grows the array to hold `index`, when it is past the end and the array may grow.
    inline void GrowTo(u32 index) {
        if (grow_on_access && count <= index) {
            u32 n = capacity;
            if (n <= index && step != 0)
                n = (index / step + 1) * step;
            Reserve(n);
            Reserve(index + 1);
            for (u32 i = count; i < index + 1; ++i) {
                UnkFlatSetElem_7101a20950* element = new (&data[i]) UnkFlatSetElem_7101a20950();
                element->Construct();
            }
            count = index + 1;
        }
    }
};
