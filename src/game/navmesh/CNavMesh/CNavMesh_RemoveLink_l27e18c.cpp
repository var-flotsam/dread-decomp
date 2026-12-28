// navmesh::CNavMesh: removes a link from the link list of its cell (+0x3b0); the last entry takes
// its place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

struct UnkClone_fn_71002797bc;
using UnkNavLinkSlotE18c = UnkCloneElem<UnkClone_fn_71002797bc, 8>;
extern template UnkNavLinkSlotE18c& base::global::CRntVector<UnkNavLinkSlotE18c>::GrowAt(u32);

using UnkNavLinkListE18c = base::global::CRntVector<UnkNode_71002b5698*>;

struct UnkNavLinkE18c {
    u8 pad_0x0[0xa];
    u16 cell;
};

struct UnkNavMeshLinksE18c {
    u8 pad_0x0[0x3b0];
    base::global::CRntVector<UnkNavLinkSlotE18c> links;  // +0x3b0, per cell
};


static inline UnkNode_71002b5698** FindLink(UnkNavLinkListE18c* list, UnkNode_71002b5698* link) {
    for (u32 i = 0; i < list->count; ++i)
        if (list->data[i] == link)
            return &list->data[i];
    return list->data + list->count;
}

static inline void SwapRemoveAt(UnkNavLinkListE18c* list, u32 index) {
    if (index < list->count) {
        u32 last = list->count - 1;
        if (index < last)
            list->data[index] = list->data[last];
        list->count = last;
    }
}

void fn_710027e18c(UnkNavMesh* navmesh, UnkNode_71002b5698* link) {
    u16 cell = reinterpret_cast<UnkNavLinkE18c*>(link)->cell;
    if (cell == 0xffff)
        return;
    auto* mesh = reinterpret_cast<UnkNavMeshLinksE18c*>(navmesh);
    UnkNavLinkListE18c* list = *reinterpret_cast<UnkNavLinkListE18c**>(mesh->links.GrowAt(cell).data);
    if (!list)
        return;
    UnkNode_71002b5698** pos = FindLink(list, link);
    if (pos != list->data + list->count)
        SwapRemoveAt(list, static_cast<u32>(pos - list->data));
}
