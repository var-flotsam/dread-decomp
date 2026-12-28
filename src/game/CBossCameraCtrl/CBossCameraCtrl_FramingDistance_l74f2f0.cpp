// CBossCameraCtrl's unit (1164): the camera distance that frames the box around the boss camera's
// targets, clamped to the tunable range.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/CBossCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkBossCameraCtrl_ovb0008;

struct UnkBossCameraSettings_l74f2f0 {
    u8 pad_0x0[0x40];
    f32 min_distance;  // 0x40
    f32 max_distance;  // 0x44
};

template <class T>
struct UnkSettingsRef_l74f2f0 {
    u8 pad_0x0[0x10];
    T* settings;  // 0x10
};

struct UnkBossCameraView_l74f2f0 {
    u8 pad_0x0[0xb0];
    UnkSettingsRef_l74f2f0<CCameraComponent>* camera;             // 0xb0
    UnkSettingsRef_l74f2f0<UnkBossCameraSettings_l74f2f0>* boss;  // 0xb8
    u8 pad_0xc0[0x194];
    f32 distance;         // 0x254
    f32 target_distance;  // 0x258
    f32 distance_speed;   // 0x25c
    u8 pad_0x260[0x48];
    u32 target_count;  // 0x2a8
    u8 pad_0x2ac[0x7c];
    base::math::CVector3D box_max;  // 0x328
    base::math::CVector3D box_min;  // 0x334
    u8 pad_0x340[0x14];
    f32 speed;  // 0x354
};
static_assert(__builtin_offsetof(UnkBossCameraView_l74f2f0, speed) == 0x354, "");

struct UnkPlayerState_l74f2f0 {
    u8 pad_0x0[0x110];
    f32 field_0x110;
};

struct UnkPlayerView_l74f2f0 {
    u8 pad_0x0[0x1f0];
    UnkPlayerState_l74f2f0* state;  // 0x1f0
};

struct UnkBox3_l74f2f0 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};

struct UnkBox2_l74f2f0 {
    base::math::CVector2D min;
    base::math::CVector2D max;

    explicit UnkBox2_l74f2f0(const UnkBox3_l74f2f0& box) {
        fn_710007b430(&min, &box.min);
        fn_710007b430(&max, &box.max);
    }
};

extern base::math::CVector2D g_unk_710164aa70;  // The margin around the box.

UnkBox3_l74f2f0 fn_710074fd08(UnkBossCameraCtrl_ovb0008* self);  // the box around the targets

f32 fn_710074f2f0(UnkBossCameraCtrl_ovb0008* ctrl) {
    UnkBossCameraView_l74f2f0* self = reinterpret_cast<UnkBossCameraView_l74f2f0*>(ctrl);
    f32 distance = 0.0f;
    if (self->camera && self->camera->settings && self->boss && self->boss->settings) {
        fn_710074f550(ctrl);
        UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
        if (player && self->target_count) {
            UnkPlayerState_l74f2f0* state = reinterpret_cast<UnkPlayerView_l74f2f0*>(player)->state;
            if (state && state->field_0x110 < 0.0f) {
                self->distance_speed = 100.0f;
                self->speed = 0.5f;
                self->target_distance = self->distance;
            }
            UnkBox2_l74f2f0 box(fn_710074fd08(ctrl));
            self->box_max = {box.max.x, box.max.y, 0.0f};
            self->box_min = {box.min.x, box.min.y, 0.0f};
            f32 half_width = (box.max.x - box.min.x) * 0.5f;
            base::math::CVector2D margin = g_unk_710164aa70;
            f32 width = margin.x + half_width;
            f32 half_height = (box.max.y - box.min.y) * 0.5f;
            f32 height = (margin.y + half_height) * (5.0f / 3.0f);
            f32 extent = height > width ? height : width;
            f32 min_distance = self->boss->settings->min_distance;
            f32 max_distance = self->boss->settings->max_distance;
            f32 fit = extent / tanf(self->camera->settings->default_fov * 0.5f * 0.017453292f);
            distance = fit <= min_distance ? min_distance : (fit >= max_distance ? max_distance : fit);
            self->target_distance = distance;
        }
    }
    return distance;
}
