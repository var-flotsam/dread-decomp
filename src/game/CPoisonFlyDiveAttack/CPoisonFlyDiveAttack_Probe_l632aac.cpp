// CPoisonFlyDiveAttack's unit: probes the collision tree along the dive direction (100 units from the
// owner's position) and, on a hit, gives the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkHitObject_l632aac : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l632aac {
    UnkHitObject_l632aac* ptr;

    UnkHitRef_l632aac() : ptr(nullptr) {}
    ~UnkHitRef_l632aac() {
        if (UnkHitObject_l632aac* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l632aac& operator=(const UnkHitRef_l632aac& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_l632aac {
    f32 x, y, z;

    UnkHitVec_l632aac(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l632aac& operator=(const UnkHitVec_l632aac& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two
// vectors and flags.
struct UnkHit_l632aac {
    UnkHitRef_l632aac object;
    UnkHitRef_l632aac field_0x8;
    s32 id;
    UnkHitVec_l632aac point;
    UnkHitVec_l632aac field_0x20;
    UnkHitVec_l632aac normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l632aac()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l632aac& operator=(const UnkHit_l632aac& o) {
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
static_assert(sizeof(UnkHit_l632aac) == 0x48, "UnkHit_l632aac layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l632aac {
    void** vtable;
    UnkHit_l632aac hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l632aac(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l632aac() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l632aac {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l632aac(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkTree;
struct UnkBox;

// The owner's transform: a 3x4 matrix whose last column is the position.
struct UnkDiveTransform_l632aac {
    u8 pad_0x0[0x38];
    f32 m[3][4];
};

struct UnkPoisonFlyDiveAttack_l632aac {
    u8 pad_0x0[8];
    UnkDiveTransform_l632aac* transform;
    u8 pad_0x10[0x38];
    CVector2D dir;
};

bool fn_7100632aac(UnkPoisonFlyDiveAttack_l632aac* self, UnkHit_l632aac* out_hit) {
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    const UnkDiveTransform_l632aac* xf = self->transform;
    f32 x = xf->m[0][3];
    f32 y = xf->m[1][3];
    UnkSegment_l632aac segment(CVector2D{x, y}, CVector2D{x + self->dir.x * 100.0f, y + self->dir.y * 100.0f});
    UnkSegmentQuery_l632aac query(CVector3D{x, y, xf->m[2][3]});
    if (!fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return false;
    *out_hit = query.hit;
    return true;
}
