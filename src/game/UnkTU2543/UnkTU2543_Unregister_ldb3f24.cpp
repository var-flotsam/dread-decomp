// Unit 2543 (tools/tu_map.py): drops one reference to a path registered with the registry, and when it
// was the last, unlinks its node, destroys it and frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <utility>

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

struct UnkPathList_ldb3f24 : base::UnkVtableList<UnkPathNode_ldb3f24> {
    // The node for `key`, and whether there is one.
    std::pair<UnkPathNode_ldb3f24*, bool> Find(const CFilePathStrId& key) const {
        for (UnkPathNode_ldb3f24* node = head; node; node = node->next) {
            if (node->key.data == key.data)
                return {node, true};
        }
        return {nullptr, false};
    }

    // The node for `key`, or null.
    UnkPathNode_ldb3f24* NodeFor(const CFilePathStrId& key) const {
        const std::pair<UnkPathNode_ldb3f24*, bool> result = Find(key);
        return result.second ? result.first : nullptr;
    }

    // Destroys a node and gives its memory back to the allocator.
    void DestroyNode(UnkPathNode_ldb3f24* node) {
        if (node) {
            node->Destroy();
            allocator->Free(node);
        }
    }

    // Unlinks `node` from the list and destroys it.
    void Erase(UnkPathNode_ldb3f24* node) {
        UnkPathNode_ldb3f24* prev = nullptr;
        for (UnkPathNode_ldb3f24* cur = head; cur;) {
            UnkPathNode_ldb3f24* next = cur->next;
            if (cur == node) {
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
                DestroyNode(node);
                return;
            }
            prev = cur;
            cur = next;
        }
    }

    // Erases the node for `key`, if there is one.
    void Remove(const CFilePathStrId& key) {
        for (UnkPathNode_ldb3f24* node = head; node; node = node->next) {
            if (node->key.data == key.data) {
                Erase(node);
                return;
            }
        }
    }
};

void fn_7100db3f24(UnkPathRegistry* self, CFilePathStrId* id) {
    auto* list = reinterpret_cast<UnkPathList_ldb3f24*>(self);
    UnkPathNode_ldb3f24* node = list->NodeFor(*id);
    if (--node->refs == 0)
        list->Remove(node->key);
}
