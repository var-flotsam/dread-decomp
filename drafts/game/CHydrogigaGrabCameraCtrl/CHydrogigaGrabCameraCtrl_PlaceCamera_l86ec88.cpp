// CHydrogigaGrabCameraCtrl (unit 1324): places the camera beside the player from how far they are from the
// grab anchor: offset, direction and field of view are blended between a near, middle and far setting.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::math::Vector3;

struct UnkGrabCamSetting_l86ec88 {
    Vector3 offset;
    Vector3 dir;
    f32 fov;

    UnkGrabCamSetting_l86ec88(const Vector3& offset_, const Vector3& dir_, f32 fov_)
        : offset(offset_), dir(dir_), fov(fov_) {}
    UnkGrabCamSetting_l86ec88(const UnkGrabCamSetting_l86ec88& o) : offset(o.offset), dir(o.dir), fov(o.fov) {}
    UnkGrabCamSetting_l86ec88& operator=(const UnkGrabCamSetting_l86ec88& o) {
        offset = o.offset;
        dir = o.dir;
        fov = o.fov;
        return *this;
    }
};

struct UnkGrabBody_l86ec88 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkGrabLink_l86ec88 {
    u8 pad_0x0[0x10];
    UnkGrabBody_l86ec88* body;  // 0x10
};

struct UnkGrabCamera_l86ec88 {
    u8 pad_0x0[0x68];
    Vector3 pos;  // 0x68
    Vector3 dir;  // 0x74
    u8 pad_0x80[0xc];
    f32 fov;  // 0x8c
    u8 pad_0x90[0x20];
    UnkGrabLink_l86ec88* owner;  // 0xb0
    u8 pad_0xb8[0x148];
    UnkGrabLink_l86ec88* anchor;  // 0x200
};

static_assert(__builtin_offsetof(UnkGrabCamera_l86ec88, owner) == 0xb0, "");
static_assert(__builtin_offsetof(UnkGrabCamera_l86ec88, anchor) == 0x200, "");

__attribute__((visibility("hidden"))) extern f32 g_unk_7172729734;  // far distance
__attribute__((visibility("hidden"))) extern f32 g_unk_7172729738;  // middle distance
__attribute__((visibility("hidden"))) extern f32 g_unk_717272973c;  // near distance

static inline f32 Blend(f32 a, f32 b, f32 t) {
    return t * b + (1.0f - t) * a;
}

static inline Vector3 Blend(const Vector3& a, const Vector3& b, f32 t) {
    return Vector3(Blend(a.x, b.x, t), Blend(a.y, b.y, t), Blend(a.z, b.z, t));
}

static inline UnkGrabCamSetting_l86ec88 Blend(const UnkGrabCamSetting_l86ec88& a,
                                              const UnkGrabCamSetting_l86ec88& b, f32 t) {
    if (t >= 1.0f)
        return b;
    return UnkGrabCamSetting_l86ec88(Blend(a.offset, b.offset, t), Blend(a.dir, b.dir, t),
                                     t < 0.0f ? a.fov : Blend(a.fov, b.fov, t));
}

void fn_710086ec88(UnkGrabCamera_l86ec88* self) {
    if (self->owner == nullptr || self->owner->body == nullptr)
        return;
    UnkGrabBody_l86ec88* player = (UnkGrabBody_l86ec88*)fn_7100dec788(g_unk_7101d47310);
    if (player == nullptr)
        return;
    if (self->anchor == nullptr || self->anchor->body == nullptr)
        return;

    f32 anchor_x = self->anchor->body->x;
    f32 near = g_unk_717272973c;
    f32 distance = __builtin_fabsf(player->x - anchor_x);
    f32 clamped = near;
    if (!(distance <= near))
        clamped = distance >= g_unk_7172729734 ? g_unk_7172729734 : distance;
    bool right = player->x > anchor_x;
    f32 side = right ? clamped : -clamped;
    f32 x = anchor_x + side;
    f32 sign = right ? 1.0f : -1.0f;
    f32 y = player->y;
    f32 z = player->z;

    const UnkGrabCamSetting_l86ec88 near_setting(Vector3(308.06104f, -26.206055f, 1121.632f),
                                                 Vector3(-0.45369115f, 0.12968695f, -0.8815586f), 45.0f);
    const UnkGrabCamSetting_l86ec88 middle_setting(Vector3(218.88086f, -88.08301f, 939.16626f),
                                                   Vector3(-0.521219f, 0.1887451f, -0.8321694f), 50.0f);
    const UnkGrabCamSetting_l86ec88 far_setting(Vector3(-57.135742f, -5.2841797f, 841.5446f),
                                                Vector3(-0.43376616f, 0.15678945f, -0.8871663f), 77.0f);
    UnkGrabCamSetting_l86ec88 setting = middle_setting;
    f32 middle = g_unk_7172729738;
    if (clamped < middle)
        setting = Blend(near_setting, middle_setting, (clamped - near) / (middle - near));
    else if (clamped > middle)
        setting = Blend(middle_setting, far_setting, (clamped - middle) / (g_unk_7172729734 - middle));

    self->pos = Vector3(x + sign * setting.offset.x, y + setting.offset.y, z + setting.offset.z);
    self->dir = Vector3(sign * setting.dir.x, setting.dir.y, setting.dir.z);
    self->fov = setting.fov;
}
