// Unit 2560 (the billboard manager): inserts a node into the chained, linked hash map of drop-request lists
// keyed by string id: the key id is copied (its count raised) and the list of up to 16 requests copied with
// it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkDropList_le1d620.h"
#include "types.h"

using base::global::CStrId;

static_assert(sizeof(UnkDropMap_le1d620::TNode) == 0x2a8, "node layout");

UnkDropMap_le1d620::TNode* fn_7100e1d620(UnkDropMap_le1d620* map, const CStrId* key,
                                         const UnkDropList_le1d620* list) {
    return map->Insert(*key, *list);
}
