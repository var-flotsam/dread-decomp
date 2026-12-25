// CAIManager::CTunableAIManager: removes the entries of the list at +0x2528 whose reference has no
// target or targets the object given.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/UnkRenderManager.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

struct UnkTarget_ldab4cc;

struct UnkTargetRef_ldab4cc : UnkRefObject {
    UnkTarget_ldab4cc* target;  // 0x10
};

struct UnkNode_ldab4cc {
    UnkItemBase_71011a91c4* item;  // 0x0
    UnkRefPtr holder;              // 0x8
    UnkNode_ldab4cc* next;         // 0x10

    ~UnkNode_ldab4cc() {
        if (item) {
            fn_71002199d8(g_unk_7101d47300, item, 0);
            item = nullptr;
        }
    }
};

struct UnkIterator_ldab4cc {
    UnkNode_ldab4cc* node;

    UnkIterator_ldab4cc& operator++() {
        node = node->next;
        return *this;
    }
};

struct UnkList_ldab4cc : base::UnkVtableList<UnkNode_ldab4cc> {
    // Unlinks, destroys and frees `node`; returns the place after it, or the end if it is not
    // listed.
    UnkIterator_ldab4cc Erase(UnkNode_ldab4cc* node) {
        UnkNode_ldab4cc* prev = nullptr;
        UnkNode_ldab4cc* it = head;
        while (it) {
            UnkNode_ldab4cc* cur = it;
            UnkNode_ldab4cc* next = it->next;
            it = next;
            if (cur != node) {
                prev = cur;
                continue;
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
            node->~UnkNode_ldab4cc();
            allocator->Free(node);
            return {next};
        }
        return {nullptr};
    }
};

struct UnkMgr_ldab4cc {
    u8 pad_0x0[0x2528];
    UnkList_ldab4cc list;  // 0x2528
};

void fn_7100dab4cc(UnkMgr_ldab4cc* self, UnkTarget_ldab4cc* target) {
    if (!target)
        return;
    for (UnkIterator_ldab4cc it{self->list.head}; it.node;) {
        UnkTargetRef_ldab4cc* ref = static_cast<UnkTargetRef_ldab4cc*>(it.node->holder.ptr);
        if (!ref || !ref->target)
            it = self->list.Erase(it.node);
        else if (ref->target == target)
            it = self->list.Erase(it.node);
        else
            ++it;
    }
}
