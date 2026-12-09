// CMeleeComponent unit (unit 1421 of tools/tu_map.py): per-frame melee step. Tracks whether the owner's
// animation is on a melee track and a dash-melee track, advances the melee timer, and when the owner turns
// against the facing at +0xa0 sends the turn request to the animation. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkXformNode.h"
#include "types.h"

const base::reflection::CClass* fn_7100cf4438();  // CCharClassDashMeleeTrack::refl_GetClass
const base::reflection::CClass* fn_7100d10658();  // CCharClassIgnorePriorityOfFallOnChangeDirTrack::refl_GetClass

char* fn_7100861048(char* p0);

struct UnkMeleeTarget_b53;
void fn_710092b548(UnkMeleeTarget_b53* self);

struct UnkMeleeUpdate_l929558;
void fn_710092b0f0(UnkMeleeUpdate_l929558* self);

struct UnkMeleeGround_l929558 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkMeleeActor_l929558 {
    u8 pad_0x0[0x38];
    Transform transform;
    u8 pad_0x94[0x1f0 - 0x94];
    UnkMeleeGround_l929558* field_0x1f0;
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;
    u8 pad_0x228[0x2a0 - 0x228];
    char* collision;
};

struct UnkMeleeUpdate_l929558 {
    u8 pad_0x0[0x30];
    UnkMeleeActor_l929558* owner;
    u8 pad_0x38[0x90 - 0x38];
    bool active;
    u8 pad_0x91[3];
    f32 time;
    bool dashing;
    u8 pad_0x99[7];
    f32 facing;
    u8 pad_0xa4[0x1f8 - 0xa4];
    u8 field_0x1f8[8];
};

struct UnkIdHolder_l929558 {
    u8 pad_0x0[0x30];
    u64 id;
};

static const u64 kTrackKey = 0xf4061ff25a2163d6;

void fn_7100929558(UnkMeleeUpdate_l929558* self, f32 dt) {
    UnkAnimationComponent* animation = self->owner->animation;
    bool melee = animation && fn_710117b348(animation, fn_7100d1ab58());
    f32 frame = fn_7101177ea0(animation, kTrackKey);
    bool dashing = animation && fn_710117aaac(animation, fn_7100cf4438(), frame);
    if (dashing && !self->dashing)
        fn_7100874460(self->field_0x1f8, reinterpret_cast<UnkWeakTarget**>(&self->owner));
    self->dashing = dashing;

    if (self->active) {
        if (!melee) {
            self->active = false;
            fn_7100861048(self->owner->collision);
            goto reset;
        }
        self->time += dt;
    } else if (!melee) {
        goto reset;
    }

    {
        UnkMeleeActor_l929558* owner = self->owner;
        if (owner->field_0x1f0 && owner->field_0x1f0->field_0xf9) {
            bool turned = (self->facing > 0.0f && owner->transform.GetAngle().y < 0.0f) ||
                          (self->facing < 0.0f && self->owner->transform.GetAngle().y > 0.0f);
            if (turned && !fn_710117b348(self->owner->animation, fn_7100d14318())) {
                bool ignore_priority = fn_710117b348(animation, fn_7100d10658());
                u64 id = reinterpret_cast<UnkIdHolder_l929558*>(GameManagerIdTable().field_0xfd0.data)->id;
                base::reflection::UnkReflTypeIdArg mode;
                mode.id = ignore_priority;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, id, kTrackKey, &mode, &g_action_blend_time_default,
                                                      &g_anim_time_ref_start, &mask);
                goto reset;
            }
        }
    }
    fn_710092b0f0(self);
    return;

reset:
    fn_710092b548(reinterpret_cast<UnkMeleeTarget_b53*>(self));
    fn_710092b548(reinterpret_cast<UnkMeleeTarget_b53*>(self));
}
