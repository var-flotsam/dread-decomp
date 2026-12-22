// Unit 2510: queries the collision tree along the segment between two 3D points (flattened to 2D)
// and, on a hit, gives the hit. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A collision shape (0xc0 bytes) built from a segment and destroyed by fn_7100d69400.
struct UnkSegmentShape {
    u8 data[0xc0];
};

struct UnkHitObject_ld5b268 : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_ld5b268 {
    UnkHitObject_ld5b268* ptr;

    UnkHitRef_ld5b268() : ptr(nullptr) {}
    ~UnkHitRef_ld5b268() {
        if (UnkHitObject_ld5b268* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_ld5b268& operator=(const UnkHitRef_ld5b268& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_ld5b268 {
    f32 x, y, z;

    UnkHitVec_ld5b268(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_ld5b268& operator=(const UnkHitVec_ld5b268& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): two references, an id, three vectors and flags.
struct UnkHit_ld5b268 {
    UnkHitRef_ld5b268 object;
    UnkHitRef_ld5b268 field_0x8;
    s32 id;
    UnkHitVec_ld5b268 point;
    UnkHitVec_ld5b268 field_0x20;
    UnkHitVec_ld5b268 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_ld5b268()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_ld5b268& operator=(const UnkHit_ld5b268& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_ld5b268) == 0x48, "UnkHit_ld5b268 layout");

// The query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_ld5b268 {
    void** vtable;
    UnkHit_ld5b268 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_ld5b268(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_ld5b268() { vtable = g_unk_7101a20ed8 + 2; }
};

static inline void SetIdentity(base::math::Matrix44* m) {
    *m = base::math::Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

struct UnkMtx44;
struct UnkShape;

bool fn_7100d5b268(UnkTree* tree, u32 mask, const CVector3D* from, const CVector3D* to, UnkHit_ld5b268* out_hit) {
    UnkSegmentShape shape;
    {
        CVector2D start;
        fn_710007b430(&start, from);
        CVector2D end;
        fn_710007b430(&end, to);
        UnkSegment2D seg(start, end);
        fn_7100d693ac(&shape, &seg);
    }
    bool result;
    {
        UnkSegmentQuery_ld5b268 query(*from);
        base::math::Matrix44 identity;
        SetIdentity(&identity);
        result = QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&shape),
                                                               reinterpret_cast<const UnkMtx44*>(&identity), &query, 0);
        if (out_hit && result)
            *out_hit = query.hit;
    }
    fn_7100d69400(&shape);
    return result;
}
