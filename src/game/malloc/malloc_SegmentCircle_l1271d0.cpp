// Unit 110 (2D geometry): a segment against a circle. The segment's line meets the circle where the
// quadratic along it has roots in [0, 1]; a touching line gives one contact, a crossing one up to two.
// With no contact and `flag` set, a segment start inside the circle gives a contact at its middle.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkCircle2D.h"
#include "game/UnkTU107.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// One contact point (0x2c bytes): the position, two vectors that belong to the first and the
// second shape of the pair (swapped when the pair is reported the other way round), and flags.
struct UnkContactPoint_l1271d0 {
    CVector3D pos;
    CVector3D field_0xc;
    CVector3D field_0x18;
    u32 field_0x24;
    u32 flags;

    // Marks the point as set at `p`.
    void SetPoint(const CVector3D& p) {
        pos.z = p.z;
        pos.x = p.x;
        pos.y = p.y;
        flags |= 8;
    }
};
static_assert(sizeof(UnkContactPoint_l1271d0) == 0x2c, "UnkContactPoint_l1271d0 layout");

// The contact points a shape pair test writes: a count, then up to two points.
struct UnkContactList_l1271d0 {
    u32 count;
    UnkContactPoint_l1271d0 points[2];

    // The point at `index`; the points up to it are zeroed and counted when it lies past the count.
    UnkContactPoint_l1271d0& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            __builtin_memset(&points[count], 0, (u64)(size - count) * sizeof(UnkContactPoint_l1271d0));
            count = size;
        }
        return points[index];
    }

    // Counts a first point, zeroed.
    void AddFirst() {
        points[0] = {};
        count = 1;
    }
};

template <u32 N>
struct UnkContactBuffer;
struct UnkCapsule2D;

// Appends a point with the normal of the first shape and that of the second.
static inline void AddContact(UnkContactList_l1271d0* out, f32 x, f32 y, f32 ax, f32 ay, f32 bx, f32 by) {
    UnkContactPoint_l1271d0& c = out->At(out->count);
    c.pos.x = x;
    c.pos.y = y;
    c.pos.z = 0.0f;
    c.field_0xc.x = ax;
    c.field_0xc.y = ay;
    c.field_0xc.z = 0.0f;
    c.field_0x18.x = bx;
    c.field_0x18.y = by;
    c.field_0x18.z = 0.0f;
    c.field_0x24 = 0;
    c.flags = 0x38;
}

static inline const CVector2D& Center(const UnkCircle2D& circle) {
    return reinterpret_cast<const CVector2D&>(circle);
}

// The unit vector along (x, y), or (x, y) itself when it is zero.
static inline void Normalize(f32& x, f32& y) {
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        x = x / length;
        y = y / length;
    }
}

// The contact where the segment, at `t` along its direction, crosses the circle: the segment's normal
// and the circle's outward normal there.
static inline void AddCrossing(const UnkSegment2D* seg, const UnkCircle2D* circle, UnkContactList_l1271d0* out,
                               const CVector2D& direction, f32 t) {
    CVector2D point = seg->start + direction * t;
    UnkVec2Result normal = fn_7100125e78(seg);
    f32 outward_x = point.x - circle->x;
    f32 outward_y = point.y - circle->y;
    Normalize(normal.x, normal.y);
    Normalize(outward_x, outward_y);
    AddContact(out, point.x, point.y, normal.x, normal.y, outward_x, outward_y);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* buffer, bool flag) {
    UnkContactList_l1271d0* out = reinterpret_cast<UnkContactList_l1271d0*>(buffer);
    const UnkSegment2D* seg = static_cast<const UnkSegment2D*>(b);
    // A segment of no length hits nothing.
    if (seg->start.x - g_unk_7101647774 <= seg->end.x && seg->start.x + g_unk_7101647774 >= seg->end.x &&
        seg->start.y - g_unk_7101647774 <= seg->end.y && seg->start.y + g_unk_7101647774 >= seg->end.y)
        return false;
    CVector2D direction = seg->end - seg->start;
    f32 qa = LengthSq(direction);
    if (fabsf(qa) <= 1.1920929e-11f)
        return false;

    // The points start + t * direction on the circle: qa t^2 + qb t + qc = 0.
    CVector2D from_center = seg->start - Center(*a);
    f32 qb = 2.0f * Dot(direction, from_center);
    f32 qc = LengthSq(from_center) - a->radius * a->radius;
    f32 disc = qb * qb - 4.0f * qa * qc;
    if (disc < 0.0f)
        return false;

    if (disc == 0.0f) {
        f32 t = -qb / (2.0f * qa);
        if (t >= 0.0f && t <= 1.0f) {
            CVector2D point = seg->start + direction * t;
            CVector2D inward = Center(*a) - point;
            Normalize(inward);
            AddContact(out, point.x, point.y, inward.x, inward.y, -inward.x, -inward.y);
            return true;
        }
    } else {
        f32 root = sqrtf(disc);
        f32 t1 = (-qb + root) / (2.0f * qa);
        if (t1 >= 0.0f && t1 <= 1.0f)
            AddCrossing(seg, a, out, direction, t1);
        f32 t2 = (-qb - root) / (2.0f * qa);
        if (t2 >= 0.0f && t2 <= 1.0f)
            AddCrossing(seg, a, out, direction, t2);
    }

    if (out->count == 0 && flag) {
        // The circle holds the segment's start: the contact is the segment's middle.
        if (fn_710010f838(a, static_cast<const UnkCapsule2D*>(b), 0.0f)) {
            if (out->count == 0)
                out->AddFirst();
            CVector2D middle = (seg->start + seg->end) * 0.5f;
            out->points[0].SetPoint(CVector3D{middle.x, middle.y, 0.0f});
        }
    }
    return out->count != 0;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
