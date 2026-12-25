#pragma once

// CGooplotAIComponent's layout (tools/tu_map.py unit 851), as far as the sources that include this know it: the
// owner and the list of jump points at +0x14808 (the unit header game/CGooplotAIComponent.h stays declarations
// only).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "game/UnkXformNode.h"
#include "types.h"

// One jump point of the list.
struct UnkGooplotPoint {
    base::math::Vector3 value;
    u8 pad_0xc[0x4];
    UnkGooplotPoint* next;  // 0x10
};

struct UnkGooplotPointList : base::UnkLinkedList<UnkGooplotPoint> {
    // Unlinks and frees the node at `index`; nothing happens past the end.
    void RemoveAt(u32 index) {
        UnkGooplotPoint* prev = nullptr;
        u32 i = 0;
        for (UnkGooplotPoint* node = head; node;) {
            UnkGooplotPoint* next = node->next;
            if (i == index) {
                if (prev) {
                    prev->next = next;
                    if (node == tail)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                allocator->Free(node);
                return;
            }
            prev = node;
            node = next;
            ++i;
        }
    }
};

namespace base::reflection {
struct ReflectedObject;
}
struct UnkFlagged;
struct UnkGooplotAI;
struct UnkSource_7100286798;

// The owner (the actor): its transform at +0x38, its movement component, the AI component at +0x240 and
// the flags set when it turns (+0x3c0) or moves (+0x3b0).
struct UnkGooplotOwner {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    base::reflection::ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x20];
    UnkFlagged* field_0x218;
    u8 pad_0x220[0x20];
    UnkGooplotAI* ai;  // 0x240
    u8 pad_0x248[0x3b0 - 0x248];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};
static_assert(__builtin_offsetof(UnkGooplotOwner, ai) == 0x240, "placeholder layout");
static_assert(__builtin_offsetof(UnkGooplotOwner, field_0x3c0) == 0x3c0, "placeholder layout");

struct UnkGooplotAI {
    u8 pad_0x0[0x10];
    UnkSource_7100286798* nav_source;  // 0x10, what fn_7100413fd0 reads the navigation flags from
    u8 pad_0x18[0x18];
    UnkGooplotOwner* owner;  // 0x30
    u8 pad_0x38[0x147f8 - 0x38];
    s32 jumps;  // 0x147f8, the jumps left (the tunable's count at reset)
    u8 pad_0x147fc[0xc];
    UnkGooplotPointList points;  // 0x14808
    u8 pad_0x14830[0x14871 - 0x14830];
    bool field_0x14871;
};
static_assert(__builtin_offsetof(UnkGooplotAI, points) == 0x14808, "placeholder layout");
static_assert(__builtin_offsetof(UnkGooplotAI, field_0x14871) == 0x14871, "placeholder layout");
