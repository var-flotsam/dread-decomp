// Unit 852: removes the node whose counted weak reference points at the same object as `ref` from
// a singly linked list, dropping the node's reference and freeing it (game/UnkRefList_l59cecc.h).
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "game/UnkRefList_l59cecc.h"
#include "game/UnkTU852.h"
#include "types.h"

void fn_710059cecc(UnkHandleList* list, const UnkRefPtr& ref) {
    reinterpret_cast<UnkRefList_l59cecc*>(list)->Remove(ref);
}
