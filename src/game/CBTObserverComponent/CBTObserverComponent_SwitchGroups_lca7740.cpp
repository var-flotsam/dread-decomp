// CBTObserverComponent's unit: hands the tile groups over from one setup's id to another's, switching on or
// off each group of the new setup that the old one does not also hold (all of them, last first, when the old
// one is not known).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkGameManagerSub_0x1af8;
struct UnkTileGroup;
void fn_7100ca0b44(UnkTileGroup* self, bool enable);

// A tile group as the setups' lists see it: each list keeps its groups in the order of their ids.
struct UnkListedTileGroup_lca7740 {
    u8 pad_0x0[0x10];
    u32 id;
};

using UnkTileGroupList_lca7740 = base::global::CRntVector<UnkListedTileGroup_lca7740*>;

using UnkTileGroupDictionary_lca7740 = base::global::CRntDictionary<CStrId, UnkTileGroupList_lca7740>;

struct UnkTileGroupsBySetup_lca7740 {
    u8 pad_0x0[0x8];
    UnkTileGroupDictionary_lca7740 groups;
};

// The same manager, as the switch of a single setup sees it.
struct UnkTileGroupSwitcher_lca7740 {
    void* field_0x0;
    UnkTileGroupDictionary_lca7740 groups;
};

using UnkTileGroupNode_lca7740 = UnkTileGroupDictionary_lca7740::TNode;

static inline void SetEnabled(UnkListedTileGroup_lca7740* group, bool enable) {
    fn_7100ca0b44(reinterpret_cast<UnkTileGroup*>(group), enable);
}

// Switches every group of a setup, last first.
static inline void SetAllEnabled(const UnkTileGroupSwitcher_lca7740* self, const CStrId& id, bool enable) {
    if (const UnkTileGroupNode_lca7740* node = self->groups.FindNode(id)) {
        for (u32 i = node->value.count; i != 0; --i)
            SetEnabled(node->value.data[i - 1], enable);
    }
}

bool fn_7100ca7740(UnkGameManagerSub_0x1af8* manager, const CStrId& from, const CStrId& to, bool enable) {
    UnkTileGroupsBySetup_lca7740* self = reinterpret_cast<UnkTileGroupsBySetup_lca7740*>(manager);
    if (const UnkTileGroupNode_lca7740* previous = self->groups.FindNode(from)) {
        if (const UnkTileGroupNode_lca7740* next = self->groups.FindNode(to)) {
            // Both lists are in id order, so one walk of the old list serves every group of the new one.
            UnkListedTileGroup_lca7740** old = previous->value.data;
            for (UnkListedTileGroup_lca7740** it = next->value.data; it != next->value.data + next->value.count; ++it) {
                UnkListedTileGroup_lca7740* group = *it;
                UnkListedTileGroup_lca7740** old_end = previous->value.data + previous->value.count;
                while (old != old_end && (*old)->id < group->id)
                    ++old;
                UnkListedTileGroup_lca7740* held = old != old_end ? *old : nullptr;
                if (held != group)
                    SetEnabled(group, enable);
            }
        }
    } else {
        SetAllEnabled(reinterpret_cast<const UnkTileGroupSwitcher_lca7740*>(manager), to, enable);
    }
    return true;
}
