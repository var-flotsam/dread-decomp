#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNodeOwner.h"
#include "base/UnkSList.h"
#include "game/UnkTU604.h"
#include "types.h"

template <u32 Next>
inline void UnkKeepNode_b43a1(UnkListNode<Next>*) {}

struct UnkNodeSetTag_b43a1;
using UnkNodeSetList_b43a1 = UnkNodeOwner<UnkListNode<8>, UnkKeepNode_b43a1<8>>;

struct UnkNodeSet_b43a1 {
    void** vtable;
    UnkNodeSetList_b43a1 list;

    // The list's count, head and tail as base/UnkSList.h has them (the count reloaded after links
    // are stored).
    base::UnkSList<UnkNodeSetTag_b43a1>* Values() {
        return reinterpret_cast<base::UnkSList<UnkNodeSetTag_b43a1>*>(&list);
    }

    void Destroy(void** set_vtable) {
        vtable = set_vtable + 2;
        list.Destroy(g_unk_7101a32660, g_unk_7101a32680);
    }

    // The value's position, or -1.
    s32 IndexOf(u64 v) {
        u32 i = 0;
        for (auto* n = Values()->head; n; n = n->next, ++i) {
            if (n->value == v)
                return (s32)i;
        }
        return -1;
    }

    void Add(u64 v) {
        if (IndexOf(v) < 0)
            Values()->PushBack(v);
    }
};
