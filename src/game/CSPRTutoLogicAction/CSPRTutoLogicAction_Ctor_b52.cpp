// CSPRTutoLogicAction's unit (tools/tu_map.py): its two identical constructors, on the logic-action
// base (fn_7100a55aa4): the vtable, two links at +0x10 and +0x50 (each built through its base:
// a vtable, an empty array with allocator flags 0xf, a cleared word; then its own vtable and a cleared
// handle), an empty array at +0x90, a block of flags and values, then a delegate at +0xc8 bound to the
// object and fn_7100a54184.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CSPRTutoLogicAction.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkSPRTutoLogicAction.h"
#include "game/UnkTU341.h"
#include "types.h"

// The base constructor, as src/game/CChangeSetupLogicAction/CChangeSetupLogicAction_b35.cpp declares it.
struct UnkChangeSetupLogicActionDef;
void fn_7100a54184();

static inline void InitLink(CGameLink<CActor>& link) {
    *reinterpret_cast<void**>(&link) = g_unk_7101a20998 + 2;
    new (&link.path) OwnedErasedValueVector;
    link.state = 0;
    *reinterpret_cast<void**>(&link) = g_unk_7101a20950 + 2;
    link.handle.ptr = nullptr;
}

static inline void Construct_b52(UnkSPRTutoLogicAction_b52* self) {
    fn_7100a55aa4(reinterpret_cast<UnkChangeSetupLogicActionDef*>(self));
    self->vtable = g_unk_7101a8f458 + 0x10;
    InitLink(self->wpCentralUnitDoor);
    InitLink(self->wpCentralUnit);
    new (&self->vAfterTutoLogicActions) base::global::CRntVector<void*>(0xf);
    self->shown = false;
    self->enabled = true;
    self->closed = false;
    self->step = -1;
    self->field_0xc0 = false;
    self->field_0xc1 = true;
    self->field_0xc2 = false;
    self->field_0xc3 = false;
    self->field_0xc4 = 0x800;
    self->door_listeners = nullptr;
    self->target = self;
    self->method = &fn_7100a54184;
    self->unit = nullptr;
    self->attacks = nullptr;
}

void CSPRTutoLogicAction_Construct(UnkSPRTutoLogicAction_b52* self) {
    Construct_b52(self);
}

void fn_7100a5407c(UnkSPRTutoLogicAction_b52* self) {
    Construct_b52(self);
}
