// CWaterPlatformUsableComponent unit (tools/tu_map.py): sets the delay before the platform moves (+0x5b8, a
// countdown) from the water level of the owner's bone-control entry (as fn_7100aa6898 reads it), eased ("qq") and
// scaled by +0x560, sends the owner's +0x220 sub-object a fixed hash with mode 0 and runs fn_7100aa5980.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CWaterPlatformUsableComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU399.h"
#include "game/UnkTU53.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterLevel_b57.h"
#include "game/UnkWaterOwner_b57.h"
#include "game/UnkWaterSub_b57.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

struct UnkEntry;

struct UnkWaterPlatformLevel_laa63b0 {
    u8 pad_0x0[0x30];
    UnkWaterOwner_b57* owner;
    u8 pad_0x38[0x54c - 0x38];
    f32 full_level;  // 0x54c
    u8 pad_0x550[0x10];
    f32 fPlatformMovementDelaySinceUseStart;  // 0x560
    u8 pad_0x564[0x54];
    f32 countdown;                            // 0x5b8
};
static_assert(__builtin_offsetof(UnkWaterPlatformLevel_laa63b0, countdown) == 0x5b8, "layout");

struct UnkWaterPlatform_A5_b73;

static inline UnkWaterEntry_b57* FindEntry_laa63b0(UnkWaterPlatformLevel_laa63b0* self) {
    UnkWaterEntry_b57* e =
        reinterpret_cast<UnkWaterEntry_b57*>(fn_71002d57ac(self->owner->field_0x220->field_0x40, g_unk_71727537e0));
    return e && fn_710009d50c(e->vf_0x0(), fn_71002e2544()) ? e : nullptr;
}

void fn_7100aa63b0(UnkWaterPlatformLevel_laa63b0* self) {
    base::reflection::UnkReflTypeIdArg mode;
    UnkWaterLevel_b57 level = fn_71002e2958(FindEntry_laa63b0(self));
    f32 water = level.field_0x1c;
    f32 full = self->full_level;
    self->countdown = self->fPlatformMovementDelaySinceUseStart * fn_7100076020((full + water * -0.01f) / full, "qq");
    void* target = self->owner->field_0x220;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, 0xa0e33be014f44bd7, 0x94b6e812cbf3fb75, &mode, &g_action_blend_time_default, &g_anim_time_ref_start,
                  &mask);
    fn_7100aa5980(reinterpret_cast<UnkWaterPlatform_A5_b73*>(self));
}
