// Unit 2509 (collision contacts): a polygon collection shape against a circle shape. The circle is
// placed in the collection's frame and run through the collection's tree; when that finds nothing,
// each polygon is tried by its first vertex and by its outline around the circle. Names and layouts are placeholders.
#include "game/UnkCircle2D.h"
#include "game/UnkContactSink.h"
#include "game/UnkPoint2D_d52bd0.h"
#include "game/UnkTU107.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

struct UnkShapeTester_A5_b68;
struct UnkShape;
struct UnkShape10;
struct UnkLocalQuery;
struct UnkEntry;
struct UnkCapsule2D;

struct UnkVisitResult_b0040;
extern "C" int __cxa_guard_acquire(u64*);
extern "C" void __cxa_guard_release(u64*);

static inline const UnkColliderResult& NoContact() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4780), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4780)) {
            reinterpret_cast<UnkColliderResult&>(g_unk_71726a4778).bits = 0;
            __cxa_guard_release(&g_unk_71726a4780);
        }
    }
    return reinterpret_cast<UnkColliderResult&>(g_unk_71726a4778);
}

static inline UnkColliderResult MakeContact(u32 value) {
    UnkColliderResult c;
    c.bits = value;
    return c;
}

// A 2D point on the collision plane as a 3D position.
static inline base::math::Vector3 ToVec3(const UnkPoint2D_d52bd0& p) {
    return base::math::Vector3(p.x, p.y, 0.0f);
}

// One polygon of the collection (0x48 bytes).
struct UnkPolygon_d5283c {
    const UnkPoint2D_d52bd0* points;
    u8 pad_0x8[0x20];
    f32 height;  // 0x28
    u8 field_0x2c;
    u8 pad_0x2d[0x1b];
};
static_assert(sizeof(UnkPolygon_d5283c) == 0x48, "UnkPolygon layout");

// What the sink receives: which polygon (index in the high half), where, and flags.
struct UnkContactHit {
    s32 id;
    base::math::Vector3 pos;
    base::math::Vector3 field_0x10;
    base::math::Vector3 field_0x1c;
    u32 field_0x28;
    u32 flags;

    UnkContactHit(s32 id_, const base::math::Vector3& pos_)
        : id(id_), pos(pos_), field_0x10(0.0f, 0.0f, 0.0f), field_0x1c(0.0f, 0.0f, 0.0f), field_0x28(0), flags(0x39) {}
    UnkContactHit(const UnkContactHit& o)
        : id(o.id), pos(o.pos), field_0x10(o.field_0x10), field_0x1c(o.field_0x1c), field_0x28(o.field_0x28),
          flags(o.flags) {}
};
static_assert(sizeof(UnkContactHit) == 0x30, "UnkContactHit layout");

extern char g_unk_7101aa8870[];  // the local query's vtable

// The query the collection runs for a shape placed in its frame.
struct UnkLocalQuery_d5283c {
    const void* vtable;
    base::math::Vector3 offset;
    u16 flags;
    const void* polygons;
    UnkContactSink* sink;

    UnkLocalQuery_d5283c(const base::math::Vector3& o, u16 f, const void* p, UnkContactSink* s)
        : vtable(g_unk_7101aa8870 + 0x10), offset(o), flags(f), polygons(p), sink(s) {}

    // One polygon reported at `at` (moved by the query's offset and lifted to the middle of the
    // polygon's height); 1 without a sink.
    UnkColliderResult Report(s32 id, const base::math::Vector3& at, const UnkPolygon_d5283c& poly) {
        if (sink) {
            return sink->vf_0x10(
                UnkContactHit(id, at + offset + base::math::Vector3(0.0f, 0.0f, poly.height * 0.5f)));
        }
        return MakeContact(1);
    }
};

// The circle shape: the base shape, then its radius.
struct UnkCircleShape_d5283c {
    u8 pad_0x0[0xa8];
    f32 radius;  // 0xa8
};

struct UnkPolygonList_d5283c {
    UnkPolygon_d5283c* data;
    u32 count;

    UnkPolygon_d5283c* begin() const { return data; }
    UnkPolygon_d5283c* end() const { return data + count; }
};

struct UnkCollectionShape_d5283c {
    u8 pad_0x0[0x98];
    u8 field_0x98;
    u8 pad_0x99[0xf];
    UnkPolygonList_d5283c polygons;  // 0xa8
};

// Whether the circle holds `point` (tested on a copy of it).
inline bool CircleHolds_d5283c(const UnkCircle2D* circle, const UnkPoint2D_d52bd0& point) {
    UnkPoint2D_d52bd0 p = point;
    return fn_710010f838(circle, reinterpret_cast<const UnkCapsule2D*>(&p), 0.0f);
}

UnkColliderResult fn_7100d64088(UnkShape10* self, const UnkCircle2D* circle, UnkLocalQuery* query, bool flag);

UnkColliderResult fn_7100d5283c(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u32 x6) {
    UnkCollectionShape_d5283c* collection = reinterpret_cast<UnkCollectionShape_d5283c*>(a);
    const UnkCircleShape_d5283c* shape = reinterpret_cast<const UnkCircleShape_d5283c*>(b);
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkColliderResult result = NoContact();
    const u16 options = x6;

    // The circle sits at its shape's origin: move it to where the collection sees it.
    const base::math::Vector3 pa = xa->GetTranslation();
    const base::math::Vector3 pb = xb->GetTranslation();
    const f32 dx = pb.x - pa.x, dy = pb.y - pa.y;
    UnkCircle2D circle = {dx + 0.0f, dy + 0.0f, shape->radius};

    // Contacts are reported around the collection's position, halfway between the two in depth.
    base::math::Vector3 origin(pa.x, pa.y, (pa.z + pb.z) * 0.5f);
    UnkLocalQuery_d5283c query(origin, options, &collection->polygons, static_cast<UnkContactSink*>(sink));
    result = fn_7100d64088(reinterpret_cast<UnkShape10*>(collection), &circle, reinterpret_cast<UnkLocalQuery*>(&query),
                           false);
    // Bit 0 of the options: only what the tree finds is wanted.
    if (options & 1)
        return result;
    if (!(result.bits & 3)) {
        u32 index = 0;
        for (UnkPolygon_d5283c* poly = collection->polygons.begin(); poly != collection->polygons.end();
             ++poly, ++index) {
            if (CircleHolds_d5283c(&circle, *poly->points)) {
                if (!sink)
                    return MakeContact(3);
                base::math::Vector3 at = ToVec3(*poly->points) + origin;
                result.bits = query.Report(index << 16, at, *poly).bits | result.bits;
            } else if (collection->field_0x98 && poly->field_0x2c &&
                       fn_7100116de0(reinterpret_cast<UnkEntry*>(poly), &circle, 1, 1, 1.0f)) {
                if (!sink)
                    return MakeContact(3);
                base::math::Vector3 at = ToVec3(UnkPoint2D_d52bd0(circle.x, circle.y)) + origin;
                result.bits = query.Report(index << 16, at, *poly).bits | result.bits;
                break;
            }
        }
    }
    return result;
}
