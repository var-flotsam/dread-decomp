// Unit 39: counts down the timers of a keyed list and removes the entries that run out (a negative time never
// does), telling the callbacks when the list becomes empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU39.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CStrId;

// The list, its node and its iterator are the ones of UnkTU39_RemoveKey_l02ffb4.cpp.
struct UnkTimedKeyNode_l02fb80 {
    CStrId id;
    f32 time;                       // 0x8
    UnkTimedKeyNode_l02fb80* next;  // 0x10

    // Counts the timer down and says whether it has run out; a negative time never does.
    bool Tick(f32 dt) {
        if (time >= 0.0f) {
            time -= dt;
            return time <= 0.0f;
        }
        return false;
    }
};

struct UnkTimedKeyIterator_l02fb80 {
    UnkTimedKeyNode_l02fb80* node;

    UnkTimedKeyNode_l02fb80* operator->() const { return node; }
    UnkTimedKeyIterator_l02fb80& operator++() {
        node = node->next;
        return *this;
    }
    bool operator!=(const UnkTimedKeyIterator_l02fb80& other) const { return node != other.node; }
};

struct UnkTimedKeyList_l02fb80 {
    using Node = UnkTimedKeyNode_l02fb80;
    using Iterator = UnkTimedKeyIterator_l02fb80;

    u64 field_0x0;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u64 field_0x28;
    DeferredSet<DeferredCallback<bool>> on_change;  // 0x30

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

void fn_710002fb80(void* list, f32 dt) {
    UnkTimedKeyList_l02fb80* self = static_cast<UnkTimedKeyList_l02fb80*>(list);
    u32 old_count = self->count;
    UnkTimedKeyIterator_l02fb80 it = self->begin();
    while (it != self->end()) {
        if (it->Tick(dt))
            it = self->Erase(it);
        else
            ++it;
    }
    bool was_filled = old_count != 0;
    bool filled = self->count != 0;
    if (was_filled != filled)
        fn_71000303c0(&self->on_change, &filled);
}
