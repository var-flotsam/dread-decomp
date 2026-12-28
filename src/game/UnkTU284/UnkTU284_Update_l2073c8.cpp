// Unit 284: the update of a timed fade effect: when active, it follows its owner's transform, scales the
// time step by the global time scale, counts down its three timers (the second fades every slot of the
// model between two levels), then lets the model update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkSlots.h"
#include "game/UnkSphere.h"
#include "game/UnkTU167.h"
#include "game/UnkTU253.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkFadeEffect_l2073c8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50(bool flag);
    u8 pad_0x8[0x10];
    Transform xform;  // 0x18
    u8 pad_0x74[0xc];
    UnkSphere sphere;  // 0x80
    u8 pad_0xd0[0x10];
    f32 time_limit;  // 0xe0
    u8 pad_0xe4[0x15];
    bool active;  // 0xf9
    bool follow;  // 0xfa
    u8 pad_0xfb[2];
    bool timer_a_running;  // 0xfd
    u8 pad_0xfe[0xa];
    UnkSlots* model;  // 0x108
    f32 timer_a;  // 0x110
    f32 level;  // 0x114
    f32 duration;  // 0x118
    f32 timer_b;  // 0x11c
    f32 level_from;  // 0x120
    f32 level_to;  // 0x124
    f32 timer_c;  // 0x128
    bool restart_b;  // 0x12c
    bool arg_c;  // 0x12d
    bool scaled;  // 0x12e
};
static_assert(__builtin_offsetof(UnkFadeEffect_l2073c8, xform) == 0x18, "layout");
static_assert(__builtin_offsetof(UnkFadeEffect_l2073c8, sphere) == 0x80, "layout");
static_assert(__builtin_offsetof(UnkFadeEffect_l2073c8, model) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkFadeEffect_l2073c8, scaled) == 0x12e, "layout");

bool fn_71002073c8(UnkFadeEffect_l2073c8* self, f32 dt) {
    if (!self->active)
        return false;
    if (self->follow) {
        fn_71001c2480(reinterpret_cast<UnkXformTarget*>(self->model), &self->xform);
        base::math::Vector3 position(self->xform.m[0][3], self->xform.m[1][3], self->xform.m[2][3]);
        fn_7100216978(&self->sphere, &position);
    }
    f32 scale = fn_7100150e50();
    if (scale > 0.0f) {
        if (self->scaled && (!(scale + 0.01f >= 1.0f) || !(scale - 0.01f <= 1.0f))) {
            f32 limit = self->time_limit;
            if (limit > 0.0f) {
                f32 capped = !(limit >= 1.0f) ? limit : 1.0f;
                scale = capped;
                if (limit <= 0.5f)
                    scale = 0.5f;
            }
            dt = scale * dt;
        }
    }
    if (self->timer_a > 0.0f && self->timer_a < 3.4028235e38f) {
        self->timer_a = self->timer_a - dt;
        self->timer_a_running = self->timer_a > 0.0f;
    }
    if (self->timer_b > 0.0f) {
        self->timer_b -= dt;
        if (self->timer_b <= 0.0f) {
            bool restart = self->restart_b;
            self->timer_b = 0.0f;
            if (restart)
                self->vf_0x50(false);
        }
        f32 level = self->level_from;
        f32 ratio = self->timer_b / self->duration;
        f32 to = self->level_to;
        if (!(ratio >= 1.0f)) {
            if (ratio < 0.0f)
                level = to;
            else
            {
                f32 toward = to * (1.0f - ratio);
                level = level * ratio + toward;
            }
        }
        self->level = level;
        base::math::CVector4D color;
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        s32 count = self->model->info->count;
        for (s32 i = 0; i < count; i++) {
            fn_71001c287c(self->model, i, 0, &color, 1);
            color.w = !(level <= 0.0f) ? level : 0.0f;
            fn_71001c2764(self->model, i, 0, &color, 1, true);
        }
    }
    if (self->timer_c > 0.0f) {
        f32 remaining = self->timer_c - dt;
        self->timer_c = remaining;
        if (remaining <= 0.0f) {
            self->timer_c = 0.0f;
            self->vf_0x50(self->arg_c);
        }
    }
    fn_71001c31f0(self->model, 0, dt);
    return self->active;
}
