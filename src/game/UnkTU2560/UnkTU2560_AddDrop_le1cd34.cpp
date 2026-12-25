// Unit 2560 (the billboard manager): appends a drop request to the list a string id names in the hashed map of
// drop-request lists, creating an empty list for the id first when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkDropList_le1d620.h"
#include "game/UnkTU2560.h"
#include "types.h"

using base::global::CStrId;

struct UnkBillboardMgr_le1cd34 {
    u8 pad_0x0[0x50];
    UnkDropMap_le1d620 drops;  // 0x50
};

void fn_7100e1cd34(void* manager, UnkDropTarget_ovb0208* target, UnkDropRequest_ovb0208* request) {
    auto* self = static_cast<UnkBillboardMgr_le1cd34*>(manager);
    auto* key = reinterpret_cast<const CStrId*>(target);
    auto* drop = reinterpret_cast<const UnkDrop_le1d620*>(request);
    UnkDropMap_le1d620::TNode* node = self->drops.FindNode(*key);
    if (!node) {
        UnkDropList_le1d620 empty;
        node = fn_7100e1d620(&self->drops, key, &empty);
    }
    if (node) {
        UnkDropList_le1d620& list = node->value;
        new (&list.items()[list.count]) UnkDrop_le1d620(*drop);
        list.count++;
    }
}
