// CChangeStateDoorsLogicAction's unit (tools/tu_map.py unit 1547): applies each listed entry's state to the door
// of the actor its link names (closed, opened, locked or unlocked).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::global::CStrId;

struct UnkWeakTarget;

struct UnkChangeStateDoors_la39310 {
    u8 pad_0x0[0x10];
    base::global::CRntVector<UnkCallbackSetElem_7101a33fa0> entries;  // 0x10
};

struct UnkDoorLinkHandle_la39310 : base::RefCounted {
    UnkWeakTarget* actor;  // 0x10
};

// Resolves the link once (while its state is 1).
static inline void ResolveLink_la39310(UnkCallbackSet_7101a33fa0& link) {
    if (link.field_0x30 == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(&link.callbacks);
            fn_710031d208(&link.owner, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        link.field_0x30 = 2;
    }
}

static inline bool HasActor_la39310(UnkCallbackSet_7101a33fa0& link) {
    ResolveLink_la39310(link);
    if (!link.owner.ptr)
        return false;
    return static_cast<UnkDoorLinkHandle_la39310*>(link.owner.ptr)->actor != nullptr;
}

static inline UnkWeakTarget* LinkedActor_la39310(UnkCallbackSet_7101a33fa0& link) {
    ResolveLink_la39310(link);
    auto* handle = static_cast<UnkDoorLinkHandle_la39310*>(link.owner.ptr);
    return handle ? handle->actor : nullptr;
}

// The door calls in an owner's name, which each takes as its own copy of the id.
static inline void LockDoor_la39310(UnkDoorLock* door, CStrId owner) {
    fn_71008d586c(door, true, true, &owner);
}

static inline void UnlockDoor_la39310(UnkDoorLock* door, CStrId owner) {
    fn_71008d564c(door, true, &owner);
}

void fn_7100a39310(UnkTutoExitAction_b47* action) {
    fn_7100a55ac8(action);
    UnkChangeStateDoors_la39310* self = reinterpret_cast<UnkChangeStateDoors_la39310*>(action);
    for (UnkCallbackSetElem_7101a33fa0 *it = self->entries.data, *end = it + self->entries.count; it != end; ++it) {
        UnkCallbackSetElem_7101a33fa0 entry(*it);
        if (HasActor_la39310(entry.set)) {
            if (UnkDoorLock* door = fn_71002af860(LinkedActor_la39310(entry.set))) {
                switch (entry.field_0x40) {
                case 0:
                    fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(door), false, false, false);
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
