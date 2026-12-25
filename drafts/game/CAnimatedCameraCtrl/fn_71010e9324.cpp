// CAnimatedCameraCtrl's unit: the per-frame update. Samples the animated camera's placement, moves it by
// the offsets and the target's floor offset, derives the direction, field of view and distance, then blends
// toward the end placement and ends when the time is up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassCameraIgnoreDC_FloorOffsetUpdateTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkSampler_71001b46ec;
struct UnkCutscene_b0181;
struct UnkAnimCamUpdate_l0e9324;

void fn_71001b46ec(UnkSampler_71001b46ec* self, u32 index, base::math::Vector3* position, base::math::Vector3* direction, f32* a, f32* b,
                   f32 t);
f32 fn_7100076800(f32 t);
f32 fn_7100076840(f32 t);
f32 fn_7100076880(f32 t);
f32 fn_71000768a0(f32 t);
f32 fn_7100217e60(f32 f0, f32 f1);
bool fn_710106cd50(UnkCutscene_b0181* self);
void fn_710106cf10(UnkCutscene_b0181* self);
void fn_71010e9c24(UnkAnimCamUpdate_l0e9324* self);

struct UnkAnimCamItem_l0e9324 {
    u8 pad_0x0[0x18];
    u8 sampler[0xc4];  // 0x18
    f32 field_0xdc;
};

struct UnkAnimCamSource_l0e9324 {
    u8 pad_0x0[0xe4];
    f32 field_0xe4;
    f32 field_0xe8;
};

struct UnkAnimCamSourceHandle_l0e9324 {
    u8 pad_0x0[0x10];
    UnkAnimCamSource_l0e9324* source;
};

struct UnkAnimCamDef_l0e9324 {
    u8 pad_0x0[0x104];
    base::math::Vector3 field_0x104;
    base::math::Vector3 angle;  // 0x110
};

struct UnkAnimCamOwner_l0e9324 {
    u8 pad_0x0[0x130];
    UnkAnimCamDef_l0e9324* def;
};

struct UnkAnimCamActor_l0e9324 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    void* other;                       // 0x228
};

struct UnkAnimCamTarget_l0e9324 {
    u8 pad_0x0[0x10];
    UnkAnimCamActor_l0e9324* actor;
};

struct UnkAnimCamManagers_l0e9324 {
    u8 pad_0x0[0x58];
    UnkCutscene_b0181* cutscene;
};

struct UnkAnimCamUpdate_l0e9324 {
    u8 pad_0x0[0x18];
    UnkAnimCamOwner_l0e9324* owner;  // 0x18
    u8 pad_0x20[0x48];
    base::math::Vector3 pos;  // 0x68
    base::math::Vector3 dir;  // 0x74
    base::math::Vector3 up;   // 0x80
    f32 fov;       // 0x8c
    f32 field_0x90;
    f32 distance;  // 0x94
    u8 pad_0x98[0x18];
    UnkAnimCamSourceHandle_l0e9324* source;  // 0xb0
    u8 pad_0xb8[0x180];
    base::math::Vector3 field_0x238;
    base::math::Vector3 field_0x244;
    u8 pad_0x250[0x58];
    UnkAnimCamItem_l0e9324* item;  // 0x2a8
    u8 pad_0x2b0[0x14];
    f32 time;     // 0x2c4
    f32 elapsed;  // 0x2c8
    f32 field_0x2cc;
    u8 pad_0x2d0[0x4];
    u32 kind;  // 0x2d4
    u8 pad_0x2d8[0x4];
    f32 duration;  // 0x2dc
    u8 pad_0x2e0[0x1b4];
    u32 index;  // 0x494
    u8 pad_0x498[0x8];
    f32 field_0x4a0;
    u8 pad_0x4a4[0x4];
    base::math::Vector3 offset;  // 0x4a8
    u8 pad_0x4b4[0x4];
    UnkAnimCamTarget_l0e9324* target;  // 0x4b8
    base::math::Vector3 angles;                   // 0x4c0
    base::math::Vector3 field_0x4cc;
    u8 pad_0x4d8[0x8];
    base::math::Vector3 end_pos;  // 0x4e0
    base::math::Vector3 end_dir;  // 0x4ec
    base::math::Vector3 end_up;   // 0x4f8
    f32 end_fov;       // 0x504
    f32 end_field_0x90;
    f32 end_distance;  // 0x50c
    CStrId field_0x510;
    u8 pad_0x518[0x68];
    bool field_0x580;
    u8 pad_0x581[0x3];
    base::math::Vector3 floor_offset;  // 0x584
    f32 field_0x590;
};
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, field_0x590) == 0x590, "UnkAnimCamUpdate_l0e9324 layout");
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, field_0x510) == 0x510, "UnkAnimCamUpdate_l0e9324 layout");
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, duration) == 0x2dc, "UnkAnimCamUpdate_l0e9324 layout");
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, index) == 0x494, "UnkAnimCamUpdate_l0e9324 layout");
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, target) == 0x4b8, "UnkAnimCamUpdate_l0e9324 layout");

static f32 Mix(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t >= 0.0f)
        return (1.0f - t) * from + t * to;
    return from;
}

static base::math::Vector3 MixVec(const base::math::Vector3& from, const base::math::Vector3& to, f32 t) {
    if (t < 1.0f)
        return base::math::Vector3((1.0f - t) * from.x + t * to.x, (1.0f - t) * from.y + t * to.y,
                        (1.0f - t) * from.z + t * to.z);
    return to;
}

static f32 Ease(u32 kind, f32 t) {
    switch (kind) {
    case 0:
        if (t < 0.5f)
            return t * (t + t);
        return t * (t * -2.0f) + t * 4.0f + -1.0f;
    case 3:
        return fn_71000768a0(t);
    case 1:
        return t;
    case 2:
        return fn_7100076800(t);
    case 4:
        return fn_7100076880(t);
    case 5:
        return fn_7100076840(t);
    default:
        return t;
    }
}

struct UnkAnimCamIgnoreDummy;

void fn_71010e9324(UnkAnimCamUpdate_l0e9324* self) {
    fn_7100764388(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
    f32 blend_start = 0.0f;
    if (self->item) {
        base::math::Vector3 a(0.0f, 0.0f, 0.0f);
        base::math::Vector3 b(0.0f, 0.0f, 0.0f);
        UnkAnimCamSource_l0e9324* source = self->source->source;
        f32 field_b = source->field_0xe8;
        f32 field_a = source->field_0xe4;
        fn_71001b46ec(reinterpret_cast<UnkSampler_71001b46ec*>(self->item->sampler), self->index, &a, &b, &field_a,
                      &field_b, self->time);
        field_a = self->field_0x590 + field_a;
        a = base::math::Vector3(self->offset.x + a.x, self->offset.y + a.y, self->offset.z + a.z);
        b = base::math::Vector3(self->offset.x + b.x, self->offset.y + b.y, self->offset.z + b.z);
        base::math::Matrix44 rot = fn_7100078fc8(self->angles);
        a = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rot), &a);
        b = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rot), &b);
        bool add_offset = true;
        if (self->target && self->target->actor) {
            UnkAnimCamActor_l0e9324* actor = self->target->actor;
            UnkAnimationComponent* animation = actor->animation;
            void* other = actor->other;
            if (animation && other) {
                if (self->field_0x510.data == &g_string_pool->empty)
                    self->field_0x510 = *fn_7101177ae8(animation, 0xf4061ff25a2163d6ull);
                if (!self->field_0x580) {
                    if (self->field_0x510 == *fn_7101177ae8(animation, 0xf4061ff25a2163d6ull)) {
                        if (!fn_710117b348(animation,
                                           CCharClassCameraIgnoreDC_FloorOffsetUpdateTrack::refl_GetClass())) {
                            base::math::Matrix44 m = {};
                            m.m[15] = 1.0f;
                            m.m[10] = 1.0f;
                            m.m[5] = 1.0f;
                            m.m[0] = 1.0f;
                            u64 key = reinterpret_cast<const CStrId*>(reinterpret_cast<u8*>(&GameManagerIdTable()) + 0xd18)
                                          ->data->Key();
                            fn_71011735e8(reinterpret_cast<UnkEntity*>(other), &key, &m, 0);
                            self->floor_offset = base::math::Vector3(m.m[3], m.m[7], m.m[11]);
                            self->up = base::math::Vector3(m.m[1], m.m[5], m.m[9]);
                        }
                    } else {
                        self->field_0x580 = true;
                    }
                }
            } else if (other) {
                u64 key = reinterpret_cast<const CStrId*>(reinterpret_cast<u8*>(&GameManagerIdTable()) + 0xd18)
                              ->data->Key();
                fn_710117364c(other, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&self->floor_offset));
            } else {
                add_offset = false;
            }
        }
        if (add_offset) {
            a = base::math::Vector3(self->floor_offset.x + a.x, self->floor_offset.y + a.y, self->floor_offset.z + a.z);
            b = base::math::Vector3(self->floor_offset.x + b.x, self->floor_offset.y + b.y, self->floor_offset.z + b.z);
        }
        if (self->owner) {
            base::math::Matrix44 owner_rot = fn_7100078fc8(self->owner->def->angle);
            base::math::Vector3 p = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&owner_rot), &a);
            self->pos = p;
            UnkAnimCamDef_l0e9324* def = self->owner->def;
            self->pos = base::math::Vector3(def->field_0x104.x + p.x, def->field_0x104.y + p.y, def->field_0x104.z + p.z);
        }
        self->field_0x4cc = b;
        if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
            const UnkDropCameraVec3* v = fn_7100d7c9f4(player);
            self->field_0x244 = *reinterpret_cast<const base::math::Vector3*>(v);
            self->field_0x238 = *reinterpret_cast<const base::math::Vector3*>(v);
        }
        f32 dx = b.x - a.x;
        f32 dz = b.z - a.z;
        f32 dy = b.y - a.y;
        f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
        self->dir = base::math::Vector3(dx * inv, dy * inv, dz * inv);
        self->fov = fn_7100217e60(field_a * 180.0f / 3.14159265358979323846, fn_7100132fa0());
        self->field_0x90 = field_b;
        f32 ex = a.x - b.x;
        f32 ey = a.y - b.y;
        f32 ez = a.z - b.z;
        self->distance = sqrtf(ex * ex + ey * ey + ez * ez);
        if (self->item)
            blend_start = self->item->field_0xdc;
    }
    if (self->field_0x2cc > 0.0f) {
        f32 limit = self->field_0x4a0;
        if (!(limit < blend_start && limit != -1.0f))
            limit = blend_start;
        if (self->time >= limit - self->field_0x2cc) {
            u8* world = static_cast<u8*>(g_unk_7101d47330);
            UnkCutscene_b0181* cutscene = reinterpret_cast<UnkAnimCamManagers_l0e9324*>(*reinterpret_cast<void**>(world))->cutscene;
            bool ready = fn_7100219c4c(g_unk_7101d47300);
            if (cutscene && ready) {
                if (!fn_710106cd50(cutscene))
                    fn_710106cf10(cutscene);
            }
            fn_71010e9c24(self);
            return;
        }
    }
    if (self->duration > 0.0f && self->duration >= self->elapsed) {
        f32 t = Ease(self->kind, 1.0f - self->elapsed / self->duration);
        self->pos = MixVec(self->pos, self->end_pos, t);
        self->dir = MixVec(self->dir, self->end_dir, t);
        self->up = MixVec(self->up, self->end_up, t);
        self->fov = Mix(self->fov, self->end_fov, t);
        self->field_0x90 = Mix(self->field_0x90, self->end_field_0x90, t);
        self->distance = Mix(self->distance, self->end_distance, t);
    }
}
