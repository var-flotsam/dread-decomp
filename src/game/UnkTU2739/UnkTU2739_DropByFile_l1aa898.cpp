// UnkTU2739 (unit 2739): drops every item of the manager's list at +0xc8 whose resource comes from the given file,
// taking it off the list before fn_71011a91c4 gets it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkModelQueueNode.h"
#include "game/UnkTU2739.h"
#include "reflected/base/res/CRes.h"
#include "types.h"

struct UnkItem_l1aa898 {
    void* vtable;
    u8 pad_0x8[0x8];
    base::core::CAsset* asset;  // 0x10
};

// A singly linked list that counts its nodes.
struct UnkList_l1aa898 {
    u32 count;
    UnkModelQueueNode* head;
    UnkModelQueueNode* tail;
    base::IAllocator* allocator;  // 0x18

    // Takes the node off the list and frees it. Returns the node after it, or null when the list doesn't have it.
    UnkModelQueueNode* Remove(UnkModelQueueNode* node) {
        UnkModelQueueNode* prev = nullptr;
        UnkModelQueueNode* cur = head;
        UnkModelQueueNode* next;
        UnkModelQueueNode* last = nullptr;
        for (;;) {
            if (!cur)
                return nullptr;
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
        allocator->Free(node);
        return next;
    }
};

struct UnkManager_l1aa898 {
    u8 pad_0x0[0xc8];
    UnkList_l1aa898 items;  // 0xc8
};
static_assert(__builtin_offsetof(UnkManager_l1aa898, items) == 0xc8, "layout");

static inline base::res::CRes* AsRes_l1aa898(base::core::CAsset* asset) {
    return fn_710009d50c(&base::reflection::ClassOf(asset), base::res::CRes::refl_GetClass())
               ? static_cast<base::res::CRes*>(asset)
               : nullptr;
}

void fn_71011aa898(UnkModelManager* manager, const base::global::CFilePathStrId* path) {
    UnkList_l1aa898& items = reinterpret_cast<UnkManager_l1aa898*>(manager)->items;
    UnkModelQueueNode* node = items.head;
    while (node) {
        if (AsRes_l1aa898(reinterpret_cast<UnkItem_l1aa898*>(node->item)->asset)->asset_id.path == *path) {
            UnkItem_71011a91c4* item = node->item;
            node = items.Remove(node);
            fn_71011a91c4(manager, item, 0);
        } else {
            node = node->next;
        }
    }
}
