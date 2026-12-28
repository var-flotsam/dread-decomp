// Unit 2509 (collision contacts): tests a point against a shape (a polygon collection, type 0x10, through its
// polygons; any other through its own test) and reports a hit to the sink, when there is one, at the shape's
// offset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkShapeHit_A5_b68.h"
#include "game/UnkTU2509.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygonList_d52fcc;
struct UnkPoint2D_d52bd0;
bool fn_71001247c8(const UnkPolygonList_d52fcc* polygons, const UnkPoint2D_d52bd0* point);

// The tester's result as the unit's queries build it: the bits alone.
inline UnkShapeHit_A5_b68::UnkShapeHit_A5_b68(const UnkShapeHit_A5_b68& other) : flags(other.flags) {}
inline const UnkShapeHit_A5_b68& AsHit_ld572f8(const UnkFlags_d56604& result) {
    return reinterpret_cast<const UnkShapeHit_A5_b68&>(result);
}

// A point of the shape's plane (z 0) moved by `b`.
inline Vec3_d56604 Add_ld572f8(const CVector2D& a, const CVector3D& b) {
    return Vec3_d56604(a.x + b.x, a.y + b.y, 0.0f + b.z);
}

struct UnkShape_ld572f8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool Contains(const CVector2D* point);
};

// The polygon collection shape (type 0x10).
struct UnkCollection_ld572f8 : UnkShape_ld572f8 {
    u8 pad_0x8[0xa0];
    u8 polygons[0x10];  // 0xa8

    bool ContainsPoint(const CVector2D* point) const {
        return fn_71001247c8(reinterpret_cast<const UnkPolygonList_d52fcc*>(polygons),
                             reinterpret_cast<const UnkPoint2D_d52bd0*>(point));
    }
};

inline UnkCollection_ld572f8* AsCollection_ld572f8(UnkShape_ld572f8* shape) {
    return shape->GetType() == 0x10 ? static_cast<UnkCollection_ld572f8*>(shape) : nullptr;
}

// What the sink receives: which part of the shape (-1: all of it), the point, no normals and the flags.
struct UnkPointHit_ld572f8 {
    s32 id;
    Vec3_d56604 point;
    CVector3D normal_a;
    CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkPointHit_ld572f8(s32 id_, const Vec3_d56604& point_, u32 flags_) : id(id_), point(point_), flags(flags_) {
        normal_a.x = normal_a.y = normal_a.z = 0.0f;
        normal_b.x = normal_b.y = normal_b.z = 0.0f;
        param = 0.0f;
    }
    UnkPointHit_ld572f8(const UnkPointHit_ld572f8& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

struct UnkPointSink_ld572f8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkFlags_d56604 vf_0x10(UnkPointHit_ld572f8 hit);
};

// The hit at `pos` moved by `offset`: only marked in the result without a sink.
inline void Report_ld572f8(UnkFlags_d56604& result, const CVector2D* pos, const CVector3D* offset,
                          UnkPointSink_ld572f8* sink) {
    if (!sink) {
        result.bits |= 3;
        return;
    }
    result = sink->vf_0x10(UnkPointHit_ld572f8(-1, Add_ld572f8(*pos, *offset), 0x38));
}

// `flags` is the sink the hit is reported to (the callers pass none).
UnkShapeHit_A5_b68 fn_7100d572f8(UnkShapeTester_A5_b68* tester, void* shape_arg, const CVector2D* pos,
                                 const CVector3D* offset, u64 flags) {
    UnkShape_ld572f8* shape = static_cast<UnkShape_ld572f8*>(shape_arg);
    UnkPointSink_ld572f8* sink = reinterpret_cast<UnkPointSink_ld572f8*>(flags);
    if (!shape)
        return AsHit_ld572f8(NoFlags_d56604());
    UnkFlags_d56604 result = NoFlags_d56604();
    if (shape->GetType() == 0x10) {
        UnkCollection_ld572f8* collection = AsCollection_ld572f8(shape);
        result = NoFlags_d56604();
        if (collection->ContainsPoint(pos))
            Report_ld572f8(result, pos, offset, sink);
    } else if (shape->Contains(pos)) {
        Report_ld572f8(result, pos, offset, sink);
    }
    return AsHit_ld572f8(result);
}
