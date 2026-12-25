// CInfesterBallAIComponent's unit (898): probes below the ball along its up axis; on a floor edge like the
// stored one the ball turns, otherwise it keeps the new edge and rolls to the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkInfesterBallAI_l5cfdc0;
void fn_71005cfdc0(UnkInfesterBallAI_l5cfdc0* self, bool turn);
struct UnkInfesterBallAI_ovb0128;
struct UnkInfesterPoint_ovb0128;
void CInfesterBallAIComponent_StartMovingToPoint(UnkInfesterBallAI_ovb0128* self, UnkInfesterPoint_ovb0128* point);

// A reference to a counted object, released when the count drops to zero.
struct UnkBallHitRef_l5cf2e8 {
    base::RefCounted* ptr;

    UnkBallHitRef_l5cf2e8() : ptr(nullptr) {}
    ~UnkBallHitRef_l5cf2e8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkBallHitVec_l5cf2e8 {
    f32 x, y, z;

    UnkBallHitVec_l5cf2e8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkBallHit_l5cf2e8 {
    UnkBallHitRef_l5cf2e8 object;
    UnkBallHitRef_l5cf2e8 field_0x8;
    s32 id;
    UnkBallHitVec_l5cf2e8 point;
    UnkBallHitVec_l5cf2e8 field_0x20;
    UnkBallHitVec_l5cf2e8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkBallHit_l5cf2e8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkBallHit_l5cf2e8) == 0x48, "UnkBallHit_l5cf2e8 layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkBallSegmentQuery_l5cf2e8 {
    void** vtable;
    UnkBallHit_l5cf2e8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkBallSegmentQuery_l5cf2e8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkBallSegmentQuery_l5cf2e8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkBallSegment_l5cf2e8 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkBallSegment_l5cf2e8(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// A point projected onto the plane.
struct UnkBallPoint2D_l5cf2e8 : CVector2D {
    explicit UnkBallPoint2D_l5cf2e8(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The shape that was hit: vf_0x18 gives its kind; kind 0x10 holds polygons at +0xa8.
struct UnkBallShape_l5d013c {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 polygons[0x10];  // 0xa8

    s32 Kind() { return reinterpret_cast<s32 (*)(UnkBallShape_l5d013c*)>(vtable[0x18 / 8])(this); }
};

struct UnkBallEntity_l5d013c {
    u8 pad_0x0[0x158];
    UnkBallShape_l5d013c* shape;
};

struct UnkBallCollider_l5d013c : base::RefCounted {
    u8 pad_0x10_[0x10 - sizeof(base::RefCounted)];
    UnkBallEntity_l5d013c* entity;  // 0x10
};

struct UnkBallOwner_l5d013c {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38
    f32 x;              // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x314];
    f32 field_0x37c;

    CVector3D Pos() const { return CVector3D{x, y, z}; }
};

struct UnkBallAI_l5d013c {
    u8 pad_0x0[0x30];
    UnkBallOwner_l5d013c* owner;  // 0x30
    u8 pad_0x38[0x1470c - 0x38];
    bool field_0x1470c;
    u8 pad_0x1470d[4];
    bool field_0x14711;
    u8 pad_0x14712[0x1a];
    bool field_0x1472c;
    u8 pad_0x1472d[0xb];
    bool field_0x14738;
    u8 pad_0x14739[0xb];
    UnkSegment2D edge;  // 0x14744
    u8 pad_0x14758[0x2c];
    u32 field_0x14784;
};
static_assert(__builtin_offsetof(UnkBallAI_l5d013c, edge) == 0x14744, "layout");
static_assert(__builtin_offsetof(UnkBallAI_l5d013c, field_0x14784) == 0x14784, "layout");

static inline bool Near(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline void TurnBack(UnkBallAI_l5d013c* self) {
    if (self->field_0x1470c)
        self->field_0x1470c = false;
    fn_71005cfdc0(reinterpret_cast<UnkInfesterBallAI_l5cfdc0*>(self), self->field_0x14711);
}

static inline void RollTo(UnkBallAI_l5d013c* self, const UnkSegment2D& edge, UnkBallHit_l5cf2e8& hit) {
    fn_7100125b44(&self->edge, &edge);
    CInfesterBallAIComponent_StartMovingToPoint(reinterpret_cast<UnkInfesterBallAI_ovb0128*>(self),
                                                reinterpret_cast<UnkInfesterPoint_ovb0128*>(&hit));
}

// `v` turned a quarter to the right in the plane.
static inline CVector3D Turned(const UnkBallHitVec_l5cf2e8& v) {
    return CVector3D{v.y, -v.x, 0.0f};
}

// Whether the hit lies on the floor edge the ball already has.
static inline bool SameFloor(UnkBallAI_l5d013c* self, const CVector2D& point, const UnkBallHit_l5cf2e8& hit) {
    UnkVec2Result current = fn_7100125e78(&self->edge);
    UnkBallPoint2D_l5cf2e8 normal(reinterpret_cast<const CVector3D&>(hit.normal));
    return Near(current.x, normal.x, 5.0f) && Near(current.y, normal.y, 5.0f) &&
           Near(self->edge.start.y, point.y, 5.0f);
}

void fn_71005d013c(UnkBallAI_l5d013c* self) {
    CVector2D from = {self->owner->x, self->owner->y};
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->transform));
    CVector2D up = {m.m[1], m.m[5]};
    UnkBallSegment_l5cf2e8 segment(from, from - up * (self->owner->field_0x37c + self->owner->field_0x37c));
    UnkBallSegmentQuery_l5cf2e8 query(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        UnkBallHit_l5cf2e8& hit = query.hit;
        if (static_cast<UnkBallCollider_l5d013c*>(hit.object.ptr)->entity->shape->Kind() == 0x10) {
            UnkBallShape_l5d013c* shape = static_cast<UnkBallCollider_l5d013c*>(hit.object.ptr)->entity->shape;
            UnkSegment2D edge = fn_710012436c(
                reinterpret_cast<const UnkPolygonCollection2D*>(
                    (shape->Kind() == 0x10 ? shape : nullptr)->polygons),
                hit.id);
            UnkVec2Result current = fn_7100125e78(&self->edge);
            UnkVec2Result found = fn_7100125e78(&edge);
            if (Near(current.x, found.x, 5.0f) && Near(current.y, found.y, 5.0f) &&
                Near(self->edge.start.y, edge.start.y, 5.0f))
                TurnBack(self);
            else
                RollTo(self, edge, hit);
        } else {
            UnkBallPoint2D_l5cf2e8 point(reinterpret_cast<const CVector3D&>(hit.point));
            if (SameFloor(self, point, hit)) {
                TurnBack(self);
            } else {
                CVector3D along = Turned(hit.normal);
                UnkSegment2D edge(point, point + UnkBallPoint2D_l5cf2e8(along));
                RollTo(self, edge, hit);
            }
        }
    }
    self->field_0x14784 = 0;
    self->field_0x1472c = false;
    self->field_0x14738 = false;
}
