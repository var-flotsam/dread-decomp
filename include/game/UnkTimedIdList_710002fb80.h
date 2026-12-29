#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkTimedIdNode_710002fb80 {
    base::global::CStrId id;
    f32 time;                         // 0x8
    UnkTimedIdNode_710002fb80* next;  // 0x10

    // Counts the timer down and says whether it has run out; a negative time never does.
    bool Tick(f32 dt) {
        if (time >= 0.0f) {
            time -= dt;
            return time <= 0.0f;
        }
        return false;
    }
};

struct UnkTimedIdIterator_710002fb80 {
    UnkTimedIdNode_710002fb80* node;

    UnkTimedIdNode_710002fb80* operator->() const { return node; }
    UnkTimedIdIterator_710002fb80& operator++() {
        node = node->next;
        return *this;
    }
    bool operator!=(const UnkTimedIdIterator_710002fb80& other) const { return node != other.node; }
};

struct UnkTimedIdList_710002fb80 {
    using Node = UnkTimedIdNode_710002fb80;
    using Iterator = UnkTimedIdIterator_710002fb80;

    u64 field_0x0;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u64 field_0x28;
    base::DeferredSet<base::DeferredCallback<bool>> field_0x30;

    Iterator begin() { return Iterator{head}; }
    Iterator end() { return Iterator{nullptr}; }

    // Unlinks the node at `at`, destroys and frees it, and returns the one after it (the end when it is not in
    // the list).
    Iterator Erase(Iterator at) {
        Node* last = nullptr;
        Node* it = head;
        while (it) {
            Node* prev = last;
            last = it;
            it = it->next;
            if (last == at.node) {
                if (prev) {
                    prev->next = it;
                    if (tail == at.node)
                        tail = prev;
                } else {
                    head = it;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                at->id.Reset();
                allocator->Free(at.node);
                break;
            }
        }
        return Iterator{it};
    }
};
