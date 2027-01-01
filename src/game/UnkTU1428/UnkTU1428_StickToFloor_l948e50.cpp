// build-flags: debug-info
// CMorphBallMovement's unit: keeps the ball on what it stands on while that moves: on the edges of a moving
// platform, on a round collider, or on the nearest corner of a box; it is placed one radius off and its floor
// contact is kept up to date.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharacterMovement.h"
#include "game/UnkBox2D.h"
#include "game/UnkTU1428.h"
#include "game/logic/collision/CCollider.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A counted reference released through the object's virtual 0x10.
struct UnkFloorRef_l948e50 {
    base::RefCounted* ptr;

    UnkFloorRef_l948e50() : ptr(nullptr) {}
    ~UnkFloorRef_l948e50() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A vector copied component by component.
struct UnkFloorVec_l948e50 {
    f32 x, y, z;

    UnkFloorVec_l948e50() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkFloorVec_l948e50(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkFloorVec_l948e50(const UnkFloorVec_l948e50& o) : x(o.x), y(o.y), z(o.z) {}
    UnkFloorVec_l948e50& operator=(const UnkFloorVec_l948e50& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }

    // Scales it to about unit length (kept finite at zero).
    void Normalize() {
        f32 inv = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
        x = x * inv;
        y = inv * y;
        z = inv * z;
    }
};

inline UnkFloorVec_l948e50 operator+(const UnkFloorVec_l948e50& a, const UnkFloorVec_l948e50& b) {
    return UnkFloorVec_l948e50(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline UnkFloorVec_l948e50 operator-(const UnkFloorVec_l948e50& a, const UnkFloorVec_l948e50& b) {
    return UnkFloorVec_l948e50(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline UnkFloorVec_l948e50 operator-(const UnkFloorVec_l948e50& v) {
    return UnkFloorVec_l948e50(-v.x, -v.y, -v.z);
}
inline UnkFloorVec_l948e50 operator*(const UnkFloorVec_l948e50& v, f32 s) {
    return UnkFloorVec_l948e50(v.x * s, v.y * s, v.z * s);
}
inline UnkFloorVec_l948e50 operator*(f32 s, const UnkFloorVec_l948e50& v) {
    return UnkFloorVec_l948e50(s * v.x, s * v.y, s * v.z);
}

// What scales `v` to about unit length (kept finite at zero).
inline f32 InvLengthEps(const UnkFloorVec_l948e50& v) {
    return 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
}

// Where a hit touches: the point, the direction into the surface, its normal and the flags of what is set.
struct UnkFloorContact_l948e50 {
    UnkFloorVec_l948e50 point;
    UnkFloorVec_l948e50 into;  // 0xc
    UnkFloorVec_l948e50 normal;  // 0x18
    u32 field_0x24;
    u32 flags;  // 0x28

    UnkFloorContact_l948e50(const UnkFloorContact_l948e50& o)
        : point(o.point), into(o.into), normal(o.normal), field_0x24(o.field_0x24), flags(o.flags) {}
    UnkFloorContact_l948e50& operator=(const UnkFloorContact_l948e50& o) {
        point = o.point;
        into = o.into;
        normal = o.normal;
        field_0x24 = o.field_0x24;
        flags = o.flags;
        return *this;
    }

    // The squared distance from the point, flattened, to `other`.
    f32 DistanceSqTo(const CVector2D& other) const {
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&point));
        return LengthSq(other - flat);
    }
    void SetPoint(const UnkFloorVec_l948e50& p) {
        point = p;
        flags |= 8;
    }
    void SetInto(const UnkFloorVec_l948e50& direction) {
        into = direction;
        flags |= 0x20;
    }
};

// A collision hit (0x48 bytes).
struct UnkFloorHit_l948e50 {
    UnkFloorRef_l948e50 object;
    UnkFloorRef_l948e50 field_0x8;
    s32 id;                           // 0x10
    f32 values[12];                   // 0x14

    UnkFloorHit_l948e50() : id(-1), values() {}

    const UnkFloorVec_l948e50& Point() const { return *reinterpret_cast<const UnkFloorVec_l948e50*>(values); }
};
static_assert(sizeof(UnkFloorHit_l948e50) == 0x48, "UnkFloorHit_l948e50 layout");

// A shape: slot 0x18 gives its kind. A circle (kind 2) has its radius at 0xa8, a box (kind 4) its corners.
struct UnkFloorShape_l948e50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    u8 pad_0x8[0xa8 - 0x8];
};
struct UnkFloorCircle_l948e50 : UnkFloorShape_l948e50 {
    f32 radius;  // 0xa8
};
struct UnkFloorBox_l948e50 : UnkFloorShape_l948e50 {
    UnkBox2D bounds;  // 0xa8
};

struct UnkFloorCollider_l948e50 {
    u8 pad_0x0[0x158];
    UnkFloorShape_l948e50* shape;  // 0x158

    UnkFloorCircle_l948e50* Circle() const {
        UnkFloorShape_l948e50* s = shape;
        return s->GetKind() == 2 ? static_cast<UnkFloorCircle_l948e50*>(s) : nullptr;
    }
    UnkFloorBox_l948e50* Box() const {
        UnkFloorShape_l948e50* s = shape;
        return s->GetKind() == 4 ? static_cast<UnkFloorBox_l948e50*>(s) : nullptr;
    }
};

struct UnkFloorHandle_l948e50 {
    void** vtable;
    s32 ref_count;
    UnkFloorCollider_l948e50* collider;  // 0x10
};

// The movement's floor hit: the object's handle, its index and the contact.
struct UnkFloor_l948e50 {
    UnkFloorHandle_l948e50* object;
    void* field_0x8;
    s32 id;                           // 0x10
    UnkFloorContact_l948e50 contact;  // 0x14
    u32 field_0x40;

    // What it stands on.
    UnkShape* Shape() const { return reinterpret_cast<UnkShape*>(object ? object->collider : nullptr); }
};

struct UnkFloorActor_l948e50 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x3b0 - 0x68];
    bool moved;  // 0x3b0

    UnkFloorVec_l948e50 Position() const { return UnkFloorVec_l948e50(x, y, z); }

    void SetPosition(const UnkFloorVec_l948e50& position) {
        x = position.x;
        y = position.y;
        z = position.z;
        moved = true;
    }
};

struct UnkFloorConfig_l948e50 {
    u8 pad_0x0[0x98];
    f32 max_dot;  // 0x98
};

struct UnkFloorPlatform_l948e50 {
    u8 pad_0x0[0x28];
    f32 z;  // 0x28
};

struct UnkFloorEdge_l948e50 {
    CVector2D start;
    CVector2D end;
    f32 length;

    const UnkSegment2D* Segment() const { return reinterpret_cast<const UnkSegment2D*>(this); }
};

struct UnkFloorMovement_l948e50 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkFloorActor_l948e50* actor;  // 0x30
    u8 pad_0x38[0x128 - 0x38];
    UnkFloor_l948e50 floor;           // 0x128
    u8 pad_0x170[8];
    UnkFloor_l948e50 previous_floor;  // 0x178
    u8 pad_0x1c0[0x3d0 - 0x1c0];
    u32 probe_mask;  // 0x3d0
    u8 pad_0x3d4[0x2280 - 0x3d4];
    UnkFloorConfig_l948e50* config;  // 0x2280
    s32 mode;                        // 0x2288
    u8 pad_0x228c[0x2430 - 0x228c];
    UnkFloorPlatform_l948e50* platform;  // 0x2430
    u8 pad_0x2438[8];
    UnkFloorEdge_l948e50 floor_edge;  // 0x2440
    UnkFloorEdge_l948e50 wall_edge;   // 0x2454
    u8 pad_0x2468[0x2538 - 0x2468];
    bool landed;  // 0x2538
    u8 pad_0x2539[0x2541 - 0x2539];
    bool on_floor;  // 0x2541

    UnkFloorCollider_l948e50* Collider() {
        return reinterpret_cast<UnkFloorCollider_l948e50* (*)(UnkFloorMovement_l948e50*)>(vtable[0x2a8 / 8])(this);
    }
    void SetHit(UnkFloorHit_l948e50* hit) {
        reinterpret_cast<void (*)(UnkFloorMovement_l948e50*, UnkFloorHit_l948e50*)>(vtable[0x218 / 8])(this, hit);
    }
    // Looks for the floor along `into` with the ball's collider, from where the actor is.
    bool ProbeFloor(UnkFloorCollider_l948e50* collider, UnkFloorHit_l948e50* hit,
                    const UnkFloorVec_l948e50& into) const {
        u32 mask = probe_mask;
        UnkFloorVec_l948e50 from = actor->Position();
        return fn_7100977e50(reinterpret_cast<UnkCharacterMovement*>(collider), config->max_dot, 20.0f, FLT_MAX, 40.0f,
                             mask, reinterpret_cast<const CVector3D*>(&from), nullptr,
                             reinterpret_cast<UnkCollisionHit*>(hit), reinterpret_cast<const CVector3D*>(&into));
    }
    // What both edges end in when the ball is not within its radius and 30 units.
    void Helper_l948e50() {
        if (mode == 1) {
            if (landed)
                landed = false;
        } else {
            fn_710093efdc(reinterpret_cast<UnkBallMode_l93efdc*>(this), 1, 0, 0);
        }
    }
    // Takes the contact and the object's part for the floor hit, and copies them into the previous one.
    void SetFloor(UnkFloorContact_l948e50 contact, s32 id) {
        floor.id = id;
        floor.contact = contact;
        previous_floor.id = floor.id;
        previous_floor.contact = floor.contact;
    }
    // The same, for a part that is known.
    void SetContact(UnkFloorContact_l948e50 contact, s32 id) {
        contact.flags |= 1;
        SetFloor(contact, id);
    }
};
static_assert(__builtin_offsetof(UnkFloorMovement_l948e50, previous_floor) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkFloorMovement_l948e50, wall_edge) == 0x2454, "layout");
static_assert(__builtin_offsetof(UnkFloorMovement_l948e50, on_floor) == 0x2541, "layout");

inline f32 Square_l948e50(f32 v) {
    return v * v;
}

// The squared distance between two points.
inline f32 DistanceSq_l948e50(const CVector2D& a, const CVector2D& b) {
    return LengthSq(a - b);
}
inline UnkFloorVec_l948e50 Translation_l948e50(const base::math::Matrix44& m) {
    return UnkFloorVec_l948e50(m.m[3], m.m[7], m.m[11]);
}

void fn_7100948e50(UnkFloorMovement_l948e50* self) {
    if (!self->floor.object || !self->floor.object->collider)
        return;
    UnkFloorCircle_l948e50* ball = self->Collider()->Circle();
    if (!ball)
        return;

    const bool on_platform = self->platform != nullptr;
    self->on_floor = false;
    if (on_platform) {
        CVector2D pos = {self->actor->x, self->actor->y};
        CVector2D closest = {0.0f, 0.0f};
        if (fn_7100126018(self->floor_edge.Segment(), &pos, &closest, 0.0f)) {
            // Within the ball's radius and 30 units.
            if (LengthSq(pos - closest) < Square_l948e50(ball->radius + 30.0f)) {
                UnkVec2Result side = fn_7100125e78(self->floor_edge.Segment());
                UnkFloorVec_l948e50 out(side.x, side.y, 0.0f);
                UnkFloorVec_l948e50 point(closest.x, closest.y,
                                          Translation_l948e50(fn_7100d36a2c(self->floor.Shape())).z +
                                              self->platform->z);
                self->actor->SetPosition(point + out * ball->radius);
                return;
            }
            self->Helper_l948e50();
            return;
        } else if (fn_7100126018(self->wall_edge.Segment(), &pos, &closest, 0.0f)) {
            // Within the ball's radius and 30 units.
            if (LengthSq(pos - closest) < Square_l948e50(ball->radius + 30.0f)) {
                UnkVec2Result side = fn_7100125e78(self->wall_edge.Segment());
                UnkFloorVec_l948e50 out(side.x, side.y, 0.0f);
                UnkFloorVec_l948e50 point(closest.x, closest.y,
                                          Translation_l948e50(fn_7100d36a2c(self->floor.Shape())).z +
                                              self->platform->z);
                self->actor->SetPosition(point + out * ball->radius);

                UnkFloorContact_l948e50 contact = self->floor.contact;
                UnkVec2Result normal = fn_7100125e78(self->wall_edge.Segment());
                contact.SetInto(UnkFloorVec_l948e50(-normal.x, -normal.y, 0.0f));
                self->SetContact(contact, self->floor.id);
                return;
            }
            self->Helper_l948e50();
            return;
        } else {
            // Off both edges: the nearer end of the first.
            UnkFloorContact_l948e50 contact = self->floor.contact;
            const CVector2D& nearest =
                contact.DistanceSqTo(self->floor_edge.start) < contact.DistanceSqTo(self->floor_edge.end)
                    ? self->floor_edge.start
                    : self->floor_edge.end;
            contact.SetPoint(UnkFloorVec_l948e50(nearest.x, nearest.y, 0.0f));
            UnkFloorVec_l948e50 out =
                UnkFloorVec_l948e50(self->actor->x, self->actor->y, 0.0f) - contact.point;
            f32 inv = InvLengthEps(out);
            contact.SetInto(-out * inv);
            self->SetContact(contact, self->floor.id);

            out.x *= inv;
            out.y *= inv;
            out.z *= inv;
            UnkFloorVec_l948e50 position = out * ball->radius + contact.point;
            position.z = Translation_l948e50(fn_7100d36a2c(self->floor.Shape())).z + self->platform->z;
            self->actor->SetPosition(position);
            self->on_floor = true;
            return;
        }
    }

    UnkFloorHit_l948e50 hit;
    UnkFloorVec_l948e50 into = self->floor.contact.into;
    CVector2D pos;
    {
        UnkFloorVec_l948e50 position = self->actor->Position();
        fn_710007b430(&pos, reinterpret_cast<const CVector3D*>(&position));
    }
    CVector2D center;
    {
        UnkFloorVec_l948e50 origin = Translation_l948e50(fn_7100d36a2c(self->floor.Shape()));
        fn_710007b430(&center, reinterpret_cast<const CVector3D*>(&origin));
    }
    if (UnkFloorCircle_l948e50* circle = self->floor.object->collider->Circle()) {
        UnkFloorVec_l948e50 origin = Translation_l948e50(fn_7100d36a2c(self->floor.Shape()));
        into = self->actor->Position() - origin;
        into.Normalize();
        self->actor->SetPosition(origin + into * (ball->radius + circle->radius));
        self->on_floor = true;
        return;
    }
    UnkFloorBox_l948e50* box = self->floor.object->collider->Box();
    f32 bottom = 0.0f;
    f32 left = 0.0f;
    f32 top = 0.0f;
    f32 right = 0.0f;
    if (box) {
        CVector2D low = {box->bounds.x0, box->bounds.y0};
        bottom = low.y + center.y;
        left = low.x + center.x;
        CVector2D high = {box->bounds.x1, box->bounds.y1};
        top = center.y + high.y;
        right = center.x + high.x;
    }
    if (self->ProbeFloor(self->Collider(), &hit, into) &&
        (!box || (pos.x >= left && pos.x <= right) || (pos.y >= bottom && pos.y <= top))) {
        self->actor->SetPosition(hit.Point() - ball->radius * into);
        self->SetHit(&hit);
        return;
    }
    if (!box)
        return;

    // Past the box's sides: around its nearest corner.
    self->on_floor = true;
    CVector2D nearest = {0.0f, 0.0f};
    f32 best = FLT_MAX;
    for (s32 i = 0; i < 4; i++) {
        UnkVec2Result corner = box->bounds.Corner(i);
        const CVector2D p = center + reinterpret_cast<const CVector2D&>(corner);
        f32 distance = DistanceSq_l948e50(pos, p);
        if (distance < best) {
            nearest = p;
            best = distance;
        }
    }
    CVector2D out = pos - nearest;
    Normalize(out);
    UnkFloorActor_l948e50* actor = self->actor;
    CVector2D target = out * ball->radius + nearest;
    actor->SetPosition(UnkFloorVec_l948e50(target.x, target.y, Translation_l948e50(fn_7100d36a2c(self->floor.Shape())).z));

    UnkFloorContact_l948e50 contact = self->floor.contact;
    contact.SetPoint(UnkFloorVec_l948e50(nearest.x, nearest.y, 0.0f));
    contact.SetInto(UnkFloorVec_l948e50(-out.x, -out.y, 0.0f));
    self->SetFloor(contact, -1);
}
