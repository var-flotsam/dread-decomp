// CBossCameraCtrl unit (tools/tu_map.py, unit 1164): after the base update, either snaps through the vtable's
// +0x148, or eases the position (+0x238) towards its target (+0x244), each axis by a weight that grows with its
// distance, and the value at +0x254 towards the one at +0x258; the factor at +0x354 then grows, up to 1.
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
    f32 field_0x254;
    f32 field_0x258;
    f32 field_0x25c;
    u8 pad_0x260[0xe4];
    f32 field_0x344;
    u8 pad_0x348[0xc];
    f32 field_0x354;

    void vf_0x148() { reinterpret_cast<void (*)(UnkBossCameraCtrl_l7505b0*)>(vtable[0x148 / 8])(this); }
};

static_assert(__builtin_offsetof(UnkBossCameraCtrl_l7505b0, field_0x344) == 0x344, "");
static_assert(__builtin_offsetof(UnkBossCameraCtrl_l7505b0, field_0x354) == 0x354, "");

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
    self->position.x = Approach(self->position.x, self->target.x,
                                dt * 0.5f * self->field_0x354 * fabsf(self->position.x - self->target.x));
    self->position.y = Approach(self->position.y, self->target.y,
                                dt * 0.25f * self->field_0x354 * fabsf(self->position.y - self->target.y));
    self->position.z = Approach(self->position.z, self->target.z,
                                self->field_0x354 * dt * fabsf(self->position.z - self->target.z));
    self->field_0x254 = Approach(self->field_0x254, self->field_0x258,
                                 self->field_0x344 * dt * 5e-05f * self->field_0x25c *
                                     fabsf(self->field_0x254 - self->field_0x258));

    const f32 grown = self->field_0x354 * 1.025f;
    self->field_0x354 = !(grown <= 0.0f) ? (!(grown >= 1.0f) ? grown : 1.0f) : 0.0f;
}
