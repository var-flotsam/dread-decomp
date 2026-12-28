// Unit 1442: works out what the walker needs to know of the polygon edge it is on: the corner it is measured
// from, the edge's normal and direction, and at both ends what kind of joint leads on to the next edge and how
// far before it the walker has to stop. `keep_place` moves the walker's place along by the stop's length.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU1442.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkPolygonVertex_l96e728 {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon2D_l96e728 {
    UnkPolygonVertex_l96e728* vertices;
    u32 count;
    u8 unk_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - (!closed & (count != 0)); }
    // Edge `i`: from its vertex to the next one, wrapping to the first.
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(vertices[i].pos, (i + 1 == count ? vertices : &vertices[i + 1])->pos);
    }
};

UnkSegment2D fn_710096e728(const UnkPolygon2D_l96e728* polygon, u32 i, bool forward);

// Whether an edge comes after edge `i` of the polygon, or before it when not `forward`.
static inline bool HasNextEdge_l96dfb8(const UnkPolygon2D_l96e728& polygon, u32 i, bool forward) {
    bool closed = polygon.closed;
    if (forward)
        return closed || i < polygon.EdgeCount() - 1;
    return i != 0 || closed;
}

struct UnkMovement_l96dfb8 {
    void** vtable;

    Vector3 GetFacing() { return reinterpret_cast<Vector3 (*)(UnkMovement_l96dfb8*)>(vtable[0x370 / 8])(this); }
};

struct UnkTuning_l96dfb8 {
    u8 pad_0x0[0xf4];
    f32 corner_radius;  // 0xf4
};

struct UnkAI_l96dfb8 {
    void** vtable;
    u8 pad_0x8[0x60];
    UnkPolygon2D_l96e728 polygon;  // 0x68
    u8 pad_0x98[0x1578];
    UnkTuning_l96dfb8* tuning;  // 0x1610

    void vf_0x5d0() { reinterpret_cast<void (*)(UnkAI_l96dfb8*)>(vtable[0x5d0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkAI_l96dfb8, tuning) == 0x1610, "UnkAI_l96dfb8 layout");

struct UnkOwner_l96dfb8 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1ac];
    UnkAI_l96dfb8* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkOwner_l96dfb8, ai) == 0x240, "UnkOwner_l96dfb8 layout");

struct UnkConfig_l96dfb8 {
    u8 pad_0x0[0x1b1];
    bool field_0x1b1;
};

// What is at an end of the edge.
enum UnkJoint_l96dfb8 {
    Joint_Turn = 1,
    Joint_Inner = 2,
    Joint_Straight = 3,
    Joint_End = 4,
};

static inline bool IsNear_l96dfb8(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

static inline void CopyWords_l96dfb8(CVector2D& to, const CVector2D& from) {
    reinterpret_cast<a_u32*>(&to)[0] = reinterpret_cast<const a_u32*>(&from)[0];
    reinterpret_cast<a_u32*>(&to)[1] = reinterpret_cast<const a_u32*>(&from)[1];
}

// The joint between an edge leading in `direction` and the next edge, by that edge's normal.
static inline u32 GetJoint_l96dfb8(const CVector2D& direction, const CVector2D& normal) {
    f32 dot = normal.x * direction.x + normal.y * direction.y;
    if (fabsf(dot) <= 0.001f)
        return Joint_Straight;
    return dot > 0.0f ? Joint_Turn : Joint_Inner;
}

struct UnkWalker_l96dfb8 {
    u8 pad_0x0[0x30];
    UnkOwner_l96dfb8* owner;
    UnkMovement_l96dfb8* movement;
    UnkConfig_l96dfb8* config;
    u8 pad_0x48[0x41];
    bool reversed;  // 0x89
    u8 pad_0x8a[2];
    CVector2D position;  // 0x8c
    u32 start_joint;     // 0x94
    u32 end_joint;
    u32 edge;  // 0x9c
    u8 pad_0xa0[0x10];
    f32 min_angle;  // 0xb0
    f32 max_angle;  // 0xb4
    u8 segment[0x14];   // 0xb8: the edge (UnkSegment2D without its last word), and those on either side
    u8 previous[0x14];  // 0xcc
    u8 next[0x14];      // 0xe0
    CVector2D direction;     // 0xf4
    CVector2D normal;        // 0xfc
    CVector2D start_normal;  // 0x104: of the edges on either side
    CVector2D end_normal;    // 0x10c
    CVector2D corner;        // 0x114
    f32 start_margin;        // 0x11c
    f32 end_margin;          // 0x120
    bool backward;           // 0x124
    f32 behind;              // 0x128
    f32 ahead;               // 0x12c

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(segment); }
    UnkSegment2D* Previous() { return reinterpret_cast<UnkSegment2D*>(previous); }
    UnkSegment2D* Next() { return reinterpret_cast<UnkSegment2D*>(next); }
    void SetPrevious(const UnkSegment2D& edge) { fn_7100125b44(Previous(), &edge); }
    void SetNext(const UnkSegment2D& edge) { fn_7100125b44(Next(), &edge); }
};
static_assert(__builtin_offsetof(UnkWalker_l96dfb8, direction) == 0xf4, "UnkWalker_l96dfb8 layout");
static_assert(__builtin_offsetof(UnkWalker_l96dfb8, ahead) == 0x12c, "UnkWalker_l96dfb8 layout");

// The edge's normal, or for an edge without length the actor's up axis.
static inline CVector2D* GetEdgeNormal_l96dfb8(UnkWalker_l96dfb8* self, CVector2D* result) {
    if (IsNear_l96dfb8(fn_7100125fbc(self->Segment()), 0.0f)) {
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        Vector3 up(m.m[1], m.m[5], m.m[9]);
        fn_710007b430(result, reinterpret_cast<const CVector3D*>(&up));
    } else {
        new (result) UnkVec2Result(fn_7100125e78(self->Segment()));
    }
    return result;
}

// Turns the direction along the edge the way the movement faces.
static inline void UpdateDirection_l96dfb8(UnkWalker_l96dfb8* self) {
    CVector2D facing_2d;
    Vector3 facing = self->movement->GetFacing();
    f32 x = self->normal.x;
    self->direction.x = self->normal.y;
    self->direction.y = -x;
    fn_710007b430(&facing_2d, reinterpret_cast<const CVector3D*>(&facing));
    f32 dot = self->direction.x * facing_2d.x + self->direction.y * facing_2d.y;
    if (dot < -0.001f) {
        self->direction.x = -self->direction.x;
        self->direction.y = -self->direction.y;
    } else if (dot < 0.001f && dot > -0.001f && !self->reversed) {
        self->direction.x = -self->direction.x;
        self->direction.y = -self->direction.y;
    }
}

// The joint at the edge's start; the edge before it and that one's normal are kept.
static inline u32 UpdateStart_l96dfb8(UnkWalker_l96dfb8* self, const UnkPolygon2D_l96e728& polygon) {
    if (!HasNextEdge_l96dfb8(polygon, self->edge, self->reversed))
        return Joint_End;
    self->SetPrevious(fn_710096e728(&polygon, self->edge, self->reversed));
    UnkVec2Result normal = fn_7100125e78(self->Previous());
    CopyWords_l96dfb8(self->start_normal, reinterpret_cast<const CVector2D&>(normal));
    return GetJoint_l96dfb8(self->direction, self->start_normal);
}

// How far from a corner the walker stops when the edges meet at it with the angles `a` and `b`.
static inline f32 GetMargin_l96dfb8(const UnkWalker_l96dfb8* self, f32 radius, f32 a, f32 b) {
    return self->config->field_0x1b1 ? 0.0f : radius * fabsf(tanf(fabsf(a - b) * 0.5f));
}

void fn_710096dfb8(char* object, bool keep_place) {
    UnkWalker_l96dfb8* self = reinterpret_cast<UnkWalker_l96dfb8*>(object);
    UnkAI_l96dfb8* ai = self->owner->ai;
    if (ai->polygon.EdgeCount() == 0)
        return;

    self->start_margin = 0.0f;
    self->end_margin = 0.0f;
    self->min_angle = 0.0f;
    self->max_angle = 0.0f;
    CopyWords_l96dfb8(self->corner, self->reversed ? self->Segment()->start : self->Segment()->end);
    {
        CVector2D normal;
        CopyWords_l96dfb8(self->normal, *GetEdgeNormal_l96dfb8(self, &normal));
    }
    UpdateDirection_l96dfb8(self);

    const UnkPolygon2D_l96e728& polygon = ai->polygon;
    if (self->start_joint == Joint_Turn || self->start_joint == Joint_Inner) {
        fn_710096cdec(object, false);
        if (UnkAI_l96dfb8* current = self->owner->ai)
            current->vf_0x5d0();
    }

    self->start_joint = UpdateStart_l96dfb8(self, polygon);

    f32 radius = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->movement));
    f32 corner_radius = self->owner->ai->tuning->corner_radius;
    radius = corner_radius > 0.0f ? corner_radius : radius;
    if (self->start_joint == Joint_Inner) {
        f32 angle = atan2f(self->normal.y, self->normal.x);
        f32 previous = atan2f(self->start_normal.y, self->start_normal.x);
        self->start_margin = GetMargin_l96dfb8(self, radius, angle, previous);
        if (keep_place && self->backward) {
            self->behind += self->start_margin;
            self->ahead -= self->start_margin;
        }
    }

    if (HasNextEdge_l96dfb8(polygon, self->edge, !self->reversed)) {
        self->SetNext(fn_710096e728(&polygon, self->edge, !self->reversed));
        UnkVec2Result normal = fn_7100125e78(self->Next());
        CopyWords_l96dfb8(self->end_normal, reinterpret_cast<const CVector2D&>(normal));
        CVector2D back = {-self->direction.x, -self->direction.y};
        self->end_joint = GetJoint_l96dfb8(back, self->end_normal);
    } else {
        self->end_joint = Joint_End;
    }
    if (self->end_joint == Joint_Inner) {
        f32 next = atan2f(self->end_normal.y, self->end_normal.x);
        f32 angle = atan2f(self->normal.y, self->normal.x);
        self->end_margin = GetMargin_l96dfb8(self, radius, next, angle);
        if (keep_place && !self->backward && !self->config->field_0x1b1) {
            self->ahead += self->end_margin;
            self->behind -= self->end_margin;
        }
    }
}
