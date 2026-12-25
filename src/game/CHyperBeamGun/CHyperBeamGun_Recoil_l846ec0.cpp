// CHyperBeamGun's unit: updates the beam's recoil track, starting one from a fire-action track, and counts
// down the gun's cooldown when none plays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "reflected/CCharClassHyperBeamRecoilTrack.h"
#include "types.h"

struct UnkHyperBeamCooldown_l846ec0 {
    u8 pad_0x0[0x12a];
    bool field_0x12a;
    u8 pad_0x12b;
    f32 field_0x12c;
};

struct UnkHyperBeamOwner_l846ec0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkHyperBeamCooldown_l846ec0* field_0x2a8;
};

struct UnkHyperBeamGun_l846ec0 {
    u8 pad_0x0[0x18];
    UnkHyperBeamOwner_l846ec0* owner;  // 0x18
    u8 pad_0x20[0x190c - 0x20];
    f32 cooldown;  // 0x190c
    u8 pad_0x1910[0x1918 - 0x1910];
    s64 recoil_id;  // 0x1918
};
static_assert(__builtin_offsetof(UnkHyperBeamGun_l846ec0, recoil_id) == 0x1918, "layout");

void fn_7100846ec0(UnkHyperBeamGun_l846ec0* self, f32 dt) {
    const u64 track = 0xf4061ff25a2163d6ull;
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation) {
        if (self->recoil_id != -1) {
            if (fn_710117ae38(animation, self->recoil_id, false) &&
                fn_710117b348(animation, CCharClassHyperBeamRecoilTrack::refl_GetClass())) {
                if (fn_7101177f58(animation, track) > 3.0f) {
                    UnkSendAction(animation, self->recoil_id, track, 2, g_action_blend_time_default,
                                  AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, 1.0f},
                                  base::global::timeline::AllLayers().bits);
                }
            } else {
                self->recoil_id = -1;
            }
        }
        if (self->recoil_id == -1 && fn_710117b348(animation, fn_7100cf6ef8())) {
            UnkTrackQuery query = {fn_7100cf6ef8(), nullptr, -1.0f};
            fn_710117b08c(animation, &query);
            if (static_cast<UnkTrackRecord*>(query.result)->sAction.data != &g_string_pool->empty) {
                ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                            base::global::timeline::AllLayers().bits);
                reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(&request);
                UnkSendAction(animation, request.action, track, 1, g_action_blend_time_default,
                              AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, 2.0f},
                              base::global::timeline::AllLayers().bits);
                self->recoil_id = request.action;
            }
        }
    }

    if (self->recoil_id != -1)
        return;
    UnkHyperBeamCooldown_l846ec0* cooldown = self->owner->field_0x2a8;
    if (!cooldown)
        return;
    if (!cooldown->field_0x12a && !(cooldown->field_0x12c > 0.0f) && self->cooldown <= 0.0f)
        self->cooldown = 0.12f;
    if (self->cooldown > 0.0f) {
        self->cooldown -= dt;
        if (self->cooldown < 0.0f)
            cooldown->field_0x12c = 0.12f;
    }
}
