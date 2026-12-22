// CChangeStateDoorsLogicAction's unit: applies each listed entry's state to the door its link
// resolves to (life reset, open, lock or unlock). Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkChangeStateDoors_la39310 {
    u8 pad_0x0[0x10];
    base::global::CRntVector<UnkCallbackSetElem_7101a33fa0> entries;  // 0x10
};

// Resolves the link once (while its state is 1) and returns its handle.
static inline WeakHandle* DoorLinkHandle_la39310(UnkCallbackSet_7101a33fa0& link) {
    if (link.field_0x30 == 1) {
        {
            base::UnkRefPtrMember ref = fn_7100353be8(&link.callbacks);
            fn_710031d208(&link.owner, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.field_0x30 = 2;
    }
    return reinterpret_cast<WeakHandle*>(link.owner.ptr);
}

// The door calls in an owner's name, which each takes as its own copy of the id.
static inline void LockDoor_la39310(UnkDoorLock* door, CStrId owner) {
    fn_71008d586c(door, true, true, &owner);
}

static inline void UnlockDoor_la39310(UnkDoorLock* door, CStrId owner) {
    fn_71008d564c(door, true, &owner);
}

// CLEANUP(steering): barrier: keeps the second load of the handle's target before the door lookup
void fn_7100a39310(UnkTutoExitAction_b47* action) {
    fn_7100a55ac8(action);
    UnkChangeStateDoors_la39310* self = reinterpret_cast<UnkChangeStateDoors_la39310*>(action);
    for (UnkCallbackSetElem_7101a33fa0 *it = self->entries.data, *end = it + self->entries.count; it != end; ++it) {
        UnkCallbackSetElem_7101a33fa0 entry(*it);
        WeakHandle* handle = DoorLinkHandle_la39310(entry.set);
        if (handle && handle->target) {
            // Hides that the target was just read, so the lookup reads it again.
            asm("" : "+r"(handle));
            if (UnkDoorLock* door = fn_71002af860(handle->target)) {
                switch (entry.field_0x40) {
                case 0:
                    fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(door), 0, 0, 0);
                    break;
                case 1:
                    OpenDoorUnlessOpen(door);
                    break;
                case 2:
                    LockDoor_la39310(door, CStrId::Empty());
                    break;
                case 3:
                    UnlockDoor_la39310(door, CStrId::Empty());
                    break;
                }
            }
        }
    }
}
