#pragma once

// CGooplotAIComponent's layout (tools/tu_map.py unit 851), as far as the sources that include this know it: the
// owner and the list of jump points at +0x14808 (the unit header game/CGooplotAIComponent.h stays declarations
// only). Names and layouts are placeholders.
#include "base/UnkLinkedList.h"
#include "game/UnkXformNode.h"
#include "types.h"

// One jump point of the list.
struct UnkGooplotPoint {
    UnkVec3f value;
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
                    if (tail == node)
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

// The owner, as far as its transform at +0x38.
struct UnkGooplotOwner {
    u8 pad_0x0[0x38];
    UnkXform xform;  // 0x38
};

struct UnkGooplotAI {
    u8 pad_0x0[0x30];
    UnkGooplotOwner* owner;  // 0x30
    u8 pad_0x38[0x147d0];
    UnkGooplotPointList points;  // 0x14808
};
static_assert(__builtin_offsetof(UnkGooplotAI, points) == 0x14808, "placeholder layout");
