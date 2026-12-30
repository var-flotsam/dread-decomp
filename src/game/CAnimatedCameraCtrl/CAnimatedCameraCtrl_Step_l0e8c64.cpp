// CAnimatedCameraCtrl's unit (tools/tu_map.py unit 2692): the controller's step. Advances the animation's time by `dt`
// times the speed of its CCharClassAnimSpeedTrack, or takes it from the action the target plays, moves state 0 to 1
// once the view is close to the destination, and calls fn_71010e8ff8 when the time has run out.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/CameraView.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU39.h"
#include "reflected/CCharClassAnimSpeedTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkAnimatedCameraEnd_b0101;
void fn_71010e8ff8(UnkAnimatedCameraEnd_b0101* self);

struct UnkCamShot_l0e8c64 {
    u8 pad_0x0[0xdc];
    f32 field_0xdc;
};

struct UnkCamAnim_l0e8c64 {
    u8 pad_0x0[0x4b8];
    bool field_0x4b8;

    UnkAnimationComponent* Component() { return reinterpret_cast<UnkAnimationComponent*>(this); }
};

struct UnkCamActor_l0e8c64 {
    u8 pad_0x0[0x220];
    UnkCamAnim_l0e8c64* animation;  // 0x220
};

struct UnkCamTarget_l0e8c64 {
    u8 pad_0x0[0x10];
    UnkCamActor_l0e8c64* actor;  // 0x10
};

struct UnkCamEntry_l0e8c64 {
    u8 pad_0x0[0x28];
    f32 field_0x28;
    u8 pad_0x2c[0xc];
    CStrId id;  // 0x38
};

struct UnkAnimatedCameraCtrl_l0e8c64 {
    u8 pad_0x0[0x38];
    CameraView view;       // 0x38
    CameraView dest_view;  // 0x68
    u8 pad_0x98[4];
    u32 field_0x9c;
    u8 pad_0xa0[4];
    f32 field_0xa4;
    u8 pad_0xa8[0x1c];
    f32 field_0xc4;
    u8 pad_0xc8[0x1e0];
    UnkCamShot_l0e8c64* field_0x2a8;
    u8 pad_0x2b0[8];
    CStrId field_0x2b8;
    bool manually_controlled;  // 0x2c0: "ManuallyControlled"
    f32 field_0x2c4;
    f32 field_0x2c8;
    u8 pad_0x2cc[0x1d0];
    f32 init_interp_factor;  // 0x49c: read from the property "InitInterpFactor"
    f32 duration;            // 0x4a0: "Duration"; -1 for none
    u8 pad_0x4a4[0x14];
    UnkCamTarget_l0e8c64* target;  // 0x4b8
    u8 pad_0x4c0[0x1c];
    s32 state;  // 0x4dc
    u8 pad_0x4e0[0xb9];
    bool loop_anim;               // 0x599: "LoopAnim"
    bool use_relative_anim_time;  // 0x59a: "UseRelativeAnimTime"
    u8 pad_0x59b[0xd];
    u8 field_0x5a8[8];

    void Stop() { fn_71010e8ff8(reinterpret_cast<UnkAnimatedCameraEnd_b0101*>(this)); }
};
static_assert(__builtin_offsetof(UnkAnimatedCameraCtrl_l0e8c64, field_0x5a8) == 0x5a8, "layout");

void fn_71010e8c64(UnkAnimatedCameraCtrl_l0e8c64* self, f32 dt) {
    f32 end = self->field_0x2a8 ? self->field_0x2a8->field_0xdc : 0.0f;
    f32 limit = self->duration != -1.0f && self->duration < end ? self->duration : end;
    if (!self->manually_controlled) {
        f32 speed = 1.0f;
        UnkCamAnim_l0e8c64* animation = nullptr;
        bool has_animation = false;
        if (UnkCamActor_l0e8c64* actor = self->target ? self->target->actor : nullptr) {
            animation = actor->animation;
            if (animation) {
                UnkTrackQuery query = {fn_7100ceb8ec(), nullptr, -1.0f};
                fn_710117b08c(animation->Component(), &query);
                speed = query.result ? static_cast<CCharClassAnimSpeedTrack*>(query.result)->fSpeedMultiplier : 1.0f;
                has_animation = true;
            }
        }
        f32 delta;
        if (fn_710002fb70(self->field_0x5a8))
            delta = 0.0f;
        else if (has_animation && animation->field_0x4b8)
            delta = -(speed * dt);
        else
            delta = speed * dt;
        self->field_0x2c8 = delta + self->field_0x2c8;
        const bool relative = self->use_relative_anim_time && has_animation;
        if (relative) {
            const u64 key = 0xf4061ff25a2163d6;
            if (auto* entry = static_cast<UnkCamEntry_l0e8c64*>(fn_7101177d2c(animation->Component(), key))) {
                if (self->field_0x2b8 == entry->id) {
                    f32 length = entry->field_0x28;
                    f32 time = limit * (fn_710117808c(animation->Component(), key) / length);
                    if (time > self->field_0x2c4)
                        self->field_0x2c4 = time;
                } else if (self->field_0x2b8.data == &g_string_pool->empty) {
                    self->field_0x2b8 = entry->id;
                } else {
                    self->Stop();
                }
            }
        } else {
            f32 time = delta + self->field_0x2c4;
            self->field_0x2c4 = time;
            if (self->loop_anim && time >= limit)
                self->field_0x2c4 = time - limit;
        }
    }
    switch (self->state) {
    case 0: {
        f32 blend = self->field_0x2c8 * self->init_interp_factor;
        if (blend <= 0.0f)
            blend = 1.0f;
        self->field_0xc4 = blend;
        f32 zoom = fabsf(self->view.fov - self->dest_view.fov);
        f32 tilt = fabsf(self->view.roll - self->dest_view.roll);
        f32 distance = base::math::Distance(self->view.position, self->dest_view.position);
        f32 turn = base::math::Distance(self->view.direction, self->dest_view.direction);
        if (zoom < 1.0f && tilt < 1.0f && distance < 20.0f && turn < 0.2f) {
            self->state = 1;
            self->field_0xa4 = 0.0f;
            self->field_0xc4 = 0.0f;
            self->field_0x9c = 2;
        }
    }
        // Fall through.
    case 1:
        if (!self->manually_controlled && (!self->field_0x2a8 || self->field_0x2c4 >= limit))
            self->Stop();
        break;
    }
    fn_7100763f9c(reinterpret_cast<CSynchronizedBlockCameraCtrl*>(self), dt);
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
