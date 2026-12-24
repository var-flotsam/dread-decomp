// CInfesterBallAIComponent's unit: the rolling ball's collision handler. On a polygon edge it picks a
// bounce, a turn or a climb by the edge normal, remembering where each last happened; on a kind-4
// shape it hands over to the death or the end step. Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkPolygonCollection2D;
struct UnkInfesterBallAI_b60;
struct UnkInfesterBallDeathAI_b60;
struct UnkInfesterBallAI_71005d11fc;
struct UnkInfesterBallArg_71005d11fc;

struct UnkInfesterHit_l5d0aec;

// The shape a hit touched; its kind comes from the virtual at +0x18.
struct UnkInfesterShape_l5d0aec;
struct UnkInfesterShapeVtbl_l5d0aec {
    void* pad_0x0[3];
    u32 (*kind)(UnkInfesterShape_l5d0aec* self);
};
struct UnkInfesterPolygons_l5d0aec {
    u8 pad_0x0[1];
};
struct UnkInfesterShape_l5d0aec {
    UnkInfesterShapeVtbl_l5d0aec* vtbl;
    u8 pad_0x8[0xa0];
    UnkInfesterPolygons_l5d0aec polygons;  // 0xa8
};

struct UnkInfesterBody_l5d0aec {
    u8 pad_0x0[0x158];
    UnkInfesterShape_l5d0aec* shape;  // 0x158
};

struct UnkInfesterCollider_l5d0aec {
    u8 pad_0x0[0x10];
    UnkInfesterBody_l5d0aec* body;  // 0x10
};

struct UnkInfesterHit_l5d0aec {
    UnkInfesterCollider_l5d0aec* collider;  // 0x0
    u8 pad_0x8[0x8];
    u32 handle;                          // 0x10
    base::math::CVector3D position;      // 0x14
};

struct UnkInfesterMover_l5d0aec;
struct UnkInfesterMoverVtbl_l5d0aec {
    void* pad_0x0[0x43];
    void (*on_hit)(UnkInfesterMover_l5d0aec* self, UnkInfesterHit_l5d0aec* hit);  // 0x218
};
struct UnkInfesterMover_l5d0aec {
    UnkInfesterMoverVtbl_l5d0aec* vtbl;
    u8 pad_0x8[0x1c08];
    bool field_0x1c10;  // 0x1c10
};

struct UnkInfesterParams_l5d0aec {
    u8 pad_0x0[0x52c];
    s32 max_bounces;  // 0x52c
    s32 max_turns;    // 0x530
};

// A remembered place: whether it is set, and where.
struct UnkInfesterSpot_l5d0aec {
    bool set;
    base::math::CVector2D pos;
};

// The rolling state at +0x146c8.
struct UnkInfesterRoll_l5d0aec {
    UnkInfesterMover_l5d0aec* mover;     // 0x0
    UnkInfesterParams_l5d0aec* params;   // 0x8
    u8 pad_0x10[0x34];
    bool field_0x44;  // 0x44
    u8 pad_0x45[0x4];
    bool field_0x49;  // 0x49
    u8 pad_0x4a[0x1];
    bool field_0x4b;  // 0x4b
    UnkInfesterSpot_l5d0aec spot_0x4c;    // 0x4c
    UnkInfesterSpot_l5d0aec edge_spot;    // 0x58 (set means "not yet reached")
    UnkInfesterSpot_l5d0aec turn_spot;    // 0x64
    UnkInfesterSpot_l5d0aec climb_spot;   // 0x70
    u8 pad_0x7c[0x34];
    base::math::CVector2D dir;  // 0xb0
    s32 bounces;                // 0xb8
    s32 turns;                  // 0xbc
};
static_assert(__builtin_offsetof(UnkInfesterRoll_l5d0aec, spot_0x4c) == 0x4c, "spot");
static_assert(__builtin_offsetof(UnkInfesterRoll_l5d0aec, climb_spot) == 0x70, "spot");
static_assert(__builtin_offsetof(UnkInfesterRoll_l5d0aec, bounces) == 0xb8, "count");

struct UnkInfesterBallAI_l5d0aec {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkInfesterRoll_l5d0aec roll;  // 0x146c8
};

UnkSegment2D fn_710012436c(const UnkPolygonCollection2D* self, u32 handle);
bool fn_71005d13f8(UnkInfesterBallAI_l5d0aec* self, bool* finished);
void fn_71005cfa94(UnkInfesterBallAI_b60* self, bool flag);
void fn_71005d0530(UnkInfesterBallDeathAI_b60* self);
void fn_71005d1048(UnkInfesterBallAI_l5d0aec* self, UnkInfesterHit_l5d0aec* hit);
void fn_71005d11fc(UnkInfesterBallAI_71005d11fc* self, UnkInfesterBallArg_71005d11fc* arg);
void fn_71005d16b8(UnkInfesterBallAI_l5d0aec* self);
void fn_71011065a8(UnkInfesterBallAI_l5d0aec* self, UnkInfesterHit_l5d0aec* hit);

static inline UnkInfesterShape_l5d0aec* ShapeOfKind(const UnkInfesterHit_l5d0aec* hit, u32 kind) {
    UnkInfesterShape_l5d0aec* shape = hit->collider->body->shape;
    return shape->vtbl->kind(shape) == kind ? shape : nullptr;
}

inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a + tolerance >= b && a - tolerance <= b;
}

inline bool IsNear2D(const base::math::CVector2D& a, const base::math::CVector2D& b, f32 tolerance) {
    return IsNear(a.x, b.x, tolerance) && IsNear(a.y, b.y, tolerance);
}

// Whether the hit position, seen in the plane, is within 5 units of the remembered place.
static inline bool IsAt(const UnkInfesterSpot_l5d0aec& spot, const base::math::CVector3D* pos) {
    base::math::CVector2D here;
    fn_710007b430(&here, pos);
    return IsNear2D(spot.pos, here, 5.0f);
}

inline f32 Dot2D(const UnkVec2Result& a, const base::math::CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline void Remember(UnkInfesterSpot_l5d0aec& spot, const base::math::CVector3D* pos) {
    base::math::CVector2D here;
    fn_710007b430(&here, pos);
    spot.pos.x = here.x;
    spot.pos.y = here.y;
}

// 1 when the ball bounced, turned or climbed off the edge.
static inline u32 HitEdge(UnkInfesterBallAI_l5d0aec* self, UnkInfesterHit_l5d0aec* hit,
                           UnkInfesterShape_l5d0aec* shape) {
    UnkInfesterRoll_l5d0aec& roll = self->roll;
    UnkSegment2D edge =
        fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(&shape->polygons), hit->handle);
    bool facing_up = fn_7100125e78(&edge).y > 0.0f || IsNear(fn_7100125e78(&edge).y, 0.0f, 0.01f);
    if (!facing_up)
        return 0;

    const base::math::CVector3D* pos = &hit->position;
    base::math::CVector2D here;
    fn_710007b430(&here, pos);
    if (IsNear2D(roll.edge_spot.pos, here, 5.0f) && !roll.edge_spot.set)
        return 0;
    roll.edge_spot.set = false;
    Remember(roll.edge_spot, pos);

    UnkVec2Result normal = fn_7100125e78(&edge);
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    f32 side = normal.x * m.m[1] + normal.y * m.m[5] + 0.0f * m.m[9];
    f32 along = Dot2D(fn_7100125e78(&edge), roll.dir);
    f32 ahead = Dot2D(fn_7100125e78(&edge), roll.dir);

    // Still at the place last marked, and not allowed to act there again: nothing to do.
    bool moved = roll.spot_0x4c.set && !IsAt(roll.spot_0x4c, pos);
    if (!moved && !roll.field_0x44 && roll.spot_0x4c.set)
        return 0;

    if (IsNear(side, 1.0f, 0.01f) || (side < 1.0f && side > 0.7f)) {
        roll.mover->vtbl->on_hit(roll.mover, hit);
        roll.field_0x4b = true;
        roll.bounces++;
        return 1;
    }

    if (IsNear(along, -1.0f, 0.01f)) {
        if (roll.turn_spot.set && IsAt(roll.turn_spot, pos))
            return 0;
        roll.turn_spot.set = true;
        Remember(roll.turn_spot, pos);
        u32 turned = 0;
        if (roll.turns < roll.params->max_turns) {
            roll.turns++;
            fn_71005d1048(self, hit);
            roll.field_0x49 = true;
            turned = 1;
        }
        roll.bounces++;
        return turned;
    }

    if (roll.climb_spot.set && IsAt(roll.climb_spot, pos))
        return 0;
    roll.climb_spot.set = true;
    Remember(roll.climb_spot, pos);
    if (ahead < 0.0f)
        roll.field_0x49 = true;
    fn_71005d11fc(reinterpret_cast<UnkInfesterBallAI_71005d11fc*>(self),
                  reinterpret_cast<UnkInfesterBallArg_71005d11fc*>(hit));
    roll.bounces++;
    return 1;
}

void fn_71005d0aec(UnkInfesterBallAI_l5d0aec* self, UnkInfesterHit_l5d0aec* hit) {
    UnkInfesterRoll_l5d0aec& roll = self->roll;
    bool bounced;
    if (UnkInfesterShape_l5d0aec* shape = ShapeOfKind(hit, 0x10)) {
        bounced = HitEdge(self, hit, shape) != 0;
    } else if (ShapeOfKind(hit, 4)) {
        bool finished = true;
        if (fn_71005d13f8(self, &finished)) {
            if (finished)
                fn_71005cfa94(reinterpret_cast<UnkInfesterBallAI_b60*>(self), false);
            else
                fn_71005d0530(reinterpret_cast<UnkInfesterBallDeathAI_b60*>(self));
            bounced = false;
        } else {
            roll.mover->vtbl->on_hit(roll.mover, hit);
            roll.field_0x4b = true;
            roll.bounces++;
            bounced = true;
        }
    } else {
        bounced = false;
    }

    fn_71011065a8(self, hit);
    if (roll.field_0x4b)
        roll.mover->field_0x1c10 = true;
    else if (roll.spot_0x4c.set)
        roll.mover->field_0x1c10 = false;
    if (roll.bounces == roll.params->max_bounces)
        fn_71005cfa94(reinterpret_cast<UnkInfesterBallAI_b60*>(self), false);
    else if (bounced)
        fn_71005d16b8(self);
}
