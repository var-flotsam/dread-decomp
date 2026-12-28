#pragma once

// base::LinkedList<T> (inferred name; no reflection type, RTTI or string names it): a singly linked list whose nodes come
// from its allocator, 0x30 bytes. GUI::CLabel keeps its pages in one and each page its lines (game/GUI/LabelPages.h), and
// GUI::CScene3D its props (game/GUI/SceneProps.h). Each kind of element has a virtual table of its own (0x7101cb65f8,
// 0x7101cb65d8 and 0x7101a9ebc8) that holds the two destructors; they free the nodes and leave the elements alone.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

template <class T>
struct LinkedList {
    struct Node {
        T value;
        Node* next;
    };

    virtual ~LinkedList();

    u32 count;              // 0x8
    Node* first;            // 0x10
    Node* last;             // 0x18
    IAllocator* allocator;  // 0x20
    u32 allocation_flags;   // 0x28: what the nodes are allocated with

    Node* NewNode(const T& value) {
        Node* node = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, allocation_flags));
        if (node) {
            node->value = value;
            node->next = nullptr;
        }
        return node;
    }

    void PushFront(const T& value) {
        Node* node = NewNode(value);
        if (!node)
            return;
        if (count == 0) {
            first = last = node;
            count = 1;
        } else {
            node->next = first;
            first = node;
            ++count;
        }
    }

    void PushBack(const T& value) {
        Node* node = NewNode(value);
        if (!node)
            return;
        if (count == 0) {
            first = last = node;
            count = 1;
        } else {
            last->next = node;
            node->next = nullptr;
            last = node;
            ++count;
        }
    }

    // Unlinks `node` and frees it; does nothing when it isn't in the list.
    void Remove(Node* node) {
        Node* prev = nullptr;
        for (Node* cur = first; cur;) {
            Node* next = cur->next;
            if (cur == node) {
                if (prev) {
                    prev->next = next;
                    if (last == node)
                        last = prev;
                } else {
                    first = next;
                }
                if (--count == 0) {
                    first = nullptr;
                    last = nullptr;
                }
                allocator->Free(node);
                return;
            }
            prev = cur;
            cur = next;
        }
    }
};

}  // namespace base
