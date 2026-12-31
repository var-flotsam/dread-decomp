// Unit 1118 (no name hint): the step of the path-following state. While the followed path is active (and the owner's
// character class does not ignore following it) it eases its speed to the wanted one and picks a direction to the point
// on the path; otherwise it stays where the owner is. Then it marks the owner's movement as near its path and, in mode
// 3, sends the owner's effect sink a kind-3 parameter block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/SetPoint2DFromSourceAndOffsetToOwner.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1118.h"
#include "game/UnkTU1124.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkFollow_l6fdd9c;
struct UnkReachState_l6fd70c;
struct UnkTU1119_l6ff9c4;
bool fn_71006fd70c(UnkReachState_l6fd70c* self);
void fn_71006fdd9c(UnkFollow_l6fdd9c* self);

// A value that may be set.
template <class T>
struct UnkOpt_l6fceb4 {
    T value;
    bool has;

    bool Get(T* out) const {
        if (has)
            *out = value;
        return has;
    }
};

// The value, or `fallback` when it is not set.
template <class T>
static inline const T& ValueOr(const UnkOpt_l6fceb4<T>& option, const T& fallback) {
    const T* value = &fallback;
    if (option.has)
        value = &option.value;
    return *value;
}

// A path: its parts are paths too, and the last ones give their point.
struct UnkPath_l6fceb4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector2D* GetPoint();
    virtual bool IsActive();  // 0x20
    virtual s32 GetCount();   // 0x28
    virtual UnkPath_l6fceb4* GetPart(s32 index);

    // The part at `index`; asks for the count given.
    UnkPath_l6fceb4* At(s32 index) {
        GetCount();
        return GetPart(index);
    }
};

// The settings the state starts from.
struct UnkSettings_l6fceb4 {
    u8 pad_0x0[0x58];
    s32 mode;  // 0x58
    f32 range;
    f32 strength;  // 0x60
};

struct UnkOwnerMovement_l6fceb4 {
    u8 pad_0x0[0x58];
    Vector3 direction;  // 0x58
    u8 pad_0x64[0x18c];
    bool near_path;  // 0x1f0
};
static_assert(__builtin_offsetof(UnkOwnerMovement_l6fceb4, near_path) == 0x1f0, "layout");

struct UnkOwnerAI_l6fceb4 {
    u8 pad_0x0[0x1794];
    bool fast;  // 0x1794
};

// The owner's effect sink: vf_0x370 gives its direction.
struct UnkSink_l6fceb4 {
    void** vtable;
    Vector3 GetDirection() {
        return reinterpret_cast<Vector3 (*)(UnkSink_l6fceb4*)>(vtable[0x370 / 8])(this);
    }
};

// The block sent to the effect sink (vtable g_unk_7101a2e208, kind 3).
struct UnkSinkParams_l6fceb4 {
    void** vtable;
    UnkOpt_l6fceb4<f32> speed;
    UnkOpt_l6fceb4<f32> nearest;       // 0x10
    UnkOpt_l6fceb4<Vector3> direction;  // 0x18
    UnkOpt_l6fceb4<Vector3> to_target;  // 0x28
    u32 kind;                          // 0x38
    u8 field_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkSinkParams_l6fceb4, kind) == 0x38, "layout");

struct UnkFollowState_l6fceb4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;    // 0x30
    CVector3D target;   // 0x38
    Vector3 direction;  // 0x44
    f32 speed;          // 0x50
    u8 pad_0x54[0x14];
    UnkSettings_l6fceb4* settings;  // 0x68
    u8 pad_0x70[0xac - 0x70];
    s32 part;   // 0xac
    s32 index;  // 0xb0
    u8 pad_0xb4[0xc0 - 0xb4];
    CVector2D point;  // 0xc0
    bool has_next;    // 0xc8
    u8 pad_0xc9[0xd4 - 0xc9];
    CVector2D path_point;  // 0xd4
    u8 pad_0xdc[0xec - 0xdc];
    Vector3 to_target;  // 0xec
    f32 current_speed;  // 0xf8
    u8 pad_0xfc[0x108 - 0xfc];
    UnkOpt_l6fceb4<Vector3> given_direction;  // 0x108
    UnkOpt_l6fceb4<f32> wanted_speed;         // 0x118
    u8 pad_0x120[0x138 - 0x120];
    UnkOpt_l6fceb4<UnkPath_l6fceb4*> path;  // 0x138
    u8 pad_0x148[0x15c - 0x148];
    UnkOpt_l6fceb4<f32> acceleration;  // 0x15c
    UnkOpt_l6fceb4<s32> mode;          // 0x164
    UnkOpt_l6fceb4<f32> range;         // 0x16c
    UnkOpt_l6fceb4<f32> strength;      // 0x174
    u8 pad_0x17c[0x193 - 0x17c];
    bool field_0x193;
    bool field_0x194;
    u8 pad_0x195[0x201 - 0x195];
    UnkOpt_l6fceb4<u8> straight;  // 0x201
    u8 pad_0x203[2];
    bool field_0x205;
    bool field_0x206;
    u8 pad_0x207[0x210 - 0x207];
    bool field_0x210;
    u8 pad_0x211[7];
    void* own_path;  // 0x218: the vtable of the path the state holds itself
    u8 pad_0x220[0x12ca0 - 0x220];
    f32 nearest;  // 0x12ca0

    UnkPath_l6fceb4* OwnPath() { return reinterpret_cast<UnkPath_l6fceb4*>(&own_path); }
};
static_assert(__builtin_offsetof(UnkFollowState_l6fceb4, wanted_speed) == 0x118, "layout");
static_assert(__builtin_offsetof(UnkFollowState_l6fceb4, path) == 0x138, "layout");
static_assert(__builtin_offsetof(UnkFollowState_l6fceb4, mode) == 0x164, "layout");
static_assert(__builtin_offsetof(UnkFollowState_l6fceb4, straight) == 0x201, "layout");
static_assert(__builtin_offsetof(UnkFollowState_l6fceb4, own_path) == 0x218, "layout");
static_assert(__builtin_offsetof(UnkFollowState_l6fceb4, nearest) == 0x12ca0, "layout");

static inline void SetWords(Vector3* out, const Vector3& v) {
    *out = v;
}

static inline CVector3D PositionOf(const UnkActor* owner) {
    f32 px = owner->field_0x44;
    f32 py = owner->field_0x54;
    f32 pz = owner->field_0x64;
    CVector3D position = {px, py, pz};
    return position;
}

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

inline f32 Dot_l6fceb4(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline void Normalize(Vector3& v) {
    f32 inverse = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

// The path the state follows, when it is active.
static inline UnkPath_l6fceb4* ActivePath(UnkPath_l6fceb4* path) {
    return path->IsActive() ? path : nullptr;
}
static inline UnkPath_l6fceb4* FollowedPath(UnkFollowState_l6fceb4* self) {
    if (self->path.has)
        if (UnkPath_l6fceb4* path = self->path.value)
            return ActivePath(path);
    return nullptr;
}

// Eases the current speed towards the wanted one, at once when the character class says so.
static inline void EaseSpeed(UnkFollowState_l6fceb4* self, f32 wanted, UnkAnimationComponent* animation, f32 dt) {
    const f32 epsilon = 0.001f;
    if (!(self->current_speed + epsilon >= wanted && self->current_speed - epsilon <= wanted)) {
        if (animation && fn_710117b348(animation, fn_7100d0a348())) {
            self->current_speed = wanted;
        } else {
            f32 acceleration = self->acceleration.has ? self->acceleration.value : 1.0f;
            UnkOwnerAI_l6fceb4* ai = static_cast<UnkOwnerAI_l6fceb4*>(self->owner->field_0x240);
            if (ai && ai->fast)
                acceleration *= 4.0f;
            f32 sign = self->current_speed > wanted ? -1.0f : 1.0f;
            self->current_speed += acceleration * (sign * dt);
            if (sign > 0.0f ? self->current_speed > wanted : self->current_speed < wanted)
                self->current_speed = wanted;
        }
    }
    self->speed = self->current_speed;
}


// Whether the direction to the target may change: always, unless the state only lets it while the sink already heads
// the way it goes.
static inline bool TakesNewDirection(UnkFollowState_l6fceb4* self) {
    return !self->field_0x206 || self->field_0x205 ||
           Dot_l6fceb4(self->direction, static_cast<UnkSink_l6fceb4*>(self->owner->field_0x218)->GetDirection()) > 0.0f;
}

// The component of `v` along an axis.
static inline f32 Component(Vector3 v, u32 axis) {
    switch (axis) {
    case 0:
        return v.x;
    case 1:
        return v.y;
    default:
        return v.z;
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006fceb4(UnkFollowState_l6fceb4* self, f32 dt) {
    fn_71007038c0(reinterpret_cast<UnkTU1123_b257c*>(self));
    UnkPath_l6fceb4* path = self->path.has ? self->path.value : nullptr;
    self->nearest = 3.4028235e38f;
    bool reached = fn_71006fd70c(reinterpret_cast<UnkReachState_l6fd70c*>(self));

    bool following = false;
    UnkAnimationComponent* animation = nullptr;
    if (path) {
        animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        if (path->IsActive() && !(animation && fn_710117b348(animation, fn_7100d0a858())))
            following = true;
    }
    if (!following) {
        UnkActor* owner = self->owner;
        f32 px = owner->field_0x44;
        f32 py = owner->field_0x54;
        f32 pz = owner->field_0x64;
        self->target.x = px;
        self->target.y = py;
        self->target.z = pz;
    } else {
        if (self->part < 0 && !self->field_0x210)
            fn_71006fc7c4(reinterpret_cast<UnkStartState_l6fc7c4*>(self),
                          reinterpret_cast<UnkReadyObject_l6fe894*>(FollowedPath(self)));
        if (!self->has_next && fn_71006fda48(reinterpret_cast<UnkTU1119_l6ff9c4*>(self))) {
            self->current_speed = 0.0f;
            fn_71006fdba4(reinterpret_cast<UnkTU1118Resettable*>(self));
        } else {
            f32 wanted;
            if (self->wanted_speed.Get(&wanted))
                EaseSpeed(self, wanted, animation, dt);
            if (!reached)
                fn_71006fdd9c(reinterpret_cast<UnkFollow_l6fdd9c*>(self));
            CVector2D position;
            {
                CVector3D owner_position = PositionOf(self->owner);
                fn_710007b430(&position, &owner_position);
            }
            self->target.x = self->point.x;
            self->target.y = self->point.y;
            self->target.z = 0.0f;
            u8 straight = self->straight.has ? self->straight.value : 0;
            Vector3 given(0.0f, 0.0f, 0.0f);
            self->given_direction.Get(&given);
            bool none_given = true;
            for (u32 axis = 0; axis < 3; ++axis)
                none_given = none_given && IsNearZero(Component(given, axis));
            if (none_given) {
                self->direction = static_cast<UnkOwnerMovement_l6fceb4*>(self->owner->field_0x1f0)->direction;
                if (straight) {
                    self->direction = Vector3(self->point.x - position.x, self->point.y - position.y, 0.0f);
                    Normalize(self->direction);
                } else if (position.x < self->point.x) {
                    self->direction = Vector3(1.0f, 0.0f, 0.0f);
                } else if (self->point.x < position.x) {
                    self->direction = Vector3(-1.0f, 0.0f, 0.0f);
                }
            } else {
                self->direction = given;
            }
            if (UnkSettings_l6fceb4* settings = self->settings) {
                s32 mode = ValueOr(self->mode, settings->mode);
                if (mode != 0) {
                    f32 height = self->point.y - position.y;
                    f32 value = height;
                    switch (mode) {
                    case 2:
                        value = -height;
                        break;
                    case 3:
                        value = fabsf(height);
                        break;
                    case 4:
                        value = -fabsf(height);
                        break;
                    }
                    f32 range = ValueOr(self->range, settings->range);
                    f32 strength = ValueOr(self->strength, settings->strength);
                    f32 limited = value <= -range ? -range : (value >= range ? range : value);
                    self->direction.y = strength * (limited / range);
                    Normalize(self->direction);
                }
            }
        }
    }

    if (UnkOwnerMovement_l6fceb4* movement = static_cast<UnkOwnerMovement_l6fceb4*>(self->owner->field_0x1f0)) {
        bool near_path = false;
        if (self->field_0x194 && self->field_0x193 && self->part >= 0 && self->index >= 0) {
            CVector3D position = PositionOf(self->owner);
            UnkPath_l6fceb4* active = ActivePath(self->path.value);
            s32 index = self->index;
            UnkPath_l6fceb4* part;
            if (index >= 0) {
                active->IsActive();
                active->GetCount();
                part = active->At(0)->At(index);
            } else {
                UnkPath_l6fceb4* own = self->OwnPath();
                index += own->GetCount();
                part = own->At(index);
            }
            const CVector2D* point = part->GetPoint();
            CVector3D from = {point->x, point->y, position.z};
            CVector3D to = {self->path_point.x, self->path_point.y, position.z};
            near_path =
                fn_71000764d0(reinterpret_cast<const UnkPoint3f*>(&from), reinterpret_cast<const UnkPoint3f*>(&to),
                              reinterpret_cast<const UnkPoint3f*>(&position), nullptr, nullptr, nullptr) < 400.0f;
        }
        movement->near_path = near_path;
    }

    if (!self->owner->field_0x218 || fn_71010cc3a4(self->owner->field_0x218) != 3)
        return;
    CVector2D from;
    {
        CVector3D owner_position = PositionOf(self->owner);
        fn_710007b430(&from, &owner_position);
    }
    CVector2D to;
    fn_710007b430(&to, &self->target);
    f32 x = to.x - from.x;
    f32 y = to.y - from.y;
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        x *= inverse;
        y *= inverse;
    }
    Vector3 to_target;
    if (TakesNewDirection(self)) {
        to_target = Vector3(x, y, 0.0f);
        self->to_target = to_target;
    } else {
        to_target = self->to_target;
    }

    UnkSinkParams_l6fceb4 params;
    params.nearest.has = false;
    params.vtable = g_unk_7101a2e208 + 2;
    params.field_0x3d = false;
    params.kind = 3;
    params.to_target.value = to_target;
    params.to_target.has = true;
    params.direction.value = self->direction;
    params.direction.has = true;
    params.speed.value = self->speed;
    params.speed.has = true;
    params.nearest.value = self->nearest;
    params.nearest.has = true;
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 1);
}
