#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU270.h"
#include "game/UnkTU301.h"
#include "types.h"

struct UnkBoxSlot {
    u8 bytes[0x40];
};

// An array of 0x40-byte slots; SlotAt grows it through fn_71001ec680 and fills the new ones with fn_710021234c.
struct UnkBoxArray {
    UnkBoxSlot* data;  // 0x0
    u32 count;         // 0x8
    u32 capacity;      // 0xc
    u32 step;          // 0x10
    bool grows;        // 0x14
};

static inline UnkBoxSlot* SlotAt(UnkBoxArray* v, u32 index) {
    if (v->grows && v->count <= index) {
        u32 n = v->capacity;
        if (n <= index && v->step != 0)
            n = (index / v->step + 1) * v->step;
        auto* vec = reinterpret_cast<base::global::CRntVector<UnkTreeNode_ovb0254>*>(v);
        fn_71001ec680(vec, n);
        fn_71001ec680(vec, index + 1);
        for (u32 i = v->count; i < index + 1; ++i)
            fn_710021234c(reinterpret_cast<UnkViewBox_b0247*>(&v->data[i]));
        v->count = index + 1;
    }
    return &v->data[index];
}
