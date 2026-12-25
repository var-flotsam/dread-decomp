// A CTakumakuDashAttack begin, run once (flag +0x75): sends the owner's animation component the hash of
// the sub-object's entry with mode 2, then hands the owner's +0x298 a query facing one of two constant
// directions by the sign of the owner's facing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTakumakuDir_b58.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassAllowEndTurnTrack.h"
#include "types.h"

struct UnkTakumakuQuery_b58 {
    void** vtable;
    UnkTakumakuDir_b58 field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    // CLEANUP(steering): fixed-store: the direction and its flag are zeroed in one run
    UnkTakumakuQuery_b58() {
        vtable = g_unk_7101a24b58 + 2;
        __builtin_memset(&field_0x8, 0, 13);
        field_0x1c = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};

struct UnkTakumakuEntry_b58 {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkTakumakuBeginAttack_l6cfab0 {
    void** vtable;
    UnkActor* actor;
    u8 pad_0x10[0x20];
    void* field_0x30;
    u8 pad_0x38[0x2c];
    bool field_0x64;
    u8 pad_0x65[0x10];
    bool started;  // 0x75
};

UnkTakumakuEntry_b58** fn_71006d3fb4(void*);

struct UnkTakumakuDash_ovb0135;

// CLEANUP(steering): fixed-store: the query's constructor zeroes the direction and its flag in one run
bool fn_71006cfab0(UnkTakumakuDash_ovb0135* attack) {
    auto* self = reinterpret_cast<UnkTakumakuBeginAttack_l6cfab0*>(attack);
    bool began = false;
    if (self->started)
        return began;
    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(self->actor->field_0x220);
    void* target = self->actor->field_0x298;
    if (fn_71006d44a0(self->field_0x30) && self->field_0x64 && anim && self->field_0x30 &&
        fn_710117b348(anim, CCharClassAllowEndTurnTrack::refl_GetClass())) {
        u64 hash = (*fn_71006d3fb4(self->field_0x30))->field_0x30;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 2;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        if (CAnimationComponent_SendActionToTrack(anim, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                                  &g_anim_time_ref_from_playing_frames, &mask)) {
            self->started = true;
            if (target) {
                UnkTakumakuQuery_b58 query;
                const base::math::Matrix44& m =
                    fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
                query.field_0x8 = m.m[2] >= 0.0f ? g_unk_710164a7ac : g_unk_710164a7a0;
                query.field_0x14 = 1;
                fn_71006f4b0c(target, &query, 0);
                self->started = true;
                began = true;
            }
        }
    }
    return began;
}
