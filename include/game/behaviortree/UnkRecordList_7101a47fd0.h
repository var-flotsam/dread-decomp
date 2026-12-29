#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPtrListNode.h"
#include "types.h"

struct UnkRecord_b257g;

extern char g_unk_7101a47fd0[];

// A list of records (vtable g_unk_7101a47fd0), its nodes from `allocator` with `tag`.
struct UnkRecordList_7101a47fd0 {
    void* vtable;
    u32 count;
    UnkPtrListNode* head;
    UnkPtrListNode* tail;
    base::IAllocator* allocator;
    u32 tag;

    UnkRecordList_7101a47fd0()
        : vtable(g_unk_7101a47fd0 + 0x10), count(0), head(nullptr), tail(nullptr),
          allocator(GetDefaultAllocator()), tag(0x13) {}
    ~UnkRecordList_7101a47fd0() {
        vtable = g_unk_7101a47fd0 + 0x10;
        if (UnkPtrListNode* node = head) {
            base::IAllocator* freer = allocator;
            do {
                UnkPtrListNode* next = node->next;
                freer->Free(node);
                node = next;
            } while (node);
        }
    }

    void PushBack(UnkRecord_b257g* value) {
        auto* node = static_cast<UnkPtrListNode*>(
            allocator->Allocate(sizeof(UnkPtrListNode), 8, tag));
        if (!node)
            return;
        node->value = value;
        node->next = nullptr;
        if (count == 0) {
            tail = node;
            head = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
    }
};
