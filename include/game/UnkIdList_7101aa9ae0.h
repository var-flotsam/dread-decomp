#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdNode.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "types.h"

// A list of string ids (vtable g_unk_7101aa9ae0); destroying it releases the ids and frees the nodes.
struct UnkIdList_7101aa9ae0 : base::UnkVtableList<UnkStrIdNode> {
    UnkIdList_7101aa9ae0() {
        vtable = g_unk_7101aa9ae0 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkIdList_7101aa9ae0() {
        vtable = g_unk_7101aa9ae0 + 2;
        for (UnkStrIdNode* node = head; node;) {
            UnkStrIdNode* next = node->next;
            node->id.Reset();
            allocator->Free(node);
            node = next;
        }
    }

    // Appends a node taking the id.
    void PushBack(base::global::CStrId&& id) {
        UnkStrIdNode* node =
            static_cast<UnkStrIdNode*>(allocator->Allocate(sizeof(UnkStrIdNode), 8, flags));
        if (!node)
            return;
        node->id.data = id.data;
        id.data = &g_string_pool->empty;
        node->next = nullptr;
        UnkLinkedList::PushBack(node);
    }
};
