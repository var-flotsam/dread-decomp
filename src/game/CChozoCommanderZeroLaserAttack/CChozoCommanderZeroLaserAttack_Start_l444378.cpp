// CChozoCommanderZeroLaserAttack unit (tools/tu_map.py): when the owner (+0x8) has both its character class
// (+0x220) and its animation (+0x298), sets the state, sends the class a fixed action with mode 1 and hands
// the animation a kind-5 parameter block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/CChozoCommanderZeroLaserAttack.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkZeroLaserTunable_b47 {
    u8 pad_0x0[0xf8];
    f32 field_0xf8;
};

struct UnkZeroLaserAttack_b47 {
    u8 pad_0x0[0x8];
    UnkActor* owner;                    // 0x8
    u8 pad_0x10[0x40];
    UnkZeroLaserTunable_b47* tunable;   // 0x50
    f32 field_0x58;                     // 0x58
    u8 pad_0x5c[0x34];
    u32 field_0x90;                     // 0x90
};

void fn_7100444378(UnkZeroLaserAttack_b47* self) {
    void* cls = self->owner->field_0x220;
    void* animation = self->owner->field_0x298;
    if (cls && animation) {
        self->field_0x90 = 1;
        self->field_0x58 = 0.0f;

        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 1;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(cls, 0xbf4c2394388504d2, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask);

        UnkParams params;
        __builtin_memset(params.field_0x8, 0, 13);
        __builtin_memset(params.field_0x20, 0, 16);
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        params.pad_0x38 = 1;
        params.field_0x39 = 1;
        fn_71006f4b0c(animation, &params, 1);
    }
}
