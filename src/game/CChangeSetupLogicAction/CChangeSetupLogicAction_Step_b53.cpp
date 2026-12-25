// CChangeSetupLogicAction unit (tools/tu_map.py, the name from reflection): the action's step. After the
// base step (fn_7100a55ac8), unless its setup id (+0x10) is empty, hands the id and the flags at +0x18 and
// +0x19 to the manager g_unk_7101d47360 (created on first use, as in
// src/game/CBreakableVignetteComponent/CBreakableVignetteComponent_b40.cpp): through fn_7100eea3fc when
// the flag at +0x1a is set, else fn_7100eea334.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkTutoExitAction_b47;

struct UnkManager;

struct UnkChangeSetupAction_b53 {
    void** vtable;
    u8 pad_0x8[0x8];
    base::global::CStrId id;  // 0x10
    bool bPersistent;
    bool bForceChange;
    bool bPush;
};

void CChangeSetupLogicAction_SubmitSetupChange(UnkChangeSetupAction_b53* self) {
    fn_7100a55ac8(reinterpret_cast<UnkTutoExitAction_b47*>(self));
    if (self->id.data == &g_string_pool->empty)
        return;
    bool mode = self->bPush;
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    if (mode)
        fn_7100eea3fc(manager, &self->id, self->bPersistent, self->bForceChange);
    else
        fn_7100eea334(manager, &self->id, self->bPersistent, self->bForceChange);
}
