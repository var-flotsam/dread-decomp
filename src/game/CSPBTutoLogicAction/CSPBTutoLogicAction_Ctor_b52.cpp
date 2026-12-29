// CSPBTutoLogicAction's unit (tools/tu_map.py): its constructor, on the logic-action base
// (fn_7100a55aa4): the vtable, a block of flags and values at +0x10, two links at +0x20 and
// +0x60 (each built through its base: a vtable, an empty array with allocator flags 0xf, a cleared
// word; then its own vtable and a cleared handle), an embedded CSPRTutoLogicAction-like object at +0xa0
// (fn_7100a5340c, CSPRTutoLogicAction_Ctor_b52.cpp), a cleared flag, then a delegate at +0x198 bound to
// the object and fn_7100a52ebc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CGameLink.h"
#include "game/CSPBTutoLogicAction.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkSPRTutoLogicAction.h"
#include "game/UnkTU341.h"
#include "types.h"

// The base constructor, as src/game/CChangeSetupLogicAction/CChangeSetupLogicAction_b35.cpp declares it.
struct UnkChangeSetupLogicActionDef;
void CSPRTutoLogicAction_Construct(UnkSPRTutoLogicAction_b52* self);
bool CSPBTutoLogicAction_EnableSPRTutoAndReleaseHandle(void*);

struct UnkSPBTutoLogicAction_b52 {
    void* vtable;
    u8 unk_0x8[0x8];
    bool field_0x10;
    bool field_0x11;
    bool field_0x12;
    s32 field_0x14;
    u8 field_0x18;
    u8 field_0x19;
    u8 field_0x1a;
    u8 field_0x1b;
    CGameLink<CActor> wpCentralUnitDoor;  // 0x20
    CGameLink<CActor> wpCentralUnit;      // 0x60
    UnkSPRTutoLogicAction_b52 spr;  // 0xa0
    bool field_0x190;
    void* field_0x198;
    void* target;      // 0x1a0
    void (*method)();  // 0x1a8
    u64 adjust;        // 0x1b0
};
static_assert(__builtin_offsetof(UnkSPBTutoLogicAction_b52, adjust) == 0x1b0, "layout");

static inline void InitLink(CGameLink<CActor>& link) {
    *reinterpret_cast<void**>(&link) = g_unk_7101a20998 + 2;
    new (&link.path) OwnedErasedValueVector;
    link.state = 0;
    *reinterpret_cast<void**>(&link) = g_unk_7101a20950 + 2;
    link.handle.ptr = nullptr;
}

void fn_7100a52dcc(UnkSPBTutoLogicAction_b52* self) {
    fn_7100a55aa4(reinterpret_cast<UnkChangeSetupLogicActionDef*>(self));
    self->vtable = g_unk_7101a8f418 + 0x10;
    self->field_0x10 = false;
    self->field_0x11 = true;
    self->field_0x12 = false;
    self->field_0x14 = -1;
    self->field_0x18 = 0;
    self->field_0x19 = 8;
    self->field_0x1a = 0;
    self->field_0x1b = 0;
    InitLink(self->wpCentralUnitDoor);
    InitLink(self->wpCentralUnit);
    CSPRTutoLogicAction_Construct(&self->spr);
    self->field_0x190 = false;
    self->field_0x198 = nullptr;
    self->target = self;
    self->method = reinterpret_cast<void (*)()>(&CSPBTutoLogicAction_EnableSPRTutoAndReleaseHandle);
    self->adjust = 0;
}
