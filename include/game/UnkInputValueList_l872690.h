#pragma once

// The list of input values that CInputComponent and its input block (UnkTU1325) pass on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CEmmyProtoAIComponent.h"
#include "types.h"

// A singly linked list of u32 values whose nodes come from an allocator.
struct UnkInputValueList_l872690 {
    struct Node {
        u32 value;
        Node* next;
    };
    void* vtable;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkInputValueList_l872690()
        : vtable(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()),
          flags(0x13) {}

    UnkInputValueList_l872690(const UnkInputValueList_l872690& other)
        : vtable(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr), allocator(other.allocator),
          flags(other.flags) {
        for (Node* it = other.head; it; it = it->next)
            PushBack(it->value);
    }

    ~UnkInputValueList_l872690() {
        vtable = g_unk_7101a46040 + 2;
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    void PushBack(const u32& v) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!n)
            return;
        n->value = v;
        n->next = nullptr;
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
};
