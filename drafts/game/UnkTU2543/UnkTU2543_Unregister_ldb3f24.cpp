// Unit 2543 (tools/tu_map.py): drops one reference to a path registered with the registry, and when it
// was the last, unlinks its node, destroys it and frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "game/CBlackboard.h"
#include "game/UnkPathRegistry.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPool;

struct UnkTree_b0238;
void fn_71003aa538(UnkTree_b0238* self);
void fn_7101046ac0(CBlackboard* self);

// A registered path with the blackboard and the behavior tree made for it.
struct UnkPathNode_ldb3f24 {
    CFilePathStrId key;         // 0x0
    s32 refs;                   // 0x8
    u8 pad_0xc[4];
    u8 board[0xf0];             // 0x10
    u8 tree[0xa0];              // 0x100
    UnkPathNode_ldb3f24* next;  // 0x1a0

    // Destroys the tree and the blackboard, then releases the path (CStrId::Reset on the file-path pool).
    void Destroy() {
        fn_71003aa538(reinterpret_cast<UnkTree_b0238*>(tree));
        fn_7101046ac0(reinterpret_cast<CBlackboard*>(board));
        if (StringPool* pool = g_file_path_pool) {
            if (key.data && key.data != &pool->empty) {
                --key.data->ref_count;
                if (key.data->ref_count == 0) {
                    StringPool_Release(pool, key.data);
                    pool = g_file_path_pool;
                }
            }
            key.data = &pool->empty;
        }
    }
};
static_assert(__builtin_offsetof(UnkPathNode_ldb3f24, next) == 0x1a0, "layout");

typedef base::UnkVtableList<UnkPathNode_ldb3f24> UnkPathList_ldb3f24;

// The list's node for `key`, or null.
static inline UnkPathNode_ldb3f24* Find(UnkPathList_ldb3f24* list, const CFilePathStrId& key) {
    UnkPathNode_ldb3f24* node = list->head;
    while (node && node->key.data != key.data)
        node = node->next;
    return node;
}

// Whether the list holds a node for `key`; `found` is that node.
static inline bool FindNode(UnkPathList_ldb3f24* list, const CFilePathStrId& key, UnkPathNode_ldb3f24*& found) {
    for (UnkPathNode_ldb3f24* node = list->head; node; node = node->next) {
        if (node->key.data == key.data) {
            found = node;
            return true;
        }
    }
    return false;
}

// Destroys a node and gives its memory back to the list's allocator.
static inline void DestroyNode(UnkPathList_ldb3f24* list, UnkPathNode_ldb3f24* node) {
    if (node) {
        node->Destroy();
        list->allocator->Free(node);
    }
}

// Unlinks `node` from the list and destroys it.
static inline void Remove(UnkPathList_ldb3f24* list, UnkPathNode_ldb3f24* node) {
    UnkPathNode_ldb3f24* prev = nullptr;
    UnkPathNode_ldb3f24* it = list->head;
    UnkPathNode_ldb3f24* next;
    UnkPathNode_ldb3f24* last = nullptr;
    for (;;) {
        if (!it)
            return;
        prev = last;
        next = it->next;
        if (it == node)
            break;
        last = it;
        it = next;
    }
    if (prev) {
        prev->next = next;
        if (list->tail == node)
            list->tail = prev;
    } else {
        list->head = next;
    }
    if (--list->count == 0) {
        list->head = nullptr;
        list->tail = nullptr;
    }
    DestroyNode(list, node);
}

void fn_7100db3f24(UnkPathRegistry* self, CFilePathStrId* id) {
    auto* list = reinterpret_cast<UnkPathList_ldb3f24*>(self);
    UnkPathNode_ldb3f24* found = Find(list, *id);
    if (--found->refs != 0)
        return;
    UnkPathNode_ldb3f24* node;
    if (FindNode(list, found->key, node))
        Remove(list, node);
}
