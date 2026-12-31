// The contact stage of the 2D collision code (game::logic::collision): for a pair of shapes, each
// with its transform, the pair handler (picked by fn_7100d541c0 from the two shape types) computes
// the contact points, runs them past the two shapes' filter callbacks and reports the ones kept to
// a contact sink, one hit at a time, until the sink asks to stop (bit 1 of the result).
// Holds the reporting helpers fn_7100d53b2c (filter a point set, then report it), fn_7100d53d24
// (report a point set) and fn_7100d54020 (filter and report one point), and the pair handlers
// around them: oriented shapes (fn_7100d5337c to fn_7100d538fc), shapes against polygon
// collections (fn_7100d54a08 to fn_7100d54d78) and the other pairs (fn_7100d54f28 to fn_7100d5635c).
// Shape types: 1 segment (UnkSegment2D), 2 circle, 4 axis-aligned box, 8 a shape with a position and
// two more words, 0x10 polygon collection, 0x40 oriented shape.
// Definitions stay in address order: the dead-argument pass works through them in that order, which
// decides which unused first arguments callers still pass.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContactSink.h"
#include "game/UnkLocalQuery.h"
#include "game/UnkNoContext.h"
#include "game/UnkPlacement2D.h"
#include "game/UnkSinkHolder_7101aa8870.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"
#include "UnkLeftoverReg.h"

#include <utility>

using base::math::CVector3D;
using base::math::Vector3;

// The empty result (game/logic/collision/UnkColliderResult.h; for a contact query bit 0 keeps a point and bit 1
// stops the query).
inline const UnkColliderResult& NoContact() {
    static UnkColliderResult s_none;
    return s_none;
}

static inline UnkColliderResult MakeContact(u32 value) {
    UnkColliderResult c;
    c.bits = value;
    return c;
}

// Both results' bits.
static inline UnkColliderResult Merge(const UnkColliderResult& a, const UnkColliderResult& b) {
    return MakeContact(a.bits | b.bits);
}

struct UnkShapeTester_A5_b68;

// One contact point (0x2c bytes): the position, two vectors that belong to the first and the
// second shape of the pair (swapped when the pair is reported the other way round), and flags.
struct UnkContactPoint {
    Vector3 pos;
    Vector3 field_0xc;
    Vector3 field_0x18;
    u32 field_0x24;
    u32 flags;

    UnkContactPoint() = default;
    UnkContactPoint(const UnkContactPoint& o)
        : pos(o.pos), field_0xc(o.field_0xc), field_0x18(o.field_0x18), field_0x24(o.field_0x24), flags(o.flags) {}
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

struct UnkContactSpan {
    UnkContactPoint* data;
    u64 count;
};

struct UnkShape;
// A shape's filter for the points of a point set and its filter for a single point; both are
// called with the shape (and its transform) first.
typedef UnkColliderResult (*UnkPointFilter)(void* ctx, UnkShape* self, void* self_xf, UnkShape* other, void* other_xf,
                                     UnkContactPoint* point);
typedef UnkColliderResult (*UnkSinglePointFilter)(void* ctx, UnkShape* self, void* self_xf, UnkShape* other, void* other_xf,
                                           const UnkContactPoint* point, void* extra, const Vector3* offset);

struct UnkShape {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
    u8 unk_0x8[0x40];
    void* field_0x48;
    UnkPointFilter field_0x50;
    u8 unk_0x58[0x10];
    void* field_0x68;
    UnkSinglePointFilter field_0x70;
    u8 unk_0x78[0x30];
};

// CRntVector::PushBack over contact points, out of line.
void fn_7100d574c4(base::global::CRntVector<UnkContactPoint>* self, const UnkContactPoint* value);

UnkColliderResult fn_7100d53d24(const UnkContactSpan* points, const Vector3* offset, u16 flags, UnkContactSink* sink);

UnkColliderResult fn_7100d53b2c(UnkShapeTester_A5_b68* self, const UnkContactSpan* points, UnkShape* a, void* ta, UnkShape* b, void* tb,
                         UnkContactSink* sink, const Vector3* offset, u16 flags);
UnkColliderResult fn_7100d54020(UnkNoContext, UnkContactPoint point, UnkShape* a, void* ta, UnkShape* b, void* tb,
                         UnkContactSink* sink, const Vector3* offset, void* extra, u16 flags);

// CVector3D is an aggregate; the original builds these through a constructor (the components are
// all computed before any is stored).
static inline CVector3D MakeVec3(f32 x, f32 y, f32 z) {
    CVector3D v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static inline base::math::CVector2D Position2D(const Transform* m) {
    base::math::CVector2D v;
    v.x = m->m[0][3];
    v.y = m->m[1][3];
    return v;
}

// The contact points a shape pair test writes: a count, then up to N points.
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint points[N];
};

struct UnkOrientedShape : UnkShape {
    UnkPlacement2D placement;
};

static_assert(sizeof(UnkShape) == 0xa8, "UnkShape layout");

// The shape-specific data that follows the base shape.
static inline const void* Geometry(const UnkShape* s) {
    return reinterpret_cast<const u8*>(s) + sizeof(UnkShape);
}

static inline UnkCircle2D CircleAtOrigin(f32 radius) {
    UnkCircle2D c;
    c.x = 0.0f;
    c.y = 0.0f;
    c.radius = radius;
    return c;
}

// The geometry tests below that src/engine/SystemStartup.cpp defines keep its signatures: its
// UnkOrientedBox2D is UnkPlacement2D here, UnkContactList2D a UnkContactBuffer and UnkContact2D a
// UnkContactPoint.
struct UnkOrientedBox2D;
struct UnkContactList2D;
struct UnkContact2D;
bool fn_7100127fc0(const UnkPlacement2D* a, const void* b, UnkContactBuffer<8>* out, bool flag);
bool fn_7100128da0(const UnkPlacement2D* a, const UnkCircle2D& b, UnkContactBuffer<8>* out, bool flag);
bool fn_7100128810(const UnkPlacement2D* a, const UnkPlacement2D* b, UnkContactBuffer<8>* out, bool flag);
bool fn_7100129360(const UnkPlacement2D* a, const void* b, UnkContactBuffer<8>* out, bool flag);

// The 2D geometry of a type-8 shape: a position and two more words.
struct UnkShape8Geometry {
    f32 x, y;
    u32 field_0x8;
    u32 field_0xc;
    UnkShape8Geometry(const UnkShape8Geometry& o) : x(o.x), y(o.y), field_0x8(o.field_0x8), field_0xc(o.field_0xc) {}

    // The geometry moved by (dx, dy).
    static UnkShape8Geometry Placed(const UnkShape* s, f32 dx, f32 dy) {
        UnkShape8Geometry local = *static_cast<const UnkShape8Geometry*>(Geometry(s));
        local.x = dx + local.x;
        local.y = dy + local.y;
        return local;
    }
};

// An axis-aligned box (type 4).
struct UnkBox2D {
    f32 min_x, min_y;
    f32 max_x, max_y;

    static UnkBox2D Make(f32 min_x, f32 min_y, f32 max_x, f32 max_y) {
        UnkBox2D b;
        b.min_x = min_x;
        b.min_y = min_y;
        b.max_x = max_x;
        b.max_y = max_y;
        return b;
    }

    static UnkBox2D Placed(const UnkShape* s, f32 dx, f32 dy) {
        UnkBox2D local = *static_cast<const UnkBox2D*>(Geometry(s));
        local.min_x = dx + local.min_x;
        local.min_y = dy + local.min_y;
        local.max_x = dx + local.max_x;
        local.max_y = dy + local.max_y;
        return local;
    }
};

// Moves a circle by (dx, dy) in place.
static inline void MoveBy(UnkCircle2D* c, f32 dx, f32 dy) {
    c->x = dx + c->x;
    c->y = dy + c->y;
}

// A circle shape (type 2) keeps only its radius; placed, it is centred on (dx, dy). Some callers
// build the circle first and move it with MoveBy, so its offset is computed after the radius is read.
struct UnkPlacedCircle : UnkCircle2D {
    static UnkCircle2D Placed(const UnkShape* s, f32 dx, f32 dy) {
        UnkCircle2D local = CircleAtOrigin(*static_cast<const f32*>(Geometry(s)));
        MoveBy(&local, dx, dy);
        return local;
    }
};

bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* out, bool flag);
bool fn_7100128510(const UnkBox2D* a, const UnkSegment2D* b, UnkContactBuffer<2>* out, bool flag);
bool fn_7100129ff0(const UnkBox2D* b, const UnkShape8Geometry* a, UnkContactBuffer<4>* out, bool flag);
bool fn_710012a9a0(const UnkCircle2D* b, const UnkShape8Geometry* a, UnkContactBuffer<4>* out, bool flag);
UnkColliderResult fn_7100d5244c(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u16 options);
UnkColliderResult fn_7100d52bd0(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u16 options);
UnkColliderResult fn_7100d5283c(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u16 options);
UnkColliderResult fn_7100d5337c(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags);
UnkColliderResult fn_7100d534d0(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags);
UnkColliderResult fn_7100d53624(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags);
UnkColliderResult fn_7100d53784(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags);
UnkColliderResult fn_7100d538fc(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags);

UnkColliderResult fn_7100d52fcc(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u16 options);
bool fn_7100129910(const void* b, const UnkShape8Geometry* a, UnkContactBuffer<4>* out, bool flag);
UnkColliderResult fn_7100d64750(const void* a, const void* b, const base::math::CVector2D* delta, bool flag,
                         UnkLocalQuery* query);
struct UnkPathSet2D;
bool fn_710012c580(const UnkOrientedBox2D* box, const UnkPathSet2D* paths, UnkContactList2D* list, bool flag);

// The point sets of the pairs below: one shape placed in the other's frame (moved by the difference of the
// translations), the test `test` of the two, and the points found reported through fn_7100d53b2c at that frame's
// translation, halfway between the two in z.
// Here the shape `a` (a box or a type-8 shape) in b's frame.
template <class G, u32 N, class SetTest>
static inline UnkColliderResult ReportShape(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb,
                                            UnkContactSink* sink, u32 flags, SetTest test) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    Vector3 pa = xa->GetTranslation();
    Vector3 pb = xb->GetTranslation();
    G local = G::Placed(a, pa.x - pb.x, pa.y - pb.y);
    UnkContactBuffer<N> buf;
    buf.count = 0;
    test(&local, Geometry(b), &buf, !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (offset.z + xa->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

// The circle `a` in b's frame.
template <u32 N, class SetTest>
static inline UnkColliderResult ReportCircle(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb,
                                             UnkContactSink* sink, u32 flags, SetTest test) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    Vector3 pa = xa->GetTranslation();
    Vector3 pb = xb->GetTranslation();
    UnkCircle2D local = CircleAtOrigin(*static_cast<const f32*>(Geometry(a)));
    MoveBy(&local, pa.x - pb.x, pa.y - pb.y);
    UnkContactBuffer<N> buf;
    buf.count = 0;
    test(&local, Geometry(b), &buf, !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (offset.z + xa->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

// The circle `b` in a's frame.
template <u32 N, class SetTest>
static inline UnkColliderResult ReportVsCircle(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb,
                                               UnkContactSink* sink, u32 flags, SetTest test) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    Vector3 pb = xb->GetTranslation();
    Vector3 pa = xa->GetTranslation();
    UnkCircle2D local = CircleAtOrigin(*static_cast<const f32*>(Geometry(b)));
    MoveBy(&local, pb.x - pa.x, pb.y - pa.y);
    UnkContactBuffer<N> buf;
    buf.count = 0;
    test(Geometry(a), &local, &buf, !(flags & 1));
    Vector3 offset = xa->GetTranslation();
    offset.z = (offset.z + xb->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

// The polygon collection `a`, moved by the difference of the translations, against the polygon collection `b`.
static inline UnkColliderResult QueryCollections(UnkShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                                                 u32 flags) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkColliderResult result = NoContact();
    base::math::CVector2D pa = Position2D(xa);
    base::math::CVector2D pb = Position2D(xb);
    base::math::CVector2D delta;
    delta.x = pa.x - pb.x;
    delta.y = pa.y - pb.y;
    const bool inside = !(flags & 1);
    Vector3 origin = xa->GetTranslation();
    origin.z = (origin.z + xb->m[2][3]) * 0.5f;
    UnkSinkHolder_7101aa8870 query(origin, flags, Geometry(a), sink);
    result = fn_7100d64750(Geometry(a), Geometry(b), &delta, inside, reinterpret_cast<UnkLocalQuery*>(&query));
    return result;
}

// The oriented shape `a` against the polygon collection `b`.
static inline UnkColliderResult ReportOrientedVsCollection(UnkOrientedShape* a, void* ta, UnkShape* b, void* tb,
                                                           UnkContactSink* sink, u32 flags) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    base::math::CVector2D pa = Position2D(xa);
    base::math::CVector2D pb = Position2D(xb);
    f32 dx = pa.x - pb.x;
    f32 dy = pa.y - pb.y;
    UnkPlacement2D local = a->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    UnkContactBuffer<16> buf;
    buf.count = 0;
    fn_710012c580(reinterpret_cast<const UnkOrientedBox2D*>(&local), static_cast<const UnkPathSet2D*>(Geometry(b)),
                  reinterpret_cast<UnkContactList2D*>(&buf), !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (offset.z + xa->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53d24(&span, &offset, flags, sink);
}

// The pair dispatch of the contact stage (the point-set counterpart of fn_7100d541c0): by the sum
// of the two shapes' types, the shape of type T goes first and the other second (the pair is
// swapped when `a` is not of type T, bit 1 of the flags), and the pair's point set is computed and
// reported. Most pairs place one shape in the other's frame, collect the points and report them
// through fn_7100d53b2c at the frame's translation; the polygon collection and oriented pairs have
// their own handlers. Unhandled pairs give an empty result.
UnkColliderResult fn_7100d51368(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u32 flags) {
    if (!a || !b)
        return NoContact();
    UnkColliderResult result = NoContact();
    switch (a->GetType() + b->GetType()) {
    case 3: {
        UnkShape* first = a->GetType() == 1 ? a : b;
        UnkShape* second = a->GetType() == 1 ? b : a;
        void* tfirst = a->GetType() == 1 ? ta : tb;
        void* tsecond = a->GetType() == 1 ? tb : ta;
        result = ReportVsCircle<2>(self, first, tfirst, second, tsecond, sink,
                                   flags | (a->GetType() != 1) << 1, fn_71001271d0);
        break;
    }
    case 4: {
        UnkShape* first = a->GetType() == 2 ? a : b;
        UnkShape* second = a->GetType() == 2 ? b : a;
        void* tfirst = a->GetType() == 2 ? ta : tb;
        void* tsecond = a->GetType() == 2 ? tb : ta;
        result = ReportCircle<2>(self, first, tfirst, second, tsecond, sink, flags | (a->GetType() != 2) << 1,
            [](const UnkCircle2D* placed, const void* g, UnkContactBuffer<2>* out, bool flag) {
                fn_7100127720(placed, CircleAtOrigin(*static_cast<const f32*>(g)), out, flag);
            });
        break;
    }
    case 5: {
        UnkShape* first = a->GetType() == 4 ? a : b;
        UnkShape* second = a->GetType() == 4 ? b : a;
        void* tfirst = a->GetType() == 4 ? ta : tb;
        void* tsecond = a->GetType() == 4 ? tb : ta;
        result = ReportShape<UnkBox2D, 2>(self, first, tfirst, second, tsecond, sink,
                                          flags | (a->GetType() != 4) << 1,
            [](const UnkBox2D* placed, const void* g, UnkContactBuffer<2>* out, bool flag) {
                fn_7100128510(placed, static_cast<const UnkSegment2D*>(g), out, flag);
            });
        break;
    }
    case 6: {
        UnkShape* first = a->GetType() == 4 ? a : b;
        UnkShape* second = a->GetType() == 4 ? b : a;
        void* tfirst = a->GetType() == 4 ? ta : tb;
        void* tsecond = a->GetType() == 4 ? tb : ta;
        result = ReportVsCircle<8>(self, first, tfirst, second, tsecond, sink,
                                   flags | (a->GetType() != 4) << 1, fn_7100126bf0);
        break;
    }
    case 8: {
        UnkShape* first = a->GetType() == 4 ? a : b;
        UnkShape* second = a->GetType() == 4 ? b : a;
        void* tfirst = a->GetType() == 4 ? ta : tb;
        void* tsecond = a->GetType() == 4 ? tb : ta;
        result = ReportShape<UnkBox2D, 4>(self, first, tfirst, second, tsecond, sink,
                                          flags | (a->GetType() != 4) << 1, fn_710012b330);
        break;
    }
    case 0x41: {
        UnkShape* first = a->GetType() == 0x40 ? a : b;
        UnkShape* second = a->GetType() == 0x40 ? b : a;
        void* tfirst = a->GetType() == 0x40 ? ta : tb;
        void* tsecond = a->GetType() == 0x40 ? tb : ta;
        result = fn_7100d5337c(self, static_cast<UnkOrientedShape*>(first), tfirst, second, tsecond, sink,
                               flags | (a->GetType() != 0x40) << 1);
        break;
    }
    case 0x42: {
        UnkShape* first = a->GetType() == 0x40 ? a : b;
        UnkShape* second = a->GetType() == 0x40 ? b : a;
        void* tfirst = a->GetType() == 0x40 ? ta : tb;
        void* tsecond = a->GetType() == 0x40 ? tb : ta;
        result = fn_7100d53624(self, static_cast<UnkOrientedShape*>(first), tfirst, second, tsecond, sink,
                               flags | (a->GetType() != 0x40) << 1);
        break;
    }
    case 0x44: {
        UnkShape* first = a->GetType() == 0x40 ? a : b;
        UnkShape* second = a->GetType() == 0x40 ? b : a;
        void* tfirst = a->GetType() == 0x40 ? ta : tb;
        void* tsecond = a->GetType() == 0x40 ? tb : ta;
        result = fn_7100d534d0(self, static_cast<UnkOrientedShape*>(first), tfirst, second, tsecond, sink,
                               flags | (a->GetType() != 0x40) << 1);
        break;
    }
    case 0x48: {
        UnkShape* first = a->GetType() == 0x40 ? a : b;
        UnkShape* second = a->GetType() == 0x40 ? b : a;
        void* tfirst = a->GetType() == 0x40 ? ta : tb;
        void* tsecond = a->GetType() == 0x40 ? tb : ta;
        result = fn_7100d538fc(self, static_cast<UnkOrientedShape*>(first), tfirst, second, tsecond, sink,
                               flags | (a->GetType() != 0x40) << 1);
        break;
    }
    case 0x50: {
        UnkShape* first = a->GetType() == 0x40 ? a : b;
        UnkShape* second = a->GetType() == 0x40 ? b : a;
        void* tfirst = a->GetType() == 0x40 ? ta : tb;
        void* tsecond = a->GetType() == 0x40 ? tb : ta;
        result = ReportOrientedVsCollection(static_cast<UnkOrientedShape*>(first), tfirst, second, tsecond, sink,
                                            flags | (a->GetType() != 0x40) << 1);
        break;
    }
    case 0x80: {
        UnkShape* first = a->GetType() == 0x40 ? a : b;
        UnkShape* second = a->GetType() == 0x40 ? b : a;
        void* tfirst = a->GetType() == 0x40 ? ta : tb;
        void* tsecond = a->GetType() == 0x40 ? tb : ta;
        result = fn_7100d53784(self, static_cast<UnkOrientedShape*>(first), tfirst, second, tsecond, sink,
                               flags | (a->GetType() != 0x40) << 1);
        break;
    }
    case 9: {
        UnkShape* first = a->GetType() == 8 ? a : b;
        UnkShape* second = a->GetType() == 8 ? b : a;
        void* tfirst = a->GetType() == 8 ? ta : tb;
        void* tsecond = a->GetType() == 8 ? tb : ta;
        result = ReportShape<UnkShape8Geometry, 4>(self, first, tfirst, second, tsecond, sink,
                                                   flags | (a->GetType() != 8) << 1,
            [](const UnkShape8Geometry* placed, const void* g, UnkContactBuffer<4>* out, bool flag) {
                fn_7100129910(g, placed, out, flag);
            });
        break;
    }
    case 10: {
        UnkShape* first = a->GetType() == 2 ? a : b;
        UnkShape* second = a->GetType() == 2 ? b : a;
        void* tfirst = a->GetType() == 2 ? ta : tb;
        void* tsecond = a->GetType() == 2 ? tb : ta;
        result = ReportCircle<4>(self, first, tfirst, second, tsecond, sink, flags | (a->GetType() != 2) << 1,
            [](const UnkCircle2D* placed, const void* g, UnkContactBuffer<4>* out, bool flag) {
                fn_710012a9a0(placed, static_cast<const UnkShape8Geometry*>(g), out, flag);
            });
        break;
    }
    case 0xc: {
        UnkShape* first = a->GetType() == 4 ? a : b;
        UnkShape* second = a->GetType() == 4 ? b : a;
        void* tfirst = a->GetType() == 4 ? ta : tb;
        void* tsecond = a->GetType() == 4 ? tb : ta;
        result = ReportShape<UnkBox2D, 4>(self, first, tfirst, second, tsecond, sink,
                                          flags | (a->GetType() != 4) << 1,
            [](const UnkBox2D* placed, const void* g, UnkContactBuffer<4>* out, bool flag) {
                fn_7100129ff0(placed, static_cast<const UnkShape8Geometry*>(g), out, flag);
            });
        break;
    }
    case 0x11: {
        UnkShape* first = a->GetType() == 0x10 ? a : b;
        UnkShape* second = a->GetType() == 0x10 ? b : a;
        void* tfirst = a->GetType() == 0x10 ? ta : tb;
        void* tsecond = a->GetType() == 0x10 ? tb : ta;
        result = fn_7100d52fcc(self, first, tfirst, second, tsecond, sink, flags | (a->GetType() != 0x10) << 1);
        break;
    }
    case 0x12: {
        UnkShape* first = a->GetType() == 0x10 ? a : b;
        UnkShape* second = a->GetType() == 0x10 ? b : a;
        void* tfirst = a->GetType() == 0x10 ? ta : tb;
        void* tsecond = a->GetType() == 0x10 ? tb : ta;
        result = fn_7100d5283c(self, first, tfirst, second, tsecond, sink, flags | (a->GetType() != 0x10) << 1);
        break;
    }
    case 0x14: {
        UnkShape* first = a->GetType() == 0x10 ? a : b;
        UnkShape* second = a->GetType() == 0x10 ? b : a;
        void* tfirst = a->GetType() == 0x10 ? ta : tb;
        void* tsecond = a->GetType() == 0x10 ? tb : ta;
        result = fn_7100d52bd0(self, first, tfirst, second, tsecond, sink, flags | (a->GetType() != 0x10) << 1);
        break;
    }
    case 0x18: {
        UnkShape* first = a->GetType() == 0x10 ? a : b;
        UnkShape* second = a->GetType() == 0x10 ? b : a;
        void* tfirst = a->GetType() == 0x10 ? ta : tb;
        void* tsecond = a->GetType() == 0x10 ? tb : ta;
        result = fn_7100d5244c(self, first, tfirst, second, tsecond, sink, flags | (a->GetType() != 0x10) << 1);
        break;
    }
    case 0x20: {
        UnkShape* first = a->GetType() == 0x10 ? a : b;
        UnkShape* second = a->GetType() == 0x10 ? b : a;
        void* tfirst = a->GetType() == 0x10 ? ta : tb;
        void* tsecond = a->GetType() == 0x10 ? tb : ta;
        result = QueryCollections(first, tfirst, second, tsecond, sink, flags | (a->GetType() != 0x10) << 1);
        break;
    }
    }
    return result;
}

// The oriented shape `a` placed in b's frame (moved by the difference of the translations and turned
// by a's transform; fn_7100d53784 also turns it by b's), tested against b's geometry, and the points
// found reported through fn_7100d53b2c at b's translation, halfway between the two in z. The tests
// differ per shape pair. The first argument is passed through to fn_7100d53b2c, which ignores it.
UnkColliderResult fn_7100d5337c(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    f32 dx = xa->m[0][3] - xb->m[0][3];
    f32 dy = xa->m[1][3] - xb->m[1][3];
    UnkPlacement2D local = a->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    UnkContactBuffer<2> buf;
    buf.count = 0;
    fn_7100127bb0(reinterpret_cast<const UnkOrientedBox2D*>(&local), static_cast<const UnkSegment2D*>(Geometry(b)),
                  reinterpret_cast<UnkContactList2D*>(&buf), !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

UnkColliderResult fn_7100d534d0(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    f32 dx = xa->m[0][3] - xb->m[0][3];
    f32 dy = xa->m[1][3] - xb->m[1][3];
    UnkPlacement2D local = a->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    UnkContactBuffer<8> buf;
    buf.count = 0;
    fn_7100127fc0(&local, Geometry(b), &buf, !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

UnkColliderResult fn_7100d53624(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    f32 dx = xa->m[0][3] - xb->m[0][3];
    f32 dy = xa->m[1][3] - xb->m[1][3];
    UnkPlacement2D local = a->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    UnkContactBuffer<8> buf;
    buf.count = 0;
    fn_7100128da0(&local, CircleAtOrigin(*static_cast<const f32*>(Geometry(b))), &buf, !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

UnkColliderResult fn_7100d53784(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    f32 dx = xa->m[0][3] - xb->m[0][3];
    f32 dy = xa->m[1][3] - xb->m[1][3];
    UnkPlacement2D local = a->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    const void* geom = Geometry(b);
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xb).z + local.angle);
    UnkContactBuffer<8> buf;
    buf.count = 0;
    fn_7100128810(&local, static_cast<const UnkPlacement2D*>(geom), &buf, !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

UnkColliderResult fn_7100d538fc(UnkShapeTester_A5_b68* self, UnkOrientedShape* a, void* ta, UnkShape* b, void* tb, UnkContactSink* sink,
                         u16 flags) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    f32 dx = xa->m[0][3] - xb->m[0][3];
    f32 dy = xa->m[1][3] - xb->m[1][3];
    UnkPlacement2D local = a->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    UnkContactBuffer<8> buf;
    buf.count = 0;
    fn_7100129360(&local, Geometry(b), &buf, !(flags & 1));
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, ta, b, tb, sink, &offset, flags);
}

UnkColliderResult fn_7100d53b2c(UnkShapeTester_A5_b68*, const UnkContactSpan* points, UnkShape* a, void* ta, UnkShape* b, void* tb,
                         UnkContactSink* sink, const Vector3* offset, u16 flags) {
    base::global::CRntVector<UnkContactPoint> kept(0xf);
    u32 n = (u32)points->count;
    kept.Reserve(n);
    if (!(flags & 4)) {
        for (u32 i = 0; i < n; ++i) {
            UnkContactPoint* p = &points->data[i];
            UnkColliderResult keep = MakeContact(1);
            if (a && a->field_0x50)
                keep = a->field_0x50(a->field_0x48, a, ta, b, tb, p);
            if (b && b->field_0x50)
                keep = b->field_0x50(b->field_0x48, b, tb, a, ta, p);
            if (keep.bits & 1)
                fn_7100d574c4(&kept, p);
        }
    }
    UnkContactSpan span = {kept.data, kept.count};
    UnkColliderResult result = fn_7100d53d24(&span, offset, flags, sink);
    kept.Free();
    return result;
}

// What the sink receives for a point: the point moved by the offset, its two vectors swapped when bit 1 of
// `flags` is set, bit 3 set in its own flags.
static inline UnkContactHit HitFor(UnkContactPoint point, const Vector3& offset, u16 flags) {
    if (flags & 2)
        std::swap(point.field_0xc, point.field_0x18);
    return UnkContactHit(-1, point.pos + offset, point.field_0xc, point.field_0x18, point.field_0x24, point.flags | 8);
}

UnkColliderResult fn_7100d53d24(const UnkContactSpan* points, const Vector3* offset, u16 flags, UnkContactSink* sink) {
    UnkColliderResult result = NoContact();
    if (!sink) {
        if (points->count != 0)
            result.bits = 3;
        return result;
    }
    for (u64 i = 0; !(result.bits & 2) && i < points->count; ++i) {
        result.bits |= sink->vf_0x10(HitFor(points->data[i], *offset, flags)).bits;
    }
    return result;
}

UnkColliderResult fn_7100d54020(UnkNoContext, UnkContactPoint point, UnkShape* a, void* ta, UnkShape* b, void* tb,
                         UnkContactSink* sink, const Vector3* offset, void* extra, u16 flags) {
    UnkColliderResult result = MakeContact(1);
    if (!(flags & 4)) {
        if (a && a->field_0x70)
            result = a->field_0x70(a->field_0x68, a, ta, b, tb, &point, extra, offset);
        if (b && (result.bits & 1) && b->field_0x70)
            result = b->field_0x70(b->field_0x68, b, tb, a, ta, &point, extra, offset);
        if (!(result.bits & 1))
            return result;
    }
    result = sink ? sink->vf_0x10(HitFor(point, *offset, flags)) : MakeContact(3);
    return result;
}

typedef UnkColliderResult (*UnkCollectionPairFn)(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink,
                                          u16 options);
UnkColliderResult fn_7100d656a0(UnkShape* self, const UnkShape8Geometry* shape, const CVector3D* dir, UnkLocalQuery* query);
UnkColliderResult fn_7100d65200(UnkShape* self, const UnkBox2D* shape, const CVector3D* dir, UnkLocalQuery* query);
UnkColliderResult fn_7100d64d3c(UnkShape* self, const UnkCircle2D* shape, const CVector3D* dir, UnkLocalQuery* query);

// The shape `a` (with its transform) against the polygon collection `b`: the shape is moved into
// b's frame and queried along the direction `x5` (reversed when the pair is swapped). With `flag`,
// the contacts of the pair handler `Pair` (b first) come first.
template <class G, class Placer, UnkCollectionPairFn Pair,
          UnkColliderResult (*Query)(UnkShape*, const G*, const CVector3D*, UnkLocalQuery*)>
static inline UnkColliderResult QueryCollection(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5,
                                         void* x6, bool swapped, bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    const base::math::CVector2D* d = static_cast<const base::math::CVector2D*>(x5);
    UnkColliderResult result = NoContact();
    if (flag)
        result = Pair(self, b, tb, a, ta, x6, 6);
    Vector3 pa = xa->GetTranslation();
    Vector3 pb = xb->GetTranslation();
    G local = Placer::Placed(a, pa.x - pb.x, pa.y - pb.y);
    f32 dir_y = d->y;
    f32 dir_x = d->x;
    CVector3D dir = MakeVec3(dir_x, dir_y, 0.0f);
    if (swapped)
        dir = -dir;
    UnkLocalQuery query(MakeVec3(xb->m[0][3], xb->m[1][3], (xa->m[2][3] + xb->m[2][3]) * 0.5f), Geometry(b), x6);
    result = Merge(result, Query(b, &local, &dir, &query));
    return result;
}

UnkColliderResult fn_7100d54a08(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6,
                         bool swapped, bool flag) {
    return QueryCollection<UnkShape8Geometry, UnkShape8Geometry, fn_7100d5244c, fn_7100d656a0>(self, a, ta, b, tb, x5,
                                                                                               x6, swapped, flag);
}

UnkColliderResult fn_7100d54bc0(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6,
                         bool swapped, bool flag) {
    return QueryCollection<UnkBox2D, UnkBox2D, fn_7100d52bd0, fn_7100d65200>(self, a, ta, b, tb, x5, x6, swapped, flag);
}

UnkColliderResult fn_7100d54d78(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6,
                         bool swapped, bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    const base::math::CVector2D* d = static_cast<const base::math::CVector2D*>(x5);
    UnkColliderResult result = NoContact();
    if (flag)
        result = fn_7100d5283c(self, b, tb, a, ta, x6, 6);
    Vector3 pa = xa->GetTranslation();
    Vector3 pb = xb->GetTranslation();
    UnkCircle2D local = CircleAtOrigin(*static_cast<const f32*>(Geometry(a)));
    MoveBy(&local, pa.x - pb.x, pa.y - pb.y);
    f32 dir_y = d->y;
    f32 dir_x = d->x;
    CVector3D dir = MakeVec3(dir_x, dir_y, 0.0f);
    if (swapped)
        dir = -dir;
    UnkLocalQuery query(MakeVec3(xb->m[0][3], xb->m[1][3], (xa->m[2][3] + xb->m[2][3]) * 0.5f), Geometry(b), x6);
    result = Merge(result, fn_7100d64d3c(b, &local, &dir, &query));
    return result;
}

bool fn_710012f6a0(const void* b, void* x5, const UnkCircle2D* a, UnkContactPoint* out);
bool fn_710012d6b0(const void* b, void* x5, const UnkBox2D* a, UnkContactPoint* out);

// The shape `a` placed in b's frame against b's contact point set (`SetTest`), reported through
// fn_7100d53b2c.
template <class G, class Placer, class SetTest>
static inline UnkColliderResult TestSet(UnkShapeTester_A5_b68* self, UnkShape* a, const Transform* ta, UnkShape* b, const Transform* tb,
                                 UnkContactSink* sink, u16 flags, SetTest test) {
    Vector3 pa = ta->GetTranslation();
    Vector3 pb = tb->GetTranslation();
    G local = Placer::Placed(a, pa.x - pb.x, pa.y - pb.y);
    UnkContactBuffer<2> buf;
    buf.count = 0;
    test(&local, Geometry(b), &buf);
    Vector3 offset = tb->GetTranslation();
    offset.z = (ta->m[2][3] + offset.z) * 0.5f;
    UnkContactSpan span = {buf.points, buf.count};
    return fn_7100d53b2c(self, &span, a, (void*)ta, b, (void*)tb, sink, &offset, flags);
}

// The shape `a` against a type-1 shape `b`: with `flag`, b's point set against `a` first (FlagSet);
// then the single contact point of the pair along `x5` (Test, or TestReversed with the arguments the
// other way round when the pair is swapped).
template <class G, class Placer, class FlagSet, class Test, class TestReversed>
static inline UnkColliderResult TestSingle(UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6, bool swapped,
                                    bool flag, FlagSet flag_set, Test test, TestReversed test_reversed) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    UnkColliderResult result = NoContact();
    if (flag)
        result = flag_set(xa, xb, sink);
    Vector3 pa = xa->GetTranslation();
    Vector3 pb = xb->GetTranslation();
    G local = Placer::Placed(a, pa.x - pb.x, pa.y - pb.y);
    UnkContactPoint point{};
    bool found = swapped ? test_reversed(Geometry(b), x5, &local, &point) : test(&local, x5, Geometry(b), &point);
    if (found) {
        Vector3 offset(xb->m[0][3], xb->m[1][3], (xa->m[2][3] + xb->m[2][3]) * 0.5f);
        result = Merge(result, sink ? sink->vf_0x10(HitFor(point, offset, 0)) : MakeContact(3));
    }
    return result;
}

// The circle `a` against the type-1 shape `b`; the flag pass places the circle at b's own position.
UnkColliderResult fn_7100d54f28(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6,
                         bool swapped, bool flag) {
    return TestSingle<UnkCircle2D, UnkPlacedCircle>(
        a, ta, b, tb, x5, x6, swapped, flag,
        [self, a, b](const Transform*, const Transform* xb, UnkContactSink* sink) {
            return TestSet<UnkCircle2D, UnkPlacedCircle>(
                self, a, xb, b, xb, sink, 6, [](const UnkCircle2D* p, const void* g, UnkContactBuffer<2>* out) {
                    fn_71001271d0(g, p, out, true);
                });
        },
        fn_710012f260, fn_710012f6a0);
}

// The box `a` against the type-1 shape `b`.
UnkColliderResult fn_7100d551c8(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6,
                         bool swapped, bool flag) {
    return TestSingle<UnkBox2D, UnkBox2D>(
        a, ta, b, tb, x5, x6, swapped, flag,
        [self, a, b](const Transform* xa, const Transform* xb, UnkContactSink* sink) {
            return TestSet<UnkBox2D, UnkBox2D>(self, a, xa, b, xb, sink, 4,
                                               [](const UnkBox2D* p, const void* g, UnkContactBuffer<2>* out) {
                                                   fn_7100128510(p, static_cast<const UnkSegment2D*>(g), out, true);
                                               });
        },
        [](const UnkBox2D* p, void* x5, const void* g, UnkContactPoint* out) {
            return fn_710012ce70(p, *static_cast<const UnkVec2Result*>(x5), static_cast<const UnkSegment2D*>(g),
                                 reinterpret_cast<UnkContact2D*>(out));
        },
        fn_710012d6b0);
}

bool fn_710012d960(const UnkSegment2D* segment, const base::math::CVector2D* delta, const UnkOrientedBox2D* box,
                   UnkContact2D* out);

// The oriented shape `a` (type 0x40) against the type-1 shape `b`. The single contact point is
// reported to the sink, but its result is dropped: only the flag pass's result is returned.
UnkColliderResult fn_7100d55484(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6,
                         bool swapped, bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkOrientedShape* oa = static_cast<UnkOrientedShape*>(a);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    UnkColliderResult result = NoContact();
    if (flag)
        result = fn_7100d5337c(self, oa, ta, b, tb, sink, 4);
    f32 dx = xa->m[0][3] - xb->m[0][3];
    f32 dy = xa->m[1][3] - xb->m[1][3];
    UnkPlacement2D local = oa->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    const UnkSegment2D* segment = static_cast<const UnkSegment2D*>(Geometry(b));
    UnkContactPoint point{};
    bool found = swapped
                     ? fn_710012d960(
                           segment, static_cast<const base::math::CVector2D*>(x5),
                           reinterpret_cast<const UnkOrientedBox2D*>(&local), reinterpret_cast<UnkContact2D*>(&point))
                     : fn_710012d770(&local, static_cast<const base::math::CVector2D*>(x5), segment,
                                     reinterpret_cast<UnkContact2D*>(&point));
    if (found) {
        Vector3 offset(xb->m[0][3], xb->m[1][3], (xa->m[2][3] + xb->m[2][3]) * 0.5f);
        UnkColliderResult dropped = sink ? sink->vf_0x10(HitFor(point, offset, 0)) : MakeContact(3);
        (void)dropped;
    }
    return result;
}

// The box `a` against the box `b`: with `flag`, the point set of the pair first, each point through
// fn_7100d54020 until the sink asks to stop; then the single contact point along `x5`.
UnkColliderResult fn_7100d556d0(UnkNoContext, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6, bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    UnkColliderResult result = NoContact();
    base::math::CVector2D pa = Position2D(xa);
    base::math::CVector2D pb = Position2D(xb);
    UnkBox2D local = UnkBox2D::Placed(a, pa.x - pb.x, pa.y - pb.y);
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    if (flag) {
        UnkContactBuffer<4> buf;
        buf.count = 0;
        if (fn_710012b330(&local, Geometry(b), &buf, true)) {
            for (u32 i = 0; !(result.bits & 2) && i < buf.count; ++i)
                result =
                    Merge(result, fn_7100d54020(UnkNoContext(), buf.points[i], a, ta, b, tb, sink, &offset, x5, 0));
        }
    }
    UnkContactPoint point{};
    if (fn_710012dbd0(&local, x5, Geometry(b), &point))
        result = Merge(result, fn_7100d54020(UnkNoContext(), point, a, ta, b, tb, sink, &offset, x5, 0));
    return result;
}

// The circle `a` against the circle `b`, as fn_7100d556d0 (b as a circle at the origin).
UnkColliderResult fn_7100d55920(UnkNoContext, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6, bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    const f32* radius = static_cast<const f32*>(Geometry(b));
    UnkColliderResult result = NoContact();
    base::math::CVector2D pa = Position2D(xa);
    base::math::CVector2D pb = Position2D(xb);
    UnkCircle2D local = CircleAtOrigin(*static_cast<const f32*>(Geometry(a)));
    MoveBy(&local, pa.x - pb.x, pa.y - pb.y);
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    if (flag) {
        UnkContactBuffer<2> buf;
        buf.count = 0;
        if (fn_7100127720(&local, CircleAtOrigin(*radius), &buf, true)) {
            for (u32 i = 0; !(result.bits & 2) && i < buf.count; ++i)
                result =
                    Merge(result, fn_7100d54020(UnkNoContext(), buf.points[i], a, ta, b, tb, sink, &offset, x5, 0));
        }
    }
    UnkContactPoint point{};
    if (fn_710012dd70(&local, x5, CircleAtOrigin(*radius), &point))
        result = Merge(result, fn_7100d54020(UnkNoContext(), point, a, ta, b, tb, sink, &offset, x5, 0));
    return result;
}

// The circle `a` against the box `b`: with `flag`, b's point set against the circle first, reported
// the other way round (b first); then the single contact point along `x5`, tested the other way
// round when the pair is swapped.
UnkColliderResult fn_7100d55b80(UnkNoContext, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6, bool swapped,
                         bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    UnkColliderResult result = NoContact();
    base::math::CVector2D pa = Position2D(xa);
    base::math::CVector2D pb = Position2D(xb);
    UnkCircle2D local = CircleAtOrigin(*static_cast<const f32*>(Geometry(a)));
    MoveBy(&local, pa.x - pb.x, pa.y - pb.y);
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    if (flag) {
        UnkContactBuffer<8> buf;
        buf.count = 0;
        if (fn_7100126bf0(Geometry(b), &local, &buf, true)) {
            for (u32 i = 0; !(result.bits & 2) && i < buf.count; ++i)
                result =
                    Merge(result, fn_7100d54020(UnkNoContext(), buf.points[i], b, tb, a, ta, sink, &offset, x5, 2));
        }
    }
    UnkContactPoint point{};
    const UnkBox2D* box = static_cast<const UnkBox2D*>(Geometry(b));
    const UnkVec2Result* delta = static_cast<const UnkVec2Result*>(x5);
    UnkContact2D* out = reinterpret_cast<UnkContact2D*>(&point);
    bool found = swapped ? fn_710012e5c0(box, delta, &local, out) : fn_710012deb0(&local, delta, box, out);
    if (found)
        result = Merge(result, fn_7100d54020(UnkNoContext(), point, a, ta, b, tb, sink, &offset, x5, 0));
    return result;
}

bool fn_710012e400(const UnkCircle2D& b, void* x5, const UnkPlacement2D* a, UnkContactPoint* out);

// The oriented shape `a` (type 0x40) against the circle `b`: with `flag`, the point set of the pair
// (fn_7100128da0) first; then, unless the pair is swapped, the single contact point along `x5`.
UnkColliderResult fn_7100d55df4(UnkNoContext, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6, bool swapped,
                         bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkOrientedShape* oa = static_cast<UnkOrientedShape*>(a);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    const f32* radius = static_cast<const f32*>(Geometry(b));
    UnkColliderResult result = NoContact();
    f32 dx = xa->m[0][3] - xb->m[0][3];
    f32 dy = xa->m[1][3] - xb->m[1][3];
    UnkPlacement2D local = oa->placement;
    local.center.x = dx + local.center.x;
    local.center.y = dy + local.center.y;
    SetOBox2DAngleAndRebuildAxes(&local, fn_7100076acc(xa).z + local.angle);
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    if (flag) {
        UnkContactBuffer<8> buf;
        buf.count = 0;
        if (fn_7100128da0(&local, CircleAtOrigin(*radius), &buf, true)) {
            for (u32 i = 0; !(result.bits & 2) && i < buf.count; ++i)
                result =
                    Merge(result, fn_7100d54020(UnkNoContext(), buf.points[i], a, ta, b, tb, sink, &offset, x5, 0));
        }
    }
    UnkContactPoint point{};
    if (!swapped && fn_710012e400(CircleAtOrigin(*radius), x5, &local, &point))
        result = Merge(result, fn_7100d54020(UnkNoContext(), point, a, ta, b, tb, sink, &offset, x5, 0));
    return result;
}

bool fn_710012ed30(const UnkShape8Geometry* a, void* x5, const void* b, UnkContactPoint* out);
bool fn_710012efb0(const void* b, void* x5, const UnkShape8Geometry* a, UnkContactPoint* out);

// The type-8 shape `a` against the box `b`: with `flag`, the box placed in a's frame against a's own
// geometry first, reported the other way round (b first); then the single contact point along `x5`,
// tested the other way round when the pair is swapped.
UnkColliderResult fn_7100d560bc(UnkNoContext, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6, bool swapped,
                         bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    UnkColliderResult result = NoContact();
    base::math::CVector2D pa = Position2D(xa);
    base::math::CVector2D pb = Position2D(xb);
    f32 dx = pa.x - pb.x;
    f32 dy = pa.y - pb.y;
    UnkShape8Geometry local = UnkShape8Geometry::Placed(a, dx, dy);
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    if (flag) {
        UnkContactBuffer<4> buf;
        buf.count = 0;
        const UnkBox2D* g = static_cast<const UnkBox2D*>(Geometry(b));
        UnkBox2D other = UnkBox2D::Make(g->min_x - dx, g->min_y - dy, g->max_x - dx, g->max_y - dy);
        if (fn_7100129ff0(&other, static_cast<const UnkShape8Geometry*>(Geometry(a)), &buf, true)) {
            for (u32 i = 0; !(result.bits & 2) && i < buf.count; ++i)
                result =
                    Merge(result, fn_7100d54020(UnkNoContext(), buf.points[i], b, tb, a, ta, sink, &offset, x5, 2));
        }
    }
    UnkContactPoint point{};
    bool found =
        swapped ? fn_710012efb0(Geometry(b), x5, &local, &point) : fn_710012ed30(&local, x5, Geometry(b), &point);
    if (found)
        result = Merge(result, fn_7100d54020(UnkNoContext(), point, a, ta, b, tb, sink, &offset, x5, 0));
    return result;
}

bool fn_710012eb40(const UnkShape8Geometry* a, void* x5, const UnkCircle2D& b, UnkContactPoint* out);
bool fn_710012ec40(const UnkCircle2D& b, void* x5, const UnkShape8Geometry* a, UnkContactPoint* out);

// The type-8 shape `a` against the circle `b`, as fn_7100d560bc.
UnkColliderResult fn_7100d5635c(UnkNoContext, UnkShape* a, void* ta, UnkShape* b, void* tb, void* x5, void* x6, bool swapped,
                         bool flag) {
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkContactSink* sink = static_cast<UnkContactSink*>(x6);
    const f32* radius = static_cast<const f32*>(Geometry(b));
    UnkColliderResult result = NoContact();
    base::math::CVector2D pa = Position2D(xa);
    base::math::CVector2D pb = Position2D(xb);
    f32 dx = pa.x - pb.x;
    f32 dy = pa.y - pb.y;
    UnkShape8Geometry local = UnkShape8Geometry::Placed(a, dx, dy);
    Vector3 offset = xb->GetTranslation();
    offset.z = (xa->m[2][3] + xb->m[2][3]) * 0.5f;
    if (flag) {
        UnkContactBuffer<4> buf;
        buf.count = 0;
        UnkCircle2D other = CircleAtOrigin(*radius);
        other.x = other.x - dx;
        other.y = other.y - dy;
        if (fn_710012a9a0(&other, static_cast<const UnkShape8Geometry*>(Geometry(a)), &buf, true)) {
            for (u32 i = 0; !(result.bits & 2) && i < buf.count; ++i)
                result =
                    Merge(result, fn_7100d54020(UnkNoContext(), buf.points[i], b, tb, a, ta, sink, &offset, x5, 2));
        }
    }
    UnkContactPoint point{};
    bool found = swapped ? fn_710012ec40(CircleAtOrigin(*radius), x5, &local, &point)
                         : fn_710012eb40(&local, x5, CircleAtOrigin(*radius), &point);
    if (found)
        result = Merge(result, fn_7100d54020(UnkNoContext(), point, a, ta, b, tb, sink, &offset, x5, 0));
    return result;
}
