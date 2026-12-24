// Unit 2509 (collision contacts): a polygon collection shape against a capsule shape. The capsule is
// moved into the collection's frame and run through the collection's tree; when that finds nothing,
// each polygon is tried by its first vertex (inside the capsule?) and by its outline around the
// capsule. Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkContactSink.h"
#include "game/UnkPoint2D_d52bd0.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/CShape.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

struct UnkShapeTester_A5_b68;
struct UnkShape;
struct UnkShape10;
struct UnkShape8Geometry;
struct UnkLocalQuery;
struct UnkEntry;
struct UnkPolygonCollectionShape_b42a3;
struct UnkCapsuleShape2D;
struct UnkShapeDelta2D;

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
struct UnkPolygon_d5244c {
    const UnkPoint2D_d52bd0* points;
    u8 pad_0x8[0x20];
    f32 height;  // 0x28
    u8 field_0x2c;
    u8 pad_0x2d[0x1b];
};
static_assert(sizeof(UnkPolygon_d5244c) == 0x48, "UnkPolygon layout");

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

extern char g_unk_7101aa8970[];  // CCapsuleShape2D's vtable

// The query the collection runs for a shape placed in its frame: where to report the points, the
// collection's polygons and the sink.
struct UnkLocalQuery_d5244c {
    const void* vtable;
    base::math::Vector3 offset;
    u16 flags;
    const void* polygons;
    UnkContactSink* sink;

    UnkLocalQuery_d5244c(const base::math::Vector3& o, u16 f, const void* p, UnkContactSink* s)
        : vtable(g_unk_7101aa8870 + 0x10), offset(o), flags(f), polygons(p), sink(s) {}

    // One polygon reported at `at` (moved by the query's offset and lifted to the middle of the
    // polygon's height); 1 without a sink.
    UnkColliderResult Report(s32 id, const base::math::Vector3& at, const UnkPolygon_d5244c& poly) {
        if (sink) {
            return sink->vf_0x10(
                UnkContactHit(id, at + offset + base::math::Vector3(0.0f, 0.0f, poly.height * 0.5f)));
        }
        return MakeContact(1);
    }
};

struct UnkCapsule_d5244c;
void fn_7100d6025c(UnkCapsuleShape2D* self, const UnkShapeDelta2D* delta);
bool fn_7100d60284(const UnkCapsule_d5244c* self, const UnkPoint2D_d52bd0* point);
base::math::Vector3 fn_7100d6c31c(const UnkCapsule_d5244c* self);

struct UnkShapeBase_d5244c {
    const void* vtable;
    u8 pad_0x8[0xa0];
};

// The capsule shape (type 8): the base shape, then its centre, two extents and a flag.
struct UnkCapsule_d5244c : UnkShapeBase_d5244c {
    f32 x, y;  // 0xa8
    f32 field_0xb0, field_0xb4;
    u8 field_0xb8;

    UnkCapsule_d5244c(const UnkCapsule_d5244c& o) {
        fn_7100d6c0e4(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this),
                      reinterpret_cast<const UnkPolygonCollectionShape_b42a3*>(&o));
        vtable = g_unk_7101aa8970 + 0x10;
        x = o.x;
        y = o.y;
        field_0xb0 = o.field_0xb0;
        field_0xb4 = o.field_0xb4;
        field_0xb8 = o.field_0xb8;
    }
    ~UnkCapsule_d5244c() { fn_7100d6006c(this); }

    void Move(const UnkPoint2D_d52bd0& delta) {
        fn_7100d6025c(reinterpret_cast<UnkCapsuleShape2D*>(this), reinterpret_cast<const UnkShapeDelta2D*>(&delta));
    }
    bool Contains(const UnkPoint2D_d52bd0& point) const { return fn_7100d60284(this, &point); }
    base::math::Vector3 Anchor() const { return fn_7100d6c31c(this); }
};

struct UnkPolygonList_d5244c {
    UnkPolygon_d5244c* data;
    u32 count;

    UnkPolygon_d5244c* begin() const { return data; }
    UnkPolygon_d5244c* end() const { return data + count; }
};

struct UnkCollectionShape_d5244c {
    u8 pad_0x0[0x98];
    u8 field_0x98;
    u8 pad_0x99[0xf];
    UnkPolygonList_d5244c polygons;  // 0xa8
};

UnkColliderResult fn_7100d63c74(UnkShape10* self, const UnkShape8Geometry* shape, UnkLocalQuery* query, bool flag);

// CLEANUP(steering): barrier: keeps the option test apart from the result's
UnkColliderResult fn_7100d5244c(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u32 x6) {
    UnkCollectionShape_d5244c* collection = reinterpret_cast<UnkCollectionShape_d5244c*>(a);
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkColliderResult result = NoContact();
    // The option bits (bit 0: only what the tree finds is wanted). The original seems to receive them
    // as a small type of their own; the shared declaration of this function passes a u32.
    u16 options = x6;
    // keeps the option bits a 16-bit value, so their test stays apart from the result's
    asm("" : "+r"(options));

    // The capsule, moved to where the collection sees it.
    const base::math::Vector3 pa = xa->GetTranslation();
    const base::math::Vector3 pb = xb->GetTranslation();
    const f32 dx = pa.x - pb.x, dy = pa.y - pb.y;
    UnkCapsule_d5244c local(*reinterpret_cast<const UnkCapsule_d5244c*>(b));
    local.Move(UnkPoint2D_d52bd0(-dx, -dy));

    // Contacts are reported around the collection's position, halfway between the two in depth.
    base::math::Vector3 origin = xa->GetTranslation();
    origin.z = (origin.z + xb->GetTranslation().z) * 0.5f;
    UnkLocalQuery_d5244c query(origin, options, &collection->polygons, static_cast<UnkContactSink*>(sink));
    result = fn_7100d63c74(reinterpret_cast<UnkShape10*>(collection), reinterpret_cast<const UnkShape8Geometry*>(&local.x),
                           reinterpret_cast<UnkLocalQuery*>(&query), false);
    if (!(options & 1) && !(result.bits & 3)) {
        u32 index = 0;
        for (UnkPolygon_d5244c* poly = collection->polygons.begin(); poly != collection->polygons.end();
             ++poly, ++index) {
            if (local.Contains(UnkPoint2D_d52bd0(*poly->points))) {
                if (!sink)
                    return MakeContact(3);
                base::math::Vector3 at = ToVec3(*poly->points) + origin;
                result.bits = query.Report(index << 16, at, *poly).bits | result.bits;
            } else if (collection->field_0x98 && poly->field_0x2c &&
                       fn_7100116de0(reinterpret_cast<UnkEntry*>(poly), &local.x, 1, 1, 1.0f)) {
                if (!sink)
                    return MakeContact(3);
                base::math::Vector3 at = local.Anchor() + origin;
                result.bits = query.Report(index << 16, at, *poly).bits | result.bits;
                break;
            }
        }
    }
    return result;
}
