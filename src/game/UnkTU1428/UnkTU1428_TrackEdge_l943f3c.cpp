// CMorphBallMovement's unit: follows the polygon edge the ball is on. Takes the edge of a hit, picks the way
// along the polygon the ball is heading, keeps the edge and the next one that way (as segments, with their
// normals and materials), and moves on to the neighbouring edge when the ball has left the one it was on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1428.h"
#include "game/logic/collision/CCollider.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// A polygon's corner, with the material of the edge that starts there.
struct UnkEdgeVertex_l943f3c {
    CVector2D position;
    u32 material;
};

struct UnkEdgePolygon_l943f3c {
    UnkEdgeVertex_l943f3c* vertices;
    u32 count;  // 0x8
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    // An open polygon has one edge fewer than vertices.
    u32 EdgeCount() const { return count - (!closed & (count != 0)); }

    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(vertices[i].position, (count - 1 == i ? vertices : &vertices[i + 1])->position);
    }
    // Whether edge i has a neighbour, and which: the ends of an open polygon have none.
    bool HasNext(u32 i) const { return closed || EdgeCount() - 1 > i; }
    bool HasPrevious(u32 i) const { return !(!closed & (i == 0)); }
    u32 Next(u32 i) const { return EdgeCount() - 1 == i ? 0 : i + 1; }
    u32 Previous(u32 i) const { return (i == 0 ? EdgeCount() : i) - 1; }
    // The index of the edge next to edge i; itself where there is none.
    u32 Neighbour(u32 i, bool forward) const {
        if (forward)
            return HasNext(i) ? Next(i) : i;
        return HasPrevious(i) ? Previous(i) : 0;
    }
    // The edge after edge i; past the end of an open polygon, its end point.
    inline UnkSegment2D EdgeAfter(u32 i) const {
        if (HasNext(i))
            return Edge(Next(i));
        UnkSegment2D last = Edge(i);
        return UnkSegment2D(last.end, last.end);
    }
    // The edge before edge i; before the start of an open polygon, its start point.
    inline UnkSegment2D EdgeBefore(u32 i) const {
        if (HasPrevious(i))
            return Edge(Previous(i));
        UnkSegment2D first = Edge(0);
        return UnkSegment2D(first.start, first.start);
    }
};

struct UnkEdgeShape_l943f3c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    u8 pad_0x8[0xa8 - 0x8];
};
// A collection of polygons (kind 0x10).
struct UnkEdgePolygons_l943f3c : UnkEdgeShape_l943f3c {
    u8 polygons[0x48];  // 0xa8
};
// A circle (kind 2).
struct UnkEdgeCircle_l943f3c : UnkEdgeShape_l943f3c {
    f32 radius;  // 0xa8
};

struct UnkEdgeCollider_l943f3c {
    u8 pad_0x0[0x158];
    UnkEdgeShape_l943f3c* shape;  // 0x158
};

struct UnkEdgeHandle_l943f3c {
    u8 pad_0x0[0x10];
    UnkEdgeCollider_l943f3c* collider;  // 0x10
};

struct UnkEdgeHit_l943f3c {
    UnkEdgeHandle_l943f3c* object;
    void* field_0x8;
    u32 id;           // 0x10; the polygon's handle, with the edge in the low half
    CVector3D point;  // 0x14
    CVector3D normal;  // 0x20
    u8 pad_0x2c[0x48 - 0x2c];

    UnkEdgeCollider_l943f3c* Collider() const { return object ? object->collider : nullptr; }
    u32 Edge() const { return id & 0xffff; }
};
static_assert(sizeof(UnkEdgeHit_l943f3c) == 0x48, "UnkEdgeHit_l943f3c layout");

struct UnkEdgeActor_l943f3c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
};

// A segment and its length, -1 until it is computed.
struct UnkEdgeSegment_l943f3c {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(this); }
    void Move(const CVector2D& offset) {
        start.x = offset.x + start.x;
        start.y = offset.y + start.y;
        end.x = offset.x + end.x;
        end.y = offset.y + end.y;
    }
};

// What the ball is on: the polygons of its shape and the one it touches.
struct UnkEdgeTouched_l943f3c {
    UnkEdgePolygons_l943f3c* polygons;
    UnkEdgePolygon_l943f3c* polygon;

    void Clear() {
        polygons = nullptr;
        polygon = nullptr;
    }
};

struct UnkEdgeMovement_l943f3c {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkEdgeActor_l943f3c* actor;  // 0x30
    u8 pad_0x38[0x128 - 0x38];
    UnkEdgeHit_l943f3c floor;  // 0x128
    u8 pad_0x170[0x2288 - 0x170];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x2428 - 0x228c];
    UnkEdgeTouched_l943f3c touched;     // 0x2428
    u32 edge;                           // 0x2438
    u32 next_edge;                      // 0x243c
    UnkEdgeSegment_l943f3c segment;       // 0x2440
    UnkEdgeSegment_l943f3c next_segment;  // 0x2454
    Vector3 next_normal;                // 0x2468
    Vector3 normal;                       // 0x2474
    u32 material;                         // 0x2480
    u32 next_material;                    // 0x2484
    bool forward;                         // 0x2488; along the polygon's own direction
    u8 pad_0x2489[3];
    Vector3 heading;  // 0x248c
    u8 pad_0x2498[0x2544 - 0x2498];
    f32 rise_time;  // 0x2544

    UnkEdgeCollider_l943f3c* Collider() {
        return reinterpret_cast<UnkEdgeCollider_l943f3c* (*)(UnkEdgeMovement_l943f3c*)>(vtable[0x2a8 / 8])(this);
    }
    bool IsRising() const {
        switch (mode) {
        case 2:
        case 4:
        case 5:
            return rise_time > 0.0f;
        default:
            return false;
        }
    }
};
static_assert(__builtin_offsetof(UnkEdgeMovement_l943f3c, segment) == 0x2440, "layout");
static_assert(__builtin_offsetof(UnkEdgeMovement_l943f3c, normal) == 0x2474, "layout");
static_assert(__builtin_offsetof(UnkEdgeMovement_l943f3c, heading) == 0x248c, "layout");
static_assert(__builtin_offsetof(UnkEdgeMovement_l943f3c, rise_time) == 0x2544, "layout");

inline f32 Square_l943f3c(f32 v) {
    return v * v;
}
inline f32 LengthSq_l943f3c(const Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}
// Whether a corner is within a tenth of a unit of (x, y) along each axis.
inline bool IsAt_l943f3c(CVector2D corner, f32 x, f32 y) {
    return fabsf(corner.x - x) < 0.1f && fabsf(corner.y - y) < 0.1f;
}

// CLEANUP(steering): goto: the pick of the third corner stays a branch and is not made a select
void fn_7100943f3c(UnkEdgeMovement_l943f3c* self, UnkEdgeHit_l943f3c* contact, bool follow) {
    const UnkEdgeHit_l943f3c* hit = contact ? contact : &self->floor;
    if (!hit->object || !hit->object->collider) {
        self->touched.polygon = nullptr;
        self->touched.polygons = nullptr;
        self->edge = -1;
        return;
    }

    UnkEdgeShape_l943f3c* shape = hit->object->collider->shape;
    UnkEdgePolygons_l943f3c* polygons =
        shape->GetKind() == 0x10 ? static_cast<UnkEdgePolygons_l943f3c*>(shape) : nullptr;
    UnkEdgeTouched_l943f3c& touched = self->touched;
    touched.polygons = polygons;
    if (!touched.polygons) {
        touched.Clear();
        self->edge = -1;
        return;
    }
    u8* pool = touched.polygons->polygons;
    touched.polygon = reinterpret_cast<UnkEdgePolygon_l943f3c*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(pool), hit->id));
    if (!touched.polygon || touched.polygon->EdgeCount() <= hit->Edge()) {
        touched.Clear();
        self->edge = -1;
        return;
    }

    Vector3 heading;
    if (self->IsRising())
        heading = Vector3(hit->normal.x + 0.0f, hit->normal.y + -3.0f, hit->normal.z + 0.0f);
    else
        heading = self->heading;

    bool check = false;
    if (LengthSq_l943f3c(self->heading) > 0.0f || self->IsRising()) {
        u32 edge = self->edge == u32(-1) ? hit->Edge() : self->edge;
        CVector2D along = {heading.x, heading.y};
        u32 side = fn_71001186d8(reinterpret_cast<const UnkPolygon108*>(self->touched.polygon), edge, &along);
        self->forward = side == 0 || side == 2;
        check = follow;
    }
    self->edge = hit->Edge();

    {
        UnkSegment2D segment =
            fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(pool), hit->id);
        fn_7100125b44(self->segment.Segment(), &segment);
    }
    {
        const UnkEdgePolygon_l943f3c* polygon = self->touched.polygon;
        const u32 edge = self->edge;
        UnkSegment2D segment =
            !self->forward ? polygon->EdgeBefore(edge) : polygon->EdgeAfter(edge);
        fn_7100125b44(self->next_segment.Segment(), &segment);
    }
    self->material = self->touched.polygon->vertices[self->edge].material;
    self->next_edge = self->touched.polygon->Neighbour(self->edge, self->forward);
    self->next_material = self->touched.polygon->vertices[self->next_edge].material;

    // The polygon's points are relative to its collider.
    CVector2D offset;
    {
        base::math::Matrix44 m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(hit->Collider()));
        CVector3D origin = {m.m[3], m.m[7], m.m[11]};
        fn_710007b430(&offset, &origin);
    }
    self->segment.Move(offset);
    self->next_segment.Move(offset);

    UnkEdgeShape_l943f3c* own = self->Collider()->shape;
    UnkEdgeCircle_l943f3c* ball = own->GetKind() == 2 ? static_cast<UnkEdgeCircle_l943f3c*>(own) : nullptr;
    CVector2D position = {self->actor->x, self->actor->y};
    CVector2D closest = {0.0f, 0.0f};
    if (check && fn_7100126018(self->next_segment.Segment(), &position, &closest, 0.0f) &&
        LengthSq(position - closest) < Square_l943f3c(ball->radius + 2.0f)) {
        // On the next edge already.
        fn_7100125b44(self->segment.Segment(), self->next_segment.Segment());
        const bool forward = self->forward;
        self->edge = self->touched.polygon->Neighbour(self->edge, forward);
        const UnkEdgePolygon_l943f3c* polygon = self->touched.polygon;
        const u32 edge = self->edge;
        UnkSegment2D segment =
            !self->forward ? polygon->EdgeBefore(edge) : polygon->EdgeAfter(edge);
        fn_7100125b44(self->next_segment.Segment(), &segment);
        self->next_segment.Move(offset);
    }

    if (!fn_7100126018(self->segment.Segment(), &position, &closest, 0.0f) &&
        !IsAt_l943f3c(self->forward ? self->segment.end : self->segment.start, hit->point.x, hit->point.y)) {
        // The hit is at a corner of the edge before or of the next one.
        const CVector2D* corner;
        UnkSegment2D left;
        left.start.x = self->segment.start.x;
        left.start.y = self->segment.start.y;
        left.end.x = self->segment.end.x;
        left.end.y = self->segment.end.y;
        left.field_0x10 = -1.0f;
        const UnkEdgePolygon_l943f3c* polygon = self->touched.polygon;
        const u32 edge = self->edge;
        UnkSegment2D other =
            self->forward ? polygon->EdgeBefore(edge) : polygon->EdgeAfter(edge);
        other.start = offset + other.start;
        other.end = offset + other.end;
        const CVector2D* at = &other.start;
        if (self->forward)
            at = &other.end;
        const f32 x = hit->point.x;
        const f32 y = hit->point.y;
        if (fabsf(at->x - x) < 0.1f) {
            if (fabsf(at->y - y) < 0.1f) {
                self->edge = self->touched.polygon->Neighbour(self->edge, !self->forward);
                fn_7100125b44(self->segment.Segment(), &other);
                fn_7100125b44(self->next_segment.Segment(), &left);
                // Past the third corner.
                goto done;
            }
            // The third corner is picked from here too, so that the pick stays a branch.
            if (self->forward)
                goto end;
            // As above.
            goto start;
        }
        if (self->forward) {
        end:
            corner = &self->next_segment.end;
        } else {
        start:
            corner = &self->next_segment.start;
        }
        if (IsAt_l943f3c(*corner, x, y)) {
            self->edge = self->touched.polygon->Neighbour(self->edge, self->forward);
            fn_7100125b44(self->segment.Segment(), self->next_segment.Segment());
            const UnkEdgePolygon_l943f3c* polygon = self->touched.polygon;
            const u32 edge = self->edge;
            UnkSegment2D segment =
                !self->forward ? polygon->EdgeBefore(edge) : polygon->EdgeAfter(edge);
            fn_7100125b44(self->next_segment.Segment(), &segment);
            self->next_segment.Move(offset);
        }
    done:;
    }

    UnkVec2Result normal = fn_7100125e78(self->segment.Segment());
    self->normal = Vector3(normal.x, normal.y, 0.0f);
    UnkVec2Result next_normal = fn_7100125e78(self->next_segment.Segment());
    self->next_normal = Vector3(next_normal.x, next_normal.y, 0.0f);
    self->next_edge = self->touched.polygon->Neighbour(self->edge, self->forward);
    self->material = self->touched.polygon->vertices[self->edge].material;
    self->next_material = self->touched.polygon->vertices[self->next_edge].material;
}
