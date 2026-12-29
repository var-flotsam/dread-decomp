// Unit 1428 of tools/tu_map.py: adds to the velocity a direction, turned by the side of the contact, times a speed
// eased between two limits over time; near the higher end of some polygons' edges the push takes the sign of the
// touched actor's third axis.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCharClassCollision_ovb0107.h"
#include "game/UnkTU109.h"
#include "game/UnkTU53.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkActor_l944ca0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x240 - 0x78];
    ReflectedObject* ai;  // 0x240
};

struct UnkCollisionComponent_l944ca0 : ReflectedObject {
    u8 pad_0x8[0x10 - 0x8];
    UnkCharClassCollision_ovb0107* char_class;  // 0x10
    u8 pad_0x18[0x30 - 0x18];
    UnkActor_l944ca0* actor;  // 0x30
};

struct UnkContactShape_l944ca0 {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    u8 polygons[0x10];  // 0xa8

    s32 vf_0x18() { return reinterpret_cast<s32 (*)(UnkContactShape_l944ca0*)>(vtable[0x18 / 8])(this); }
};

struct UnkCollider_l944ca0 {
    u8 pad_0x0[0x10];
    UnkCollisionComponent_l944ca0* component;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkContactShape_l944ca0* shape;  // 0x158
};

struct UnkContactObject_l944ca0 {
    u8 pad_0x0[0x10];
    UnkCollider_l944ca0* collider;  // 0x10
};

struct UnkContact_l944ca0 {
    UnkContactObject_l944ca0* object;
    u8 pad_0x8[0x8];
    u32 edge;  // 0x10
    CVector3D point;  // 0x14
    u8 pad_0x20[0x2c - 0x20];
    f32 side;  // 0x2c

    UnkCollider_l944ca0* Collider() const { return object ? object->collider : nullptr; }
};

struct UnkCurve_l944ca0 {
    u8 pad_0x0[0x10];
    const char* text;  // 0x10
    u8 pad_0x18[0x44 - 0x18];
    u32 field_0x44;  // 0x44
};

struct UnkPushConfig_l944ca0 {
    u8 pad_0x0[0xa8];
    UnkCurve_l944ca0* curve;  // 0xa8
    f32 duration;  // 0xb0
    f32 min;  // 0xb4
    f32 max;  // 0xb8
};

struct UnkBallMovement_l944ca0 {
    u8 pad_0x0[0x128];
    UnkContact_l944ca0 contact;  // 0x128
    u8 pad_0x158[0x1d8 - 0x158];
    CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x2280 - 0x1e4];
    UnkPushConfig_l944ca0* config;  // 0x2280
    u8 pad_0x2288[0x2654 - 0x2288];
    f32 time;  // 0x2654
};
static_assert(__builtin_offsetof(UnkBallMovement_l944ca0, time) == 0x2654, "UnkBallMovement_l944ca0 layout");

template <const CClass* (*GetClass)()>
static inline bool IsA(const ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), GetClass());
}

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline f32 Saturate(f32 v) {
    if (v <= 0.0f)
        return 0.0f;
    if (v >= 1.0f)
        return 1.0f;
    return v;
}

static inline f32 Evaluate(UnkPushConfig_l944ca0* config, f32 t) {
    ++config->curve->field_0x44;
    const char* text = config->curve->text;
    return fn_7100076020(t, text ? text : g_empty_text);
}

static inline bool IsNear(f32 a, f32 b) {
    const f32 eps = 0.001f;
    return a - eps <= b && a + eps >= b;
}

inline bool IsNear_l944ca0(const CVector2D& a, const CVector2D& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

static inline CVector3D Translation(const base::math::Matrix44& m) {
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

static inline void To2D(CVector2D* out, const CVector3D& v) {
    fn_710007b430(out, &v);
}

static inline UnkSegment2D Moved(const UnkSegment2D& segment, const CVector2D& offset) {
    UnkSegment2D result;
    result.start.x = offset.x + segment.start.x;
    result.start.y = offset.y + segment.start.y;
    result.end.x = offset.x + segment.end.x;
    result.end.y = offset.y + segment.end.y;
    return result;
}

static inline CVector3D Scaled(const CVector3D& v, f32 s) {
    return CVector3D{v.x * s, v.y * s, v.z * s};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100944ca0(UnkBallMovement_l944ca0* self, const CVector3D* dir, f32 dt) {
    f32 progress = Evaluate(self->config, self->time / self->config->duration);
    f32 min = self->config->min;
    f32 max = self->config->max;
    f32 eased = Saturate(progress);
    s32 side = Sign(self->contact.side);
    f32 speed = min + eased * (max - min);
    CVector3D push = *dir;
    push = Scaled(push, side);

    if (UnkCollider_l944ca0* collider = self->contact.Collider()) {
        UnkCollisionComponent_l944ca0* component = collider->component;
        if (component && IsA<fn_710085fc44>(component)) {
            UnkCharClassCollision_ovb0107* char_class = component->char_class;
            if (char_class && IsA<fn_710079a218>(char_class)) {
                UnkActor_l944ca0* actor = component->actor;
                if (actor && ((actor->ai && IsA<fn_710053b934>(actor->ai)) ||
                              char_class->bForceSlopeDirectionOnFloorHit)) {
                    UnkContactShape_l944ca0* shape = self->contact.object->collider->shape;
                    if (shape && shape->vf_0x18() == 0x10) {
                        CVector2D point;
                        To2D(&point, self->contact.point);
                        UnkSegment2D edge = fn_710012436c(
                            reinterpret_cast<const UnkPolygonCollection2D*>(shape->polygons), self->contact.edge);
                        CVector2D offset;
                        To2D(&offset,
                             Translation(fn_7100d36a2c(reinterpret_cast<UnkShape*>(self->contact.Collider()))));
                        edge = Moved(edge, offset);
                        if (edge.start.y > edge.end.y ? IsNear_l944ca0(edge.start, point) : IsNear_l944ca0(edge.end, point))
                            push.x = fabsf(push.x) * Sign(fn_710002614c(&actor->transform).m[2]);
                    }
                }
            }
        }
    }

    CVector3D step = Scaled(push, dt);
    self->velocity.x += speed * step.x;
    self->velocity.y += speed * step.y;
    self->velocity.z += speed * step.z;
}
