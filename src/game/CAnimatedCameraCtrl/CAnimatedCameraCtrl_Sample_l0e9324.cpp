// CAnimatedCameraCtrl's unit (tools/tu_map.py unit 2692): the per-frame update. Takes the view from the animation at
// the current time, placed by the target's offset and the owner's transform, then blends out to the next camera near
// the end, or in from the view held at the start.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/tunable/CTunable.h"
#include "game/CAnimationComponent.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CameraView.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "reflected/CCharClassCameraIgnoreDC_FloorOffsetUpdateTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkSampler_71001b46ec;
struct UnkCutscene_b0181;
struct UnkAnimCamUpdate_l0e9324;

void fn_71001b46ec(UnkSampler_71001b46ec* self, u32 index, base::math::Vector3* position, base::math::Vector3* direction, f32* a,
                   f32* b, f32 t);
f32 fn_7100076800(f32 t);
f32 fn_7100076840(f32 t);
f32 fn_7100076880(f32 t);
f32 fn_71000768a0(f32 t);
f32 fn_7100217e60(f32 f0, f32 f1);
bool fn_710106cd50(UnkCutscene_b0181* self);
void fn_710106cf10(UnkCutscene_b0181* self);
void fn_71010e9c24(UnkAnimCamUpdate_l0e9324* self);

struct UnkCamAnimation_l0e9324 {
    u8 pad_0x0[0x18];
    u8 sampler[0xc4];  // 0x18
    f32 end;           // 0xdc
};

struct UnkCameraComponent_l0e9324 {
    u8 pad_0x0[0xe4];
    f32 fov;   // 0xe4
    f32 roll;  // 0xe8
};

struct UnkOwnerPlacement_l0e9324 {
    u8 pad_0x0[0x104];
    Vector3 position;  // 0x104
    Vector3 angles;    // 0x110
};

struct UnkCamOwner_l0e9324 {
    u8 pad_0x0[0x130];
    UnkOwnerPlacement_l0e9324* placement;  // 0x130
};

struct UnkCamTarget_l0e9324 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    void* model_updater;               // 0x228
};

// A counted weak link.
template <typename T>
struct UnkLink_l0e9324 {
    struct Counted {
        u8 pad_0x0[0x10];
        T* object;  // 0x10
    };
    Counted* counted;

    T* Get() const { return counted ? counted->object : nullptr; }
};

struct UnkGameWorld_l0e9324 {
    u8 pad_0x0[0x58];
    UnkCutscene_b0181* cutscene;  // 0x58
};

// How the blend's progress is eased.
enum UnkBlendEasing_l0e9324 : u32 {
    kEasingParabolas = 0,
    kEasingNone = 1,
    kEasing2 = 2,
    kEasing3 = 3,
    kEasing4 = 4,
    kEasing5 = 5,
};

// The controller as the update reads it (CAnimatedCameraCtrl_BlendToView_l0e9c24.cpp has the blend's view of it).
struct UnkAnimCamSample_l0e9324 {
    u8 pad_0x0[0x18];
    UnkCamOwner_l0e9324* owner;  // 0x18
    u8 pad_0x20[0x48];
    CameraView dest_view;  // 0x68
    u8 pad_0x98[0x18];
    UnkLink_l0e9324<UnkCameraComponent_l0e9324> camera;  // 0xb0
    u8 pad_0xb8[0x180];
    Vector3 field_0x238;
    Vector3 field_0x244;
    u8 pad_0x250[0x58];
    UnkCamAnimation_l0e9324* animation;  // 0x2a8
    u8 pad_0x2b0[0x14];
    f32 time;            // 0x2c4
    f32 elapsed;         // 0x2c8: since the blend in began
    f32 blend_out_time;  // 0x2cc
    u8 pad_0x2d0[0x4];
    UnkBlendEasing_l0e9324 blend_in_easing;  // 0x2d4
    u8 pad_0x2d8[0x4];
    f32 blend_in_time;  // 0x2dc
    u8 pad_0x2e0[0x1b4];
    u32 index;  // 0x494
    u8 pad_0x498[0x8];
    f32 stop_time;  // 0x4a0: -1 for none
    u8 pad_0x4a4[0x4];
    Vector3 offset;  // 0x4a8
    u8 pad_0x4b4[0x4];
    UnkLink_l0e9324<UnkCamTarget_l0e9324> target;  // 0x4b8
    Vector3 angles;                                // 0x4c0
    Vector3 look_at;                               // 0x4cc
    u8 pad_0x4d8[0x8];
    CameraView start_view;  // 0x4e0
    CStrId field_0x510;
    u8 pad_0x518[0x68];
    bool field_0x580;
    u8 pad_0x581[0x3];
    Vector3 target_offset;  // 0x584
    f32 fov_offset;         // 0x590
};
static_assert(__builtin_offsetof(UnkAnimCamSample_l0e9324, animation) == 0x2a8, "layout");
static_assert(__builtin_offsetof(UnkAnimCamSample_l0e9324, blend_in_time) == 0x2dc, "layout");
static_assert(__builtin_offsetof(UnkAnimCamSample_l0e9324, index) == 0x494, "layout");
static_assert(__builtin_offsetof(UnkAnimCamSample_l0e9324, target) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkAnimCamSample_l0e9324, field_0x510) == 0x510, "layout");
static_assert(__builtin_offsetof(UnkAnimCamSample_l0e9324, fov_offset) == 0x590, "layout");

static const u64 kTrack = 0xf4061ff25a2163d6ull;

static inline Vector3& AsVector3(CVector3D& v) { return reinterpret_cast<Vector3&>(v); }

static inline Vector3 Sum(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

static inline void Move(Vector3& v, const Vector3& by) {
    v.x = by.x + v.x;
    v.y = by.y + v.y;
    v.z = by.z + v.z;
}

static inline Vector3 Scaled(f32 k, Vector3 v) { return Vector3(k * v.x, k * v.y, k * v.z); }

static inline Vector3 Transformed(const Matrix44& m, const Vector3& v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &v);
}

static inline void SetIdentity(Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

static inline f32 Lerp(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return (1.0f - t) * a + t * b;
}

static inline Vector3 Lerp(const Vector3& a, const Vector3& b, f32 t) {
    if (t >= 1.0f)
        return b;
    return Sum(Scaled(1.0f - t, a), Scaled(t, b));
}

// Two parabolas that meet at one half.
static inline f32 EaseParabolas(f32 t) {
    if (t < 0.5f)
        return 2.0f * t * t;
    return 4.0f * t + -2.0f * t * t - 1.0f;
}

void fn_71010e9324(UnkAnimCamSample_l0e9324* self) {
    fn_7100764388(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
    if (self->animation) {
        Vector3 position(0.0f, 0.0f, 0.0f);
        Vector3 look_at(0.0f, 0.0f, 0.0f);
        f32 fov = self->camera.Get()->fov;
        f32 roll = self->camera.Get()->roll;
        fn_71001b46ec(reinterpret_cast<UnkSampler_71001b46ec*>(self->animation->sampler), self->index, &position, &look_at,
                      &fov, &roll, self->time);
        fov = self->fov_offset + fov;
        Move(position, self->offset);
        Move(look_at, self->offset);
        const Matrix44 rotation = fn_7100078fc8(self->angles);
        position = Transformed(rotation, position);
        look_at = Transformed(rotation, look_at);

        if (UnkCamTarget_l0e9324* target = self->target.Get()) {
            bool has_offset = true;
            UnkAnimationComponent* animation = target->animation;
            void* model_updater = target->model_updater;
            if (animation && model_updater) {
                // The target's offset is followed only until the action on that track changes.
                if (self->field_0x510.data == &g_string_pool->empty)
                    self->field_0x510 = *fn_7101177ae8(animation, kTrack);
                if (!self->field_0x580) {
                    if (!(self->field_0x510 == *fn_7101177ae8(animation, kTrack))) {
                        self->field_0x580 = true;
                    } else if (!fn_710117b348(animation,
                                              CCharClassCameraIgnoreDC_FloorOffsetUpdateTrack::refl_GetClass())) {
                        Matrix44 m;
                        SetIdentity(m);
                        const u64 key = GameManagerIdTable().field_0xd18.data->Key();
                        fn_71011735e8(reinterpret_cast<UnkEntity*>(model_updater), &key, &m, 0);
                        self->target_offset = Vector3(m.m[3], m.m[7], m.m[11]);
                        AsVector3(self->dest_view.up) = Vector3(m.m[1], m.m[5], m.m[9]);
                    }
                }
            } else if (model_updater) {
                const u64 key = GameManagerIdTable().field_0xd18.data->Key();
                fn_710117364c(model_updater, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&self->target_offset));
            } else {
                has_offset = false;
            }
            if (has_offset) {
                Move(position, self->target_offset);
                Move(look_at, self->target_offset);
            }
        } else {
            Move(position, self->target_offset);
            Move(look_at, self->target_offset);
        }
        if (self->owner) {
            const Matrix44 owner_rotation = fn_7100078fc8(self->owner->placement->angles);
            AsVector3(self->dest_view.position) = Transformed(owner_rotation, position);
            const Vector3& origin = self->owner->placement->position;
            const f32 x = self->dest_view.position.x + origin.x;
            const f32 y = self->dest_view.position.y + origin.y;
            const f32 z = self->dest_view.position.z + origin.z;
            AsVector3(self->dest_view.position) = Vector3(x, y, z);
        }
        self->look_at = look_at;
        if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
            const UnkDropCameraVec3* v = fn_7100d7c9f4(player);
            self->field_0x244 = *reinterpret_cast<const Vector3*>(v);
            self->field_0x238 = self->field_0x244;
        }

        const f32 dx = look_at.x - position.x;
        const f32 dy = look_at.y - position.y;
        const f32 dz = look_at.z - position.z;
        const f32 inverse = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
        AsVector3(self->dest_view.direction) = Vector3(dx * inverse, dy * inverse, dz * inverse);
        const f32 scale = fn_7100132fa0();
        self->dest_view.fov = fn_7100217e60(fov * 180.0f / 3.14159265358979323846, scale);
        self->dest_view.roll = roll;
        const f32 ex = position.x - look_at.x;
        const f32 ey = position.y - look_at.y;
        const f32 ez = position.z - look_at.z;
        self->dest_view.target_distance = sqrtf(ex * ex + ey * ey + ez * ez);
    }

    const f32 end = self->animation ? self->animation->end : 0.0f;
    const f32 blend_out = self->blend_out_time;
    const f32 stop = self->stop_time;
    const f32 limit = stop != -1.0f && stop < end ? stop : end;
    if (blend_out > 0.0f && self->time >= limit - blend_out) {
        UnkCutscene_b0181* cutscene = static_cast<UnkGameWorld_l0e9324*>(g_unk_7101d47330)->cutscene;
        const bool ready = fn_7100219c4c(g_unk_7101d47300);
        if (cutscene && ready && !fn_710106cd50(cutscene))
            fn_710106cf10(cutscene);
        fn_71010e9c24(reinterpret_cast<UnkAnimCamUpdate_l0e9324*>(self));
    } else if (self->blend_in_time > 0.0f && self->blend_in_time >= self->elapsed) {
        f32 t = 1.0f - self->elapsed / self->blend_in_time;
        switch (self->blend_in_easing) {
        case kEasingParabolas:
            t = EaseParabolas(t);
            break;
        case kEasing3:
            t = fn_71000768a0(t);
            break;
        case kEasing4:
            t = fn_7100076880(t);
            break;
        case kEasing5:
            t = fn_7100076840(t);
            break;
        case kEasing2:
            t = fn_7100076800(t);
            break;
        case kEasingNone:
            break;
        }
        CameraView& view = self->dest_view;
        AsVector3(view.position) = Lerp(AsVector3(view.position), AsVector3(self->start_view.position), t);
        AsVector3(view.direction) = Lerp(AsVector3(view.direction), AsVector3(self->start_view.direction), t);
        AsVector3(view.up) = Lerp(AsVector3(view.up), AsVector3(self->start_view.up), t);
        view.fov = Lerp(view.fov, self->start_view.fov, t);
        view.roll = Lerp(view.roll, self->start_view.roll, t);
        view.target_distance = Lerp(view.target_distance, self->start_view.target_distance, t);
    }
}
