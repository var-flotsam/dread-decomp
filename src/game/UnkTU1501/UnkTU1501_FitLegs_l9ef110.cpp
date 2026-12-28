// UnkTU1501 (CSamusMovement's unit): fits the legs to the floor below the two feet: probes the floor under each,
// blends the body's height offset in and out of the tracks that pick the feet, applies the running track's slope
// offsets and hands both leg nodes their position and weight.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkSamusMovement.h"
#include "game/UnkShakernautId.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassTweakSlopeModelOffsetTrack.h"
#include "reflected/CCharClassUseDCFeetForSlopeModelOffsetTrack.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// What a hit object belongs to, and that owner's kind (its hash at +0x30).
struct UnkHitKind_l9ee384 {
    u8 pad_0x0[0x30];
    u64 hash;
};
struct UnkHitOwner_l9ee384 {
    u8 pad_0x0[0x20];
    UnkHitKind_l9ee384* kind;
};
struct UnkHitObject_l9ee384 : base::RefCounted {
    UnkHitOwner_l9ee384* owner;
};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l9ee384 {
    UnkHitObject_l9ee384* ptr;

    UnkHitRef_l9ee384() : ptr(nullptr) {}
    ~UnkHitRef_l9ee384() {
        if (UnkHitObject_l9ee384* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l9ee384& operator=(const UnkHitRef_l9ee384& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_l9ee384 {
    f32 x, y, z;

    UnkHitVec_l9ee384(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l9ee384& operator=(const UnkHitVec_l9ee384& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two
// vectors and flags.
struct UnkHit_l9ee384 {
    UnkHitRef_l9ee384 object;
    UnkHitRef_l9ee384 field_0x8;
    s32 id;
    UnkHitVec_l9ee384 point;
    UnkHitVec_l9ee384 field_0x20;
    UnkHitVec_l9ee384 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l9ee384()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l9ee384& operator=(const UnkHit_l9ee384& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }

    // Whether the object hit is of one of the two kinds that are probed through again.
    bool IsPassThrough() const {
        if (!object.ptr || !object.ptr->owner)
            return false;
        u64 hash = object.ptr->owner->kind->hash;
        return hash == 0x02906979c2f19539 || hash == 0xfb8851303c4b6176;
    }
};
static_assert(sizeof(UnkHit_l9ee384) == 0x48, "UnkHit_l9ee384 layout");

// What the movement's target answers for its kind of surface.
struct UnkTargetSurface_l9ef110 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
};
struct UnkTarget_l9ef110 {
    u8 pad_0x0[0x158];
    UnkTargetSurface_l9ef110* surface;
};

// A leg's node: the offset and the weight it is given and the floor hit under its foot.
struct UnkLeg_l9ef110 {
    u8 pad_0x0[0x60];
    Vector3 position;
    f32 weight;
    u8 pad_0x70[0x28];
    UnkHit_l9ee384 hit;
};
static_assert(__builtin_offsetof(UnkLeg_l9ef110, hit) == 0x98, "layout");

// The flags of the game manager that say the game is paused.
struct UnkModes_l9ef110 {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
};

// A set of animation flags, handed over by value.
struct UnkAnimFlag_l9ef110 {
    u32 value;

    explicit UnkAnimFlag_l9ef110(u32 v) : value(v) {}
    UnkAnimFlag_l9ef110(const UnkAnimFlag_l9ef110& o) : value(o.value) {}
};

struct UnkQuat_7100079e70 {
    f32 x, y, z, w;
};
struct UnkQuatToMat;
struct UnkProbeOwner_l9ee384;
struct UnkSelf_l9eef24;
struct UnkWeightTarget_b46a3;
struct UnkWeightKey_b46a3;

UnkQuat_7100079e70 fn_7100079e70(const Vector3& axis, f32 angle);  // The rotation by `angle` about the axis.
void fn_7100079ed0(Matrix44* mat, const UnkQuatToMat* q);
void fn_71009ee384(UnkProbeOwner_l9ee384* self, const CVector3D* pos, UnkHit_l9ee384* out_hit, f32* out_height);
f32 fn_71009eef24(UnkSelf_l9eef24* self, const CVector3D* from, const CVector3D* to);
void fn_71006cc484(UnkWeightTarget_b46a3* target, const UnkWeightKey_b46a3* key, f32 weight);

__attribute__((visibility("hidden"))) extern const u64 g_unk_710164b490;      // the left foot's point
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164b498;      // the right foot's point
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b4a0;  // the axis the slopes turn about

static inline f32 Min(f32 a, f32 b) {
    return a >= b ? b : a;
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return fabsf(a - b) < tolerance;
}

// Whether v is outside [-0.001, 0.001] (or not a number).
static inline bool NotNearZero(f32 v) {
    return !(v + 0.001f >= 0.0f) || !(v - 0.001f <= 0.0f);
}
static inline bool NotNearZero(const Vector3& v) {
    return NotNearZero(v.x) || NotNearZero(v.y) || NotNearZero(v.z);
}

static inline void Subtract(Vector3& v, const Vector3& o) {
    v.x -= o.x;
    v.y -= o.y;
    v.z -= o.z;
}
static inline void Add(Vector3& v, const Vector3& o) {
    v.x += o.x;
    v.y += o.y;
    v.z += o.z;
}
static inline Vector3 Scaled(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

// A column of a matrix: its axes, and its translation in the last.
static inline Vector3 Column(const Matrix44& m, s32 i) {
    Vector3 v;
    v.x = m.m[i];
    v.y = m.m[i + 4];
    v.z = m.m[i + 8];
    return v;
}
static inline Vector3 Translation(const Matrix44& m) {
    return Column(m, 3);
}
static inline Vector3 Forward(const Matrix44& m) {
    return Column(m, 2);
}

static inline void SetIdentity(Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

static inline UnkAnimationComponent* Anim(const UnkSamusMovement* self) {
    return static_cast<UnkAnimationComponent*>(self->actor->field_0x220);
}

static inline UnkLeg_l9ef110* Leg(const UnkSamusMovement* self, s32 i) {
    return reinterpret_cast<UnkLeg_l9ef110*>(self->legs[i]);
}

static inline UnkTarget_l9ef110* GetTarget(const UnkSamusMovement* self) {
    return self->field_0x128 ? reinterpret_cast<UnkTarget_l9ef110*>(self->field_0x128->target) : nullptr;
}

static inline bool HasTarget(const UnkSamusMovement* self) {
    return self->field_0x128 && self->field_0x128->target;
}

static inline bool IsPaused() {
    auto* modes = reinterpret_cast<UnkModes_l9ef110*>(g_unk_7101d47310);
    return (modes->field_0xc8 || modes->field_0x10c) && modes->field_0xc4 && !modes->field_0xc6;
}

static inline bool HasObject(const UnkHit_l9ee384* hit) {
    return hit->object.ptr && hit->object.ptr->owner;
}

static inline void SetFlag(UnkAnimationComponent* animation, UnkAnimFlag_l9ef110 flag) {
    fn_7101178564(reinterpret_cast<UnkShakernautCtrl_b53*>(animation),
                  reinterpret_cast<const UnkShakernautId_b53*>(&flag), true, false);
}
static inline void ClearFlag(UnkAnimationComponent* animation, UnkAnimFlag_l9ef110 flag) {
    fn_71011785a8(reinterpret_cast<UnkShakernautCtrl_b53*>(animation),
                  reinterpret_cast<const UnkShakernautId_b53*>(&flag), true, false);
}

static inline f32 SlopeAngle(UnkSamusMovement* self, const Vector3& from, const Vector3& to) {
    return fn_71009eef24(reinterpret_cast<UnkSelf_l9eef24*>(self), reinterpret_cast<const CVector3D*>(&from),
                         reinterpret_cast<const CVector3D*>(&to));
}

static inline void ProbeFloor(UnkSamusMovement* self, const Vector3& from, UnkHit_l9ee384* hit, f32* height) {
    fn_71009ee384(reinterpret_cast<UnkProbeOwner_l9ee384*>(self), reinterpret_cast<const CVector3D*>(&from), hit,
                  height);
}

// The floor's height under the two feet. False, with the heights left alone, on a target of kind 2.
static inline bool ProbeFeet(UnkSamusMovement* self, Vector3 left, Vector3 right, UnkHit_l9ee384* left_hit,
                             UnkHit_l9ee384* right_hit, f32* left_height, f32* right_height) {
    UnkTarget_l9ef110* target = GetTarget(self);
    if (target && target->surface && target->surface->GetKind() == 2)
        return false;
    Vector3 left_from = left;
    ProbeFloor(self, left_from, left_hit, left_height);
    Vector3 right_from = right;
    ProbeFloor(self, right_from, right_hit, right_height);
    return true;
}

// The point on the floor below a foot.
static inline CVector3D GroundPoint(const Vector3& foot, f32 height) {
    return CVector3D{foot.x, height, 0.0f};
}

// The angle from straight up to the floor's normal.
inline f32 NormalAngle_l9ef110(const CVector3D& normal) {
    CVector3D up = {0.0f, 1.0f, 0.0f};
    f32 side = base::math::Cross(normal, up).z >= 0.0f ? 1.0f : -1.0f;
    f32 cosine = base::math::Dot(normal, up);
    return acosf(cosine <= -1.0f ? -1.0f : Min(cosine, 1.0f)) * side;
}

// Turns a foot's offset with the floor under it, mirrored when the actor faces the other way.
inline void TurnOffset_l9ef110(Vector3& offset, const UnkLeg_l9ef110* leg, const Vector3& facing) {
    UnkQuat_7100079e70 turn =
        fn_7100079e70(g_unk_710164b4a0, NormalAngle_l9ef110(reinterpret_cast<const CVector3D&>(leg->hit.normal)));
    Matrix44 rotation;
    SetIdentity(rotation);
    fn_7100079ed0(&rotation, reinterpret_cast<const UnkQuatToMat*>(&turn));
    f32 side = facing.x >= 0.0f ? 1.0f : -1.0f;
    offset = Scaled(side,
                    TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &offset));
}

void fn_71009ef110(UnkSamusMovement* self, Vector3* left, Vector3* right) {
    UnkAnimationComponent* animation = Anim(self);

    Subtract(*left, self->field_0x532c);
    Subtract(*right, self->field_0x5338);
    if (IsNear(left->x, self->field_0x5350.x, 0.2f))
        left->x = self->field_0x5350.x;
    else
        self->field_0x5350 = *left;
    if (IsNear(right->x, self->field_0x535c.x, 0.2f))
        right->x = self->field_0x535c.x;
    else
        self->field_0x535c = *right;

    UnkHit_l9ee384* left_hit = &Leg(self, 0)->hit;
    UnkHit_l9ee384* right_hit = &Leg(self, 1)->hit;
    f32 right_height = 0.0f;
    f32 left_height = 0.0f;
    ProbeFeet(self, *left, *right, left_hit, right_hit, &left_height, &right_height);
    Vector3 left_position(0.0f, left_height, 0.0f);
    Vector3 right_position(0.0f, right_height, 0.0f);

    Vector3 left_floor(left->x, left_position.y, 0.0f);
    Vector3 right_floor(right->x, right_position.y, 0.0f);
    f32 angle;
    f32 blend;
    UnkTrackQuery feet_query = {CCharClassUseDCFeetForSlopeModelOffsetTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(animation, &feet_query);
    if (feet_query.result) {
        if (!self->field_0x5344) {
            self->field_0x5344 = true;
            self->field_0x5348 = SlopeAngle(self, right_floor, left_floor);
            self->field_0x534c = self->field_0x5324;
            UnkTrackQuery turn_query = {fn_7100d2b3a8(), nullptr, -1.0f};
            fn_710117b08c(animation, &turn_query);
            if (turn_query.result)
                self->field_0x5348 = -self->field_0x5348;
        }

        UnkEntity* model = static_cast<UnkEntity*>(self->actor->field_0x228);
        Matrix44 left_foot;
        SetIdentity(left_foot);
        Matrix44 right_foot;
        SetIdentity(right_foot);
        fn_71011735e8(model, &g_unk_710164b490, &left_foot, 0);
        fn_71011735e8(model, &g_unk_710164b498, &right_foot, 0);
        Vector3 left_point = Translation(left_foot);
        Vector3 right_point = Translation(right_foot);
        f32 floor_height = fn_7100977bec(static_cast<UnkFlagged*>(self->actor->field_0x208));
        f32 y = self->actor->field_0x54 - floor_height;
        left_point.y = y;
        right_point.y = y;

        UnkHit_l9ee384 left_foot_hit;
        UnkHit_l9ee384 right_foot_hit;
        f32 right_foot_height;
        f32 left_foot_height;
        CVector3D left_ground;  // not set on a target of kind 2, where the original leaves them unset too
        CVector3D right_ground;
        if (ProbeFeet(self, left_point, right_point, &left_foot_hit, &right_foot_hit, &left_foot_height,
                      &right_foot_height)) {
            left_ground = GroundPoint(left_point, left_foot_height);
            right_ground = GroundPoint(right_point, right_foot_height);
        }
        Vector3 left_target(left_point.x, left_ground.y, 0.0f);
        Vector3 right_target(right_point.x, right_ground.y, 0.0f);
        Add(left_target, self->field_0x532c);
        Add(right_target, self->field_0x5338);
        self->field_0x5328 = left_target.y < right_target.y ? left_target.y : right_target.y;
        f32 target_angle = SlopeAngle(self, left_target, right_target);

        f32 frame = fn_7101177f58(animation, 0xf4061ff25a2163d6);
        const base::global::timeline::CTrack* track = feet_query.result;
        f32 progress = (frame - track->start) / (track->end - track->start);
        blend = progress <= 0.0f ? 0.0f : Min(progress, 1.0f);
        angle = Lerp(self->field_0x5348, target_angle, blend);
    } else {
        self->field_0x5344 = false;
        self->field_0x5328 = left_position.y < right_position.y ? left_position.y : right_position.y;
        angle = SlopeAngle(self, left_floor, right_floor);
        blend = 0.0f;
    }

    const Vector3& zero = reinterpret_cast<const Vector3&>(g_unk_710164779c);
    self->field_0x532c = zero;
    self->field_0x5338 = zero;
    f32 right_weight = 0.0f;
    f32 left_weight = 0.0f;
    if (self->field_0x5328 >= 0.0f) {
        self->field_0x5328 = 0.0f;
    } else if (HasObject(right_hit) && HasObject(left_hit)) {
        UnkTrackQuery tweak_query = {CCharClassTweakSlopeModelOffsetTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(animation, &tweak_query);
        auto* tweak = static_cast<CCharClassTweakSlopeModelOffsetTrack*>(tweak_query.result);
        f32 fade = 0.0f;
        if (tweak) {
            f32 frame = fn_7101177f58(animation, 0xf4061ff25a2163d6);
            tweak = static_cast<CCharClassTweakSlopeModelOffsetTrack*>(tweak_query.result);
            fade = 1.0f;
            if (tweak->fFadeInFrames != 0.0f) {
                f32 progress = (frame - tweak->start) / tweak->fFadeInFrames;
                fade = progress <= 0.0f ? 0.0f : Min(progress, 1.0f);
            }
            if (tweak->fFadeOutFrames != 0.0f) {
                f32 rest = (tweak->end - frame) / tweak->fFadeOutFrames;
                fade *= rest <= 0.0f ? 0.0f : Min(rest, 1.0f);
            }
        }

        f32 slope = fabsf(angle);
        if (angle > 0.01f) {
            bool first = self->field_0x5310 == 1;
            self->field_0x5328 += slope * (first ? self->field_0x54f8 : self->field_0x5500);
            f32 right_full = first ? self->field_0x54d8 : self->field_0x54e8;
            f32 left_full = first ? self->field_0x54dc : self->field_0x54ec;
            self->field_0x5338 = Scaled(slope, first ? self->field_0x5478 : self->field_0x54a8);
            self->field_0x532c = Scaled(slope, first ? self->field_0x5484 : self->field_0x54b4);
            right_weight = slope * right_full;
            left_weight = slope * left_full;
            if (fade > 0.0f)
                self->field_0x5328 += slope * fade * tweak->fSlopeUpOffset;
        } else if (angle < -0.01f) {
            bool first = self->field_0x5310 == 1;
            self->field_0x5328 += slope * (first ? self->field_0x54fc : self->field_0x5504);
            f32 right_full = first ? self->field_0x54e0 : self->field_0x54f0;
            f32 left_full = first ? self->field_0x54e4 : self->field_0x54f4;
            self->field_0x5338 = Scaled(slope, first ? self->field_0x5490 : self->field_0x54c0);
            self->field_0x532c = Scaled(slope, first ? self->field_0x549c : self->field_0x54cc);
            right_weight = slope * right_full;
            left_weight = slope * left_full;
            if (fade > 0.0f)
                self->field_0x5328 += slope * fade * tweak->fSlopeDownOffset;
        }

        u64 key = 0xe3dd6a1b682cac7b;
        fn_71006cc484(reinterpret_cast<UnkWeightTarget_b46a3*>(animation->field_0x80),
                      reinterpret_cast<const UnkWeightKey_b46a3*>(&key), angle);
        if (slope > 0.01f) {
            SetFlag(animation, UnkAnimFlag_l9ef110(1));
            if (angle > 0.0f)
                SetFlag(animation, UnkAnimFlag_l9ef110(0x4000));
            else
                ClearFlag(animation, UnkAnimFlag_l9ef110(0x4000));
        } else {
            ClearFlag(animation, UnkAnimFlag_l9ef110(1));
            ClearFlag(animation, UnkAnimFlag_l9ef110(0x4000));
        }
    }
    if (feet_query.result)
        self->field_0x5328 = Lerp(self->field_0x534c, self->field_0x5328, blend);

    Vector3 facing = Forward(fn_710002614c(reinterpret_cast<const Matrix44*>(self->actor->field_0x38)));
    if (NotNearZero(self->field_0x532c)) {
        TurnOffset_l9ef110(self->field_0x532c, Leg(self, 0), facing);
        Add(left_position, self->field_0x532c);
    }
    if (NotNearZero(self->field_0x5338)) {
        TurnOffset_l9ef110(self->field_0x5338, Leg(self, 1), facing);
        Add(right_position, self->field_0x5338);
    }
    Leg(self, 0)->weight = left_weight;
    Leg(self, 1)->weight = right_weight;
    Leg(self, 0)->position = left_position;
    Leg(self, 1)->position = right_position;

    bool running = fn_710117b348(Anim(self), fn_7100d25ea8()) && HasTarget(self);
    bool locked = fn_7100df5740(g_unk_7101d47310);
    bool paused = IsPaused();
    if (running) {
        f32 along = Dot(Vector3(self->field_0x154[0], self->field_0x154[1], self->field_0x154[2]), facing);
        if (along > 0.1f) {
            if (locked)
                self->field_0x5328 = self->field_0x5514;
            else if (paused)
                self->field_0x5328 = self->field_0x551c;
            else
                self->field_0x5328 = self->field_0x550c;
        } else if (along < -0.1f) {
            if (locked)
                self->field_0x5328 = self->field_0x5510;
            else if (paused)
                self->field_0x5328 = self->field_0x5518;
            else
                self->field_0x5328 = self->field_0x5508;
        }
    }
}
