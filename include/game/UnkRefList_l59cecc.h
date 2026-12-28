#pragma once

// A singly linked list of counted weak-handle references, and the removal of the node whose reference
// points at the same object as a given one (dropping the node's reference and freeing it). Compiled into
// unit 852 (fn_710059cecc) and CRodotukSuckAttack's unit (fn_710066c638).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The object a counted weak-handle reference points at, or null.
static inline UnkWeakTarget* RefTarget(const UnkRefPtr& ref) {
    auto* handle = static_cast<WeakHandle*>(ref.ptr);
    return handle ? handle->target : nullptr;
}

struct UnkRefNode_l59cecc {
    UnkRefPtr ref;
    UnkRefNode_l59cecc* next;
};

struct UnkRefList_l59cecc : base::UnkVtableList<UnkRefNode_l59cecc> {
    UnkRefNode_l59cecc* Find(const UnkRefPtr& key) {
        for (UnkRefNode_l59cecc* n = head; n; n = n->next) {
            if (RefTarget(n->ref) == RefTarget(key))
                return n;
        }
        return nullptr;
    }

    void Erase(UnkRefNode_l59cecc* node) {
        UnkRefNode_l59cecc* prev = nullptr;
        UnkRefNode_l59cecc* cur = head;
        UnkRefNode_l59cecc* next;
        UnkRefNode_l59cecc* last = nullptr;
        for (;;) {
            if (!cur)
                return;
            prev = last;
            next = cur->next;
            if (cur == node)
                break;
            last = cur;
            cur = next;
        }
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
        // Drop the node's reference.
        if (UnkRefObject* obj = node->ref.ptr) {
            if (--obj->ref_count == 0)
                obj->vf_0x10();
        }
        allocator->Free(node);
    }

    // Removes the node whose reference points at `ref`'s object, if there is one.
    void Remove(const UnkRefPtr& ref) {
        if (UnkRefNode_l59cecc* node = Find(ref))
            Erase(node);
    }
};
