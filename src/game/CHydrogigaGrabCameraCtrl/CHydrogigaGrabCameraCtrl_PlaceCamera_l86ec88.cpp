// CHydrogigaGrabCameraCtrl (unit 1324): places the camera beside the player from how far they are from the
// grab anchor: offset, direction and field of view are blended between a near, middle and far setting.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::math::Vector3;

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
    return (1.0f - t) * a + t * b;
}

static inline Vector3 Scale(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

static inline Vector3 Add(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vector3 Blend(const Vector3& a, const Vector3& b, f32 t) {
    return Add(Scale(a, 1.0f - t), Scale(b, t));
}

static inline f32 BlendClamped(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return Blend(a, b, t);
}

static inline void BlendSetting(Vector3& offset, Vector3& dir, f32& fov, const Vector3& a_offset, const Vector3& a_dir,
                                f32 a_fov, const Vector3& b_offset, const Vector3& b_dir, f32 b_fov, f32 t) {
    if (t >= 1.0f) {
        offset = b_offset;
        dir = b_dir;
        fov = b_fov;
        return;
    }
    offset = Blend(a_offset, b_offset, t);
    dir = Blend(a_dir, b_dir, t);
    fov = BlendClamped(a_fov, b_fov, t);
}

static inline void Place(UnkGrabCamera_l86ec88* self, const Vector3& pos, f32 fov, const Vector3& dir) {
    self->pos = pos;
    self->fov = fov;
    self->dir = dir;
}

void fn_710086ec88(UnkGrabCamera_l86ec88* self) {
    if (self->owner == nullptr || self->owner->body == nullptr)
        return;
    UnkGrabBody_l86ec88* player = reinterpret_cast<UnkGrabBody_l86ec88*>(fn_7100dec788(g_unk_7101d47310));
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
    const f32 y = player->y;
    const f32 z = player->z;
    const bool right = player->x > anchor_x;
    const f32 x = anchor_x + (right ? clamped : -clamped);
    const f32 sign = right ? 1.0f : -1.0f;

    const Vector3 near_offset(308.06104f, -26.206055f, 1121.632f);
    const Vector3 near_dir(-0.45369115f, 0.12968695f, -0.8815586f);
    const f32 near_fov = 45.0f;
    const Vector3 middle_offset(218.88086f, -88.08301f, 939.16626f);
    const Vector3 middle_dir(-0.521219f, 0.1887451f, -0.8321694f);
    const f32 middle_fov = 50.0f;
    const Vector3 far_offset(-57.135742f, -5.2841797f, 841.5446f);
    const Vector3 far_dir(-0.43376616f, 0.15678945f, -0.8871663f);
    const f32 far_fov = 77.0f;

    const f32 middle = g_unk_7172729738;
    Vector3 offset = middle_offset;
    Vector3 dir = middle_dir;
    f32 fov = middle_fov;
    if (clamped < middle)
        BlendSetting(offset, dir, fov, near_offset, near_dir, near_fov, middle_offset, middle_dir, middle_fov,
                     (clamped - near) / (middle - near));
    else if (clamped > middle)
        BlendSetting(offset, dir, fov, middle_offset, middle_dir, middle_fov, far_offset, far_dir, far_fov,
                     (clamped - middle) / (g_unk_7172729734 - middle));

    Place(self, Vector3(x + sign * offset.x, y + offset.y, z + offset.z), fov, Vector3(sign * dir.x, dir.y, dir.z));
}
