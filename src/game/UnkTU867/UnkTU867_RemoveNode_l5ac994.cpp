// UnkTU867: removes the first node holding `value` from a singly linked list and frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPtrListNode.h"
#include "types.h"

struct UnkOwner_71005ac994 {
    u8 pad_0x0[0x10];
    u32 count;                    // 0x10
    UnkPtrListNode* head;         // 0x18
    UnkPtrListNode* tail;         // 0x20
    base::IAllocator* allocator;  // 0x28

    s32 IndexOf(void* value) const {
        u32 index = 0;
        for (UnkPtrListNode* node = head; node; node = node->next) {
            if (node->value == value)
                return index;
            ++index;
        }
        return -1;
    }

    UnkPtrListNode* Find(void* value) const {
        for (UnkPtrListNode* node = head; node; node = node->next) {
            if (node->value == value)
                return node;
        }
        return nullptr;
    }

    void Remove(UnkPtrListNode* target) {
        UnkPtrListNode* prev = nullptr;
        UnkPtrListNode* node = head;
        while (node) {
            UnkPtrListNode* next = node->next;
            if (node == target) {
                if (!prev) {
                    head = next;
                } else {
                    prev->next = next;
                    if (target == tail)
                        tail = prev;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                allocator->Free(target);
                return;
            }
            prev = node;
            node = next;
        }
    }
};

void fn_71005ac994(void* owner, void* value) {
    UnkOwner_71005ac994* self = static_cast<UnkOwner_71005ac994*>(owner);
    if (self->IndexOf(value) >= 0) {
        UnkPtrListNode* node = self->Find(value);
        if (node)
            self->Remove(node);
    }
}
