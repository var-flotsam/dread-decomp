#pragma once

// A singly linked list of 8-byte values (count at +8, head and tail at +0x10/+0x18, nodes of
// {value, next} from an allocator at +0x20 with flags at +0x28): inserting before a node
// (fn_7100240a00 and its identical copies) inlines insert-after, push-front and push-back.
// The body from +8 is base::UnkLinkedList (base/UnkLinkedList.h), whose count is a union member:
// the original reloads it after storing node links.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

template <class Tag>
struct UnkSListNode {
    u64 value;
    UnkSListNode* next;
};

// The word before the list body.
struct UnkSListWord {
    u64 field_0x0;
};

template <class Tag>
struct UnkSList : UnkSListWord, UnkLinkedList<UnkSListNode<Tag>> {
    using Node = UnkSListNode<Tag>;
    using UnkLinkedList<Node>::count;
    using UnkLinkedList<Node>::head;
    using UnkLinkedList<Node>::tail;
    using UnkLinkedList<Node>::allocator;
    using UnkLinkedList<Node>::flags;

    __attribute__((always_inline)) Node* NewNode(const u64& v) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (n) {
            n->value = v;
            n->next = nullptr;
        }
        return n;
    }

    __attribute__((always_inline)) void PushFront(const u64& v) {
        Node* n = NewNode(v);
        if (!n)
            return;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            n->next = head;
            head = n;
            ++count;
        }
    }

    __attribute__((always_inline)) void PushBack(const u64& v) {
        Node* n = NewNode(v);
        if (!n)
            return;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            tail->next = n;
            n->next = nullptr;
            tail = n;
            ++count;
        }
    }

    __attribute__((always_inline)) void InsertAfter(Node* prev, const u64& v) {
        if (!prev) {
            PushFront(v);
            return;
        }
        if (count == 0) {
            PushBack(v);
            return;
        }
        Node* n = NewNode(v);
        if (!n)
            return;
        Node* next = prev->next;
        prev->next = n;
        n->next = next;
        if (!next)
            tail = n;
        ++count;
    }

    // Does nothing when `pos` isn't in the list.
    void InsertBefore(const u64& v, Node* pos) {
        Node* prev = nullptr;
        for (Node* it = head; it; prev = it, it = it->next)
            if (it == pos) {
                InsertAfter(prev, v);
                return;
            }
    }
};

}  // namespace base
