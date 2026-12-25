// Unit 852: removes the node whose counted weak reference points at the same object as `ref` from
// a singly linked list, dropping the node's reference and freeing it (game/UnkRefList_l59cecc.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkRefList_l59cecc.h"
#include "game/UnkTU852.h"
#include "types.h"

void fn_710059cecc(UnkHandleList* list, const UnkRefPtr& ref) {
    reinterpret_cast<UnkRefList_l59cecc*>(list)->Remove(ref);
}
