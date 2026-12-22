// Unit 2702 (CAIComponent): a queue of timed entries (singly linked, with head, tail and count) is cut
// down from its tail until the total duration fits a limit; the last one left is shortened.
// Names and layouts are placeholders.
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkTimedKey_l110330 {
    s16 id;  // -1 for none
    u8 slot;  // 0xff for none
    u8 flags;
};

// What an entry holds (the part that is copied out); the destructor is the empty out-of-line one.
struct UnkTimedElem_l110330 {
    UnkTimedKey_l110330 key;  // 0x0
    f32 pos_x;                // 0x4
    f32 pos_y;                // 0x8
    u32 field_0xc;
    u32 field_0x10;
    f32 duration;  // 0x14
    f32 step_x;    // 0x18
    f32 step_y;    // 0x1c
    UnkTimedElem_l110330(const UnkTimedElem_l110330& other)
        : key(other.key),
          pos_x(other.pos_x),
          pos_y(other.pos_y),
          field_0xc(other.field_0xc),
          field_0x10(other.field_0x10),
          duration(other.duration),
          step_x(other.step_x),
          step_y(other.step_y) {}
    ~UnkTimedElem_l110330() { fn_71002874dc(this); }
};

struct UnkTimedNode_l110330 {
    UnkTimedElem_l110330 elem;
    UnkTimedNode_l110330* next;  // 0x20
};

struct UnkTimedQueue_l110330 {
    u8 pad_0x0[8];
    u32 count;  // 0x8
    u8 pad_0xc[4];
    UnkTimedNode_l110330* head;  // 0x10
    UnkTimedNode_l110330* tail;  // 0x18
    base::IAllocator* allocator;  // 0x20

    void Remove(UnkTimedNode_l110330* node) {
        UnkTimedNode_l110330* prev = nullptr;
        UnkTimedNode_l110330* cur = head;
        while (cur) {
            UnkTimedNode_l110330* next = cur->next;
            if (cur == node) {
                if (!prev) {
                    head = next;
                } else {
                    prev->next = next;
                    if (tail == node)
                        tail = prev;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                node->~UnkTimedNode_l110330();
                allocator->Free(node);
                return;
            }
            prev = cur;
            cur = next;
        }
    }
};

void fn_7101110330(UnkTimedQueue_l110330* self, f32 limit) {
    f32 total = 0.0f;
    for (UnkTimedNode_l110330* node = self->head; node; node = node->next) {
        UnkTimedElem_l110330 elem = node->elem;
        total += elem.duration;
    }
    while (UnkTimedNode_l110330* node = self->tail) {
        f32 excess = total - limit;
        if (!(excess > 0.0f))
            break;
        if (node->elem.key.id == -1 || node->elem.key.slot == 0xff || excess >= node->elem.duration) {
            total -= node->elem.duration;
            self->Remove(node);
        } else {
            node->elem.pos_x = excess * node->elem.step_x + node->elem.pos_x;
            node->elem.pos_y = excess * node->elem.step_y + node->elem.pos_y;
            node->elem.duration -= excess;
            break;
        }
    }
}
