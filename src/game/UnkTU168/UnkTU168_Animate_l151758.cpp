// Unit 168: moves an animated camera to a time: samples its transform, target, roll and projection curves
// (sorted keys, Hermite between them) and rebuilds its view and projection matrices.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkVec3_197 {
    f32 x, y, z;
};

struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};

UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* a, const UnkVec3_197* b, const UnkVec3_197* c);
UnkMat4f MakePerspectiveFovMatrix(f32 fov, f32 aspect, f32 near_z, f32 far_z);

struct UnkCurveKey_l152c1c {
    f32 time;
    f32 inTangent;
    f32 outTangent;
    f32 value;
};

// The cubic between two keys at `t`.
inline f32 InterpolateKeys(const UnkCurveKey_l152c1c& prev, const UnkCurveKey_l152c1c& next, f32 t) {
    f32 offset = t - prev.time;
    f32 u = offset / (next.time - prev.time);
    f32 um1 = u - 1.0f;
    f32 cubic = u * (u * ((prev.value - next.value) * (u + u - 3.0f)));
    f32 value = prev.value + cubic;
    return offset * um1 * (um1 * prev.outTangent + u * next.inTangent) + value;
}

struct UnkCurve_l151758 {
    u32 count;
    u8 pad_0x4[0xc];
    f32 first_value;            // 0x10: up to the first key, and with fewer than two keys
    UnkCurveKey_l152c1c* keys;  // 0x18

    // Finds the two keys around `t`, which is after the first key and before the last one.
    void EvaluateBetween(u32 last, const UnkCurveKey_l152c1c* last_key, f32 t, f32& out) const {
        const UnkCurveKey_l152c1c* begin = keys;
        const UnkCurveKey_l152c1c* next = last_key;
        const UnkCurveKey_l152c1c* prev = begin;
        u32 hi = last;
        u32 lo = 0;
        while (lo != hi) {
            u32 mid = (lo + hi) / 2;
            const UnkCurveKey_l152c1c* key = &begin[mid];
            if (key->time > t) {
                hi = mid;
                next = key;
            } else {
                lo = mid + 1;
                prev = key;
            }
        }
        out = InterpolateKeys(*prev, *next, t);
    }

    inline void Evaluate(f32 t, f32& out) const {
        f32 first = first_value;
        if (count <= 1) {
            out = first;
            return;
        }
        if (keys[0].time >= t) {
            out = first;
            return;
        }
        u32 last = count - 1;
        const UnkCurveKey_l152c1c* last_key = &keys[last];
        if (last_key->time <= t) {
            out = keys[last].value;
            return;
        }
        EvaluateBetween(last, last_key, t, out);
    }
};

// A curve a component, each optional.
struct UnkCurves3_l151758 {
    UnkCurve_l151758* x;
    UnkCurve_l151758* y;
    UnkCurve_l151758* z;
};

struct UnkTransformCurves_l151758 {
    UnkCurves3_l151758* position;
    UnkCurves3_l151758* angles;
    UnkCurves3_l151758* scale;
};

struct UnkCameraAnimation_l151758 {
    u8 pad_0x0[0xc];
    f32 length;  // 0xc
    u8 pad_0x10[0x48];
    UnkTransformCurves_l151758* transform;  // 0x58
    UnkCurves3_l151758* target;             // 0x60
    UnkCurve_l151758* roll;                 // 0x68
    UnkCurve_l151758* fov;                  // 0x70
    UnkCurve_l151758* aspect;               // 0x78
    UnkCurve_l151758* near_z;               // 0x80
    UnkCurve_l151758* far_z;                // 0x88
};
static_assert(__builtin_offsetof(UnkCameraAnimation_l151758, transform) == 0x58, "layout");

struct UnkAnimatedCamera_l151758 {
    u8 pad_0x0[0x20];
    UnkCameraAnimation_l151758* animation;  // 0x20
    u8 pad_0x28[0x4];
    Matrix44 view;        // 0x2c
    Matrix44 projection;  // 0x6c
    Vector3 position;     // 0xac
    Vector3 angles;       // 0xb8
    Vector3 scale;        // 0xc4
    Vector3 target;       // 0xd0
    f32 roll;             // 0xdc
    f32 fov;              // 0xe0
    f32 aspect;           // 0xe4
    f32 near_z;           // 0xe8
    f32 far_z;            // 0xec
    bool has_target;      // 0xf0: looks at the target instead of taking the angles
};
static_assert(__builtin_offsetof(UnkAnimatedCamera_l151758, has_target) == 0xf0, "layout");

// Samples a curve when there is one.
static inline void Sample(const UnkCurve_l151758* curve, f32 t, f32& out) {
    if (curve)
        curve->Evaluate(t, out);
}

static inline const UnkVec3_197* AsVec3(const Vector3& v) { return reinterpret_cast<const UnkVec3_197*>(&v); }
static inline const Matrix44& AsMatrix(const UnkMatrix44_197& m) { return reinterpret_cast<const Matrix44&>(m); }
static inline const Matrix44& AsMatrix(const UnkMat4f& m) { return reinterpret_cast<const Matrix44&>(m); }

struct UnkSampled_71001b46ec;

void fn_7100151758(UnkSampled_71001b46ec* object, f32 time) {
    UnkAnimatedCamera_l151758* self = reinterpret_cast<UnkAnimatedCamera_l151758*>(object);
    f32 t = self->animation->length > time ? time : self->animation->length;

    UnkTransformCurves_l151758* transform = self->animation->transform;
    if (transform) {
        if (UnkCurves3_l151758* position = transform->position) {
            Sample(position->x, t, self->position.x);
            Sample(position->y, t, self->position.y);
            Sample(position->z, t, self->position.z);
        }
    }

    if (self->has_target) {
        if (UnkCurves3_l151758* target = self->animation->target) {
            Sample(target->x, t, self->target.x);
            Sample(target->y, t, self->target.y);
            Sample(target->z, t, self->target.z);
        }
        CopyMatrix(&self->view, AsMatrix(fn_71000797b4(AsVec3(self->position), AsVec3(self->target),
                                                       AsVec3(Vector3(0.0f, 1.0f, 0.0f)))));
    } else if (transform) {
        if (UnkCurves3_l151758* angles = transform->angles) {
            Sample(angles->x, t, self->angles.x);
            Sample(angles->y, t, self->angles.y);
            Sample(angles->z, t, self->angles.z);
        }
        if (UnkCurves3_l151758* scale = transform->scale) {
            Sample(scale->x, t, self->scale.x);
            Sample(scale->y, t, self->scale.y);
            Sample(scale->z, t, self->scale.z);
        }
        CopyMatrix(&self->view, fn_71000791a8(self->position, self->angles, self->scale));
    }

    if (UnkCurve_l151758* roll = self->animation->roll) {
        roll->Evaluate(t, self->roll);
        if (self->roll != 0.0f) {
            // Turns the view around its own z axis.
            UnkVec3_197 axis = *reinterpret_cast<const UnkVec3_197*>(&self->view.m[8]);
            Matrix44 rotation = fn_710007966c(&axis, self->roll);
            CopyMatrix(&self->view, fn_71000127c8(self->view, rotation));
        }
    }

    Sample(self->animation->fov, t, self->fov);
    Sample(self->animation->aspect, t, self->aspect);
    Sample(self->animation->near_z, t, self->near_z);
    Sample(self->animation->far_z, t, self->far_z);
    CopyMatrix(&self->projection,
               AsMatrix(MakePerspectiveFovMatrix(self->fov, self->aspect, self->near_z, self->far_z)));
}
