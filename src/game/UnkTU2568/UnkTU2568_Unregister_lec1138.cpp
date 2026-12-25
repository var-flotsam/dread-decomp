// Unit 2568: drops one use of the smart-link group registered under a key and, when that was the last
// one, removes the matching entry from the manager's list of counted resources.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/UnkDestructors.h"
#include "base/UnkLinkedList.h"
#include "game/UnkNavMeshManager.h"
#include "types.h"

void* fn_7100ec0dc4(UnkNavMeshManager* self, const base::global::CStrId* key);

struct UnkResId_ec1138 {
    u8 pad_0x0[0x8];
    void* first;   // 0x8
    void* second;  // 0x10
};

struct UnkRes_ec1138 {
    u8 pad_0x0[0x8];
    void* first;   // 0x8
    void* second;  // 0x10
    u8 pad_0x18[0x3c];
    s32 ref_count;  // 0x54
};

struct UnkResNode_ec1138 {
    u8 pad_0x0[0x8];
    UnkRes_ec1138* res;  // 0x8
    UnkResNode_ec1138* next;  // 0x10
};

struct UnkGroupUse_ec1138 {
    s32 uses;  // 0x0
    u32 pad_0x4;
    UnkResId_ec1138* id;  // 0x8
};

struct UnkResList_ec1138 : base::UnkLinkedList<UnkResNode_ec1138> {
    UnkResNode_ec1138* Find(const UnkGroupUse_ec1138* use) {
        for (UnkResNode_ec1138* n = head; n; n = n->next) {
            if (n->res->first == use->id->first && n->res->second == use->id->second)
                return n;
        }
        return nullptr;
    }

    void Erase(UnkResNode_ec1138* node) {
        UnkResNode_ec1138* prev = nullptr;
        UnkResNode_ec1138* cur = head;
        UnkResNode_ec1138* next;
        UnkResNode_ec1138* last = nullptr;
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
        if (UnkRes_ec1138* res = node->res) {
            if (--res->ref_count == 0)
                fn_710001737c(reinterpret_cast<base::core::CAsset*>(res));
        }
        allocator->Free(node);
    }
};

struct UnkOwner_ec1138 {
    u8 pad_0x0[0x62e60];
    UnkResList_ec1138 list;  // 0x62e60
};

void fn_7100ec1138(UnkNavMeshManager* self, const base::UnkStrIdMember* key) {
    UnkGroupUse_ec1138* use = static_cast<UnkGroupUse_ec1138*>(fn_7100ec0dc4(self, reinterpret_cast<const base::global::CStrId*>(key)));
    if (--use->uses == 0) {
        UnkResList_ec1138* list = &reinterpret_cast<UnkOwner_ec1138*>(self)->list;
        if (UnkResNode_ec1138* node = list->Find(use))
            list->Erase(node);
    }
}
