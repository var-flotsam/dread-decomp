// CActor's unit (tools/tu_map.py unit 341): Begin and End (slots 0x160 and 0x168) of a reflected
// array of owning pointers, as base::refl_Begin and refl_End (base/UnkCollectionIter.h). An owner
// lets go of its object, which is told first (vf_0x90) and then deleted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "game/UnkOwnedObject_l243c24.h"
#include "types.h"

struct UnkActorOwner_b49a1 {
    UnkOwnedObject_l243c24* ptr;

    ~UnkActorOwner_b49a1() {
        UnkOwnedObject_l243c24* p = ptr;
        ptr = nullptr;
        if (p) {
            p->vf_0x90();
            p->vf_0x10();
        }
    }
};

void fn_7100244148(const base::global::CRntVector<UnkActorOwner_b49a1>* v, base::UnkCollectionIter<UnkActorOwner_b49a1>* out) {
    base::refl_Begin(v, out);
}

void fn_7100244290(const base::global::CRntVector<UnkActorOwner_b49a1>* v, base::UnkCollectionIter<UnkActorOwner_b49a1>* out) {
    base::refl_End(v, out);
}
