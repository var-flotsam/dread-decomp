// Unit 2509 (collision contacts): a polygon collection shape against a 2D segment shape. The tree is
// tried first, then the segment's centre and each polygon's first vertex. Names and layouts are
// placeholders.
#include "game/UnkPoint2D_d52bd0.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CShape.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

struct UnkShapeTester_A5_b68;
struct UnkShape;
struct UnkShape10;
struct UnkSegment2D;
struct UnkLocalQuery;
struct UnkPolygonCollectionShape_b42a3;
struct UnkBoxShape2D_7100d69570;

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
struct UnkPolygon_d52fcc {
    const UnkPoint2D_d52bd0* points;
    u8 pad_0x8[0x20];
    f32 height;  // 0x28
    u8 pad_0x2c[0x1c];
};
static_assert(sizeof(UnkPolygon_d52fcc) == 0x48, "UnkPolygon layout");

// What the sink receives: which polygon (index in the high half, -1 for none), where, and flags.
struct UnkContactHit_d52fcc {
    s32 id;
    base::math::Vector3 pos;
    base::math::Vector3 field_0x10;
    base::math::Vector3 field_0x1c;
    u32 field_0x28;
    u32 flags;

    UnkContactHit_d52fcc(s32 id_, const base::math::Vector3& pos_, u32 flags_)
        : id(id_), pos(pos_), field_0x10(0.0f, 0.0f, 0.0f), field_0x1c(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(flags_) {}
    UnkContactHit_d52fcc(const UnkContactHit_d52fcc& o)
        : id(o.id), pos(o.pos), field_0x10(o.field_0x10), field_0x1c(o.field_0x1c), field_0x28(o.field_0x28),
          flags(o.flags) {}
};
static_assert(sizeof(UnkContactHit_d52fcc) == 0x30, "UnkContactHit_d52fcc layout");

struct UnkContactSink_d52fcc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkColliderResult vf_0x10(const UnkContactHit_d52fcc& hit);
};

extern char g_unk_7101aa8870[];  // the local query's vtable
extern char g_unk_7101aa8ce0[];  // the segment shape's vtable

// The query the collection runs for a shape placed in its frame: where to report the points, the
// collection's polygons and the sink.
struct UnkLocalQuery_d52fcc {
    const void* vtable;
    base::math::Vector3 offset;
    u16 flags;
    const void* polygons;
    UnkContactSink_d52fcc* sink;

    UnkLocalQuery_d52fcc(const base::math::Vector3& o, u16 f, const void* p, UnkContactSink_d52fcc* s)
        : vtable(g_unk_7101aa8870 + 0x10), offset(o), flags(f), polygons(p), sink(s) {}

    // One polygon reported at `at` (moved by the query's offset and lifted to the middle of the
    // polygon's height); 1 without a sink.
    UnkColliderResult Report(s32 id, const base::math::Vector3& at, const UnkPolygon_d52fcc& poly) {
        if (sink) {
            return sink->vf_0x10(
                UnkContactHit_d52fcc(id, at + offset + base::math::Vector3(0.0f, 0.0f, poly.height * 0.5f), 0x39));
        }
        return MakeContact(1);
    }
};

struct UnkSegmentShape_d52fcc;
void fn_7100d69570(UnkBoxShape2D_7100d69570* self, const f32* delta);
bool fn_7100d695b4(const UnkSegmentShape_d52fcc* self, const UnkPoint2D_d52bd0* point);

struct UnkShapeBase_d52fcc {
    const void* vtable;
    u8 pad_0x8[0xa0];
};

// The segment shape: the base shape, the segment's two ends, its cached length and a flag.
struct UnkSegmentShape_d52fcc : UnkShapeBase_d52fcc {
    f32 start_x, start_y;  // 0xa8
    f32 end_x, end_y;      // 0xb0
    f32 length;            // 0xb8
    u8 field_0xbc;

    UnkSegmentShape_d52fcc(const UnkSegmentShape_d52fcc& o) {
        fn_7100d6c0e4(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this),
                      reinterpret_cast<const UnkPolygonCollectionShape_b42a3*>(&o));
        vtable = g_unk_7101aa8ce0 + 0x10;
        start_x = o.start_x;
        start_y = o.start_y;
        end_x = o.end_x;
        end_y = o.end_y;
        length = -1.0f;
        field_0xbc = o.field_0xbc;
    }
    ~UnkSegmentShape_d52fcc() { fn_7100d69400(reinterpret_cast<UnkSegmentShape*>(this)); }

    void Move(const UnkPoint2D_d52bd0& delta) {
        fn_7100d69570(reinterpret_cast<UnkBoxShape2D_7100d69570*>(this), &delta.x);
    }
    bool Contains(const UnkPoint2D_d52bd0& point) const { return fn_7100d695b4(this, &point); }
    UnkPoint2D_d52bd0 Centre() const {
        return UnkPoint2D_d52bd0((start_x + end_x) * 0.5f, (start_y + end_y) * 0.5f);
    }
};

struct UnkPolygonList_d52fcc {
    UnkPolygon_d52fcc* data;
    u32 count;

    UnkPolygon_d52fcc* begin() const { return data; }
    UnkPolygon_d52fcc* end() const { return data + count; }
};

bool fn_71001247c8(const UnkPolygonList_d52fcc* polygons, const UnkPoint2D_d52bd0* point);

struct UnkCollectionShape_d52fcc {
    u8 pad_0x0[0x98];
    u8 field_0x98;
    u8 pad_0x99[0xf];
    UnkPolygonList_d52fcc polygons;  // 0xa8
};

UnkColliderResult fn_7100d636d8(UnkShape10* self, const UnkSegment2D* seg, UnkLocalQuery* query);

// Reports a point of no polygon in particular.
static inline void ReportAt(UnkContactSink_d52fcc* sink, const base::math::Vector3& at, UnkColliderResult& result) {
    result = sink->vf_0x10(UnkContactHit_d52fcc(-1, at, 0x38));
}

UnkColliderResult fn_7100d52fcc(UnkShapeTester_A5_b68* self, UnkShape* a, void* ta, UnkShape* b, void* tb, void* sink, u32 x6) {
    UnkCollectionShape_d52fcc* collection = reinterpret_cast<UnkCollectionShape_d52fcc*>(a);
    UnkContactSink_d52fcc* contacts = static_cast<UnkContactSink_d52fcc*>(sink);
    const Transform* xa = static_cast<const Transform*>(ta);
    const Transform* xb = static_cast<const Transform*>(tb);
    UnkColliderResult result = NoContact();
    // The option bits (bit 0: only what the tree finds is wanted).
    u16 options = x6;
    // CLEANUP(steering): barrier: keeps the option test apart from the result's
    asm("" : "+r"(options));

    // The segment, moved to where the collection sees it.
    const base::math::Vector3 pa = xa->GetTranslation();
    const base::math::Vector3 pb = xb->GetTranslation();
    const f32 dx = pa.x - pb.x, dy = pa.y - pb.y;
    UnkSegmentShape_d52fcc local(*reinterpret_cast<const UnkSegmentShape_d52fcc*>(b));
    local.Move(UnkPoint2D_d52bd0(-dx, -dy));

    // Contacts are reported around the collection's position, halfway between the two in depth.
    base::math::Vector3 origin = xa->GetTranslation();
    origin.z = (origin.z + xb->GetTranslation().z) * 0.5f;
    UnkLocalQuery_d52fcc query(origin, options, &collection->polygons, contacts);
    result = fn_7100d636d8(reinterpret_cast<UnkShape10*>(collection),
                           reinterpret_cast<const UnkSegment2D*>(&local.start_x),
                           reinterpret_cast<UnkLocalQuery*>(&query));
    if (!(options & 1) && !(result.bits & 3)) {
        if (collection->field_0x98) {
            const UnkPoint2D_d52bd0 centre = local.Centre();
            result = NoContact();
            if (fn_71001247c8(&collection->polygons, &centre)) {
                if (!contacts)
                    result.bits |= 3;
                else
                    ReportAt(contacts, ToVec3(centre) + origin, result);
            }
        }
        if (!(result.bits & 3)) {
            u32 index = 0;
            for (UnkPolygon_d52fcc* poly = collection->polygons.begin(); poly != collection->polygons.end();
                 ++poly, ++index) {
                if (local.Contains(UnkPoint2D_d52bd0(*poly->points))) {
                    if (!contacts)
                        return MakeContact(3);
                    base::math::Vector3 at = ToVec3(*poly->points) + origin;
                    result.bits = query.Report(index << 16, at, *poly).bits | result.bits;
                }
            }
        }
    }
    return result;
}
