// CChangeStateDoorsLogicAction's unit: for each entry of the action's list, copies the entry's
// callback set, resolves its target to a door and applies the entry's state to it (0 sets the
// door life, 1 opens it, 2 locks it, 3 unlocks it). Names and layouts are placeholders.
#include "base/ErasedValueVector.h"
#include "base/UnkRefHandle.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkCallbackBase.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU341.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::global::CStrId;

struct UnkCallbackSet_la39310 : UnkCallbackBase {
    virtual void vf8();
    base::UnkRefHandle owner;

    __attribute__((always_inline)) ~UnkCallbackSet_la39310() {
        if (base::UnkRefCounted* p = owner.ptr) {
            if (--p->ref_count == 0)
                delete p;
        }
    }

    UnkCallbackSet_la39310(const UnkCallbackSet_la39310& other) {
        owner.ptr = nullptr;
        owner.Set(other.owner.ptr);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
};

struct UnkDoorEntry_la39310 {
    UnkCallbackSet_la39310 set;
    u32 state;  // 0x40

    UnkDoorEntry_la39310(const UnkDoorEntry_la39310& other) = default;
};

// The resolved handle's weak target at +0x10.
struct UnkDoorHandle_la39310 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkChangeStateDoors_la39310 {
    u8 pad_0x0[0x10];
    base::global::CRntVector<UnkDoorEntry_la39310> entries;  // 0x10
};

void fn_7100a39310(UnkTutoExitAction_b47* action) {
    fn_7100a55ac8(action);
    UnkChangeStateDoors_la39310* self = reinterpret_cast<UnkChangeStateDoors_la39310*>(action);
    for (UnkDoorEntry_la39310 *it = self->entries.data, *end = it + self->entries.count; it != end; ++it) {
        UnkDoorEntry_la39310 entry(*it);
        if (entry.set.field_0x30 == 1) {
            {
                base::UnkRefPtrMember ref = fn_7100353be8(&entry.set.callbacks);
                fn_710031d208(&entry.set.owner, reinterpret_cast<const base::UnkRefHandle*>(&ref));
            }
            entry.set.field_0x30 = 2;
        }
        UnkDoorHandle_la39310* handle = reinterpret_cast<UnkDoorHandle_la39310*>(entry.set.owner.ptr);
        if (handle && handle->target) {
            if (UnkDoorLock* door = fn_71002af860(handle->target)) {
                switch (entry.state) {
                case 0:
                    fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(door), 0, 0, 0);
                    break;
                case 1:
                    OpenDoorUnlessOpen(door);
                    break;
                case 2: {
                    CStrId id(CStrId::Empty());
                    fn_71008d586c(door, true, true, &id);
                    id.Reset();
                    break;
                }
                case 3: {
                    CStrId id(CStrId::Empty());
                    fn_71008d564c(door, true, &id);
                    break;
                }
                }
            }
        }
    }
}
