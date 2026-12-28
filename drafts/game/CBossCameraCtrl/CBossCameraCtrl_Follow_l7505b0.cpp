// CBossCameraCtrl unit (tools/tu_map.py, unit 1164): after the base update, either snaps through the vtable's
// +0x148, or eases the framing position and distance towards their targets and ramps the blend up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkXformNode.h"
#include "types.h"

struct CCameraBoundaryCtrl;
void fn_710076438c(CCameraBoundaryCtrl* self, f32 dt, bool snap);

struct UnkBossCameraCtrl_l7505b0 {
    void** vtable;
    u8 pad_0x8[0x230];
    base::math::Vector3 position;  // 0x238
    base::math::Vector3 target;    // 0x244
    u8 pad_0x250[4];
    f32 distance;         // 0x254
    f32 target_distance;  // 0x258
    f32 distance_speed;   // 0x25c
    u8 pad_0x260[0xe4];
    f32 speed_scale;  // 0x344
    u8 pad_0x348[0xc];
    f32 blend;  // 0x354

    void vf_0x148() { reinterpret_cast<void (*)(UnkBossCameraCtrl_l7505b0*)>(vtable[0x148 / 8])(this); }
};

static_assert(__builtin_offsetof(UnkBossCameraCtrl_l7505b0, speed_scale) == 0x344, "");
static_assert(__builtin_offsetof(UnkBossCameraCtrl_l7505b0, blend) == 0x354, "");

// `from` moved towards `to` by the weight `t`, clamped to [0, 1].
static inline f32 Approach(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 kept = from * (1.0f - t);
    return to * t + kept;
}

void fn_71007505b0(UnkBossCameraCtrl_l7505b0* self, f32 dt, bool snap) {
    fn_710076438c(reinterpret_cast<CCameraBoundaryCtrl*>(self), dt, snap);
    if (snap) {
        self->vf_0x148();
        return;
    }
    const f32 distance_rate = self->distance_speed * (self->speed_scale * dt * 5e-05f);
    self->position.x = Approach(self->position.x, self->target.x,
                                dt * 0.5f * self->blend * fabsf(self->position.x - self->target.x));
    self->position.y = Approach(self->position.y, self->target.y,
                                dt * 0.25f * self->blend * fabsf(self->position.y - self->target.y));
    self->position.z = Approach(self->position.z, self->target.z,
                                self->blend * dt * fabsf(self->position.z - self->target.z));
    self->distance = Approach(self->distance, self->target_distance,
                              fabsf(self->distance - self->target_distance) * distance_rate);

    const f32 blend = self->blend * 1.025f;
    self->blend = !(blend <= 0.0f) ? (!(blend >= 1.0f) ? blend : 1.0f) : 0.0f;
}
