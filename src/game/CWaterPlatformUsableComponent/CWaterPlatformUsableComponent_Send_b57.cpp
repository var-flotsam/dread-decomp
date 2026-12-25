// CWaterPlatformUsableComponent unit (tools/tu_map.py): with the flag at +0x5c6 set, reads the level of
// the owner's (+0x30, its +0x220) entry registered under g_unk_71727537e0 (fn_71002d57ac; null unless it
// is of the class fn_71002e2544 describes) through fn_71002e2958, and when the level at +0x54c minus a
// hundredth of the result's +0x1c reaches the one at +0x554, sends the sub-object a fixed hash with mode
// 0 (UnkSpitSend, src/game_s2/UnkSpitSend.h, written out so the result keeps the top stack slot); then
// clears the flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CWaterPlatformUsableComponent.h"
#include "game/UnkTU399.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterLevel_b57.h"
#include "game/UnkWaterOwner_b57.h"
#include "game/UnkWaterSub_b57.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

struct UnkEntry;

struct UnkWaterPlatformSend_b57 {
    u8 pad_0x0[0x30];
    UnkWaterOwner_b57* owner;
    u8 pad_0x38[0x54c - 0x38];
    f32 fTotalMetersToFill;
    u8 pad_0x550[4];
    f32 fSnapToMeters;
    u8 pad_0x558[0x5c6 - 0x558];
    bool field_0x5c6;
};

static inline UnkWaterEntry_b57* FindEntry_b57(UnkWaterPlatformSend_b57* self) {
    UnkWaterEntry_b57* e =
        reinterpret_cast<UnkWaterEntry_b57*>(fn_71002d57ac(self->owner->field_0x220->field_0x40, g_unk_71727537e0));
    return e && fn_710009d50c(e->vf_0x0(), fn_71002e2544()) ? e : nullptr;
}

void fn_7100aa6898(UnkWaterPlatformSend_b57* self) {
    if (!self->field_0x5c6)
        return;
    UnkWaterLevel_b57 level = fn_71002e2958(FindEntry_b57(self));
    f32 drop = level.field_0x1c * -0.01f;
    if (self->fTotalMetersToFill + drop >= self->fSnapToMeters) {
        void* target = self->owner->field_0x220;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(target, 0x6a17390fc912b900, 0x94b6e812cbf3fb75, &mode, &g_action_blend_time_default, &g_anim_time_ref_start,
                      &mask);
    }
    self->field_0x5c6 = false;
}
