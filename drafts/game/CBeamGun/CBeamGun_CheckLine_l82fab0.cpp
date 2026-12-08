// CBeamGun (unit 1298): checks the line from a point back along a direction by the gun's check
// distance; when asked, a hit in the collision tree on the plane shortens the line to that hit.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkActor;
struct UnkGun_b44a2;
struct UnkLineCheck_l82fab0;

void fn_71008350e0(UnkGun_b44a2* self, UnkActor* actor, f32* distance, bool* found);
bool fn_7100ecd1a4(UnkLineCheck_l82fab0* self, const CVector3D* from, const CVector3D* to);
extern char g_unk_7172725ea8[];

struct UnkBeamGun_l82fab0 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
};

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l82fab0 {
    base::RefCounted* ptr;

    UnkHitRef_l82fab0() : ptr(nullptr) {}
    ~UnkHitRef_l82fab0() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l82fab0 {
    f32 x, y, z;

    UnkHitVec_l82fab0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l82fab0 {
    UnkHitRef_l82fab0 object;
    UnkHitRef_l82fab0 field_0x8;
    s32 id;
    UnkHitVec_l82fab0 point;
    UnkHitVec_l82fab0 field_0x20;
    UnkHitVec_l82fab0 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l82fab0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l82fab0) == 0x48, "UnkCollisionHit_l82fab0 layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentHitQuery_l82fab0 {
    void** vtable;
    UnkCollisionHit_l82fab0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l82fab0(const CVector2D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = 0.0f;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l82fab0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l82fab0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l82fab0(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

bool fn_710082fab0(UnkBeamGun_l82fab0* self, const CVector3D* pos, const CVector3D* dir, UnkLineCheck_l82fab0* check,
                   bool useTree) {
    f32 distance = 0.0f;
    bool found = false;
    fn_71008350e0(reinterpret_cast<UnkGun_b44a2*>(g_unk_7172725ea8), self->actor, &distance, &found);
    const f32 dx = distance * dir->x;
    const f32 dy = distance * dir->y;
    const f32 dz = distance * dir->z;
    const f32 x = pos->x;
    const f32 y = pos->y;
    const f32 z = pos->z;
    CVector3D back;
    CVector3D start = {x, y, z};
    back = {x - dx, y - dy, z - dz};
    if (!found) {
        if (fn_7100ecd1a4(check, &back, &start))
            return true;
        return false;
    }

    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return false;
    CVector2D start2D;
    fn_710007b430(&start2D, &start);
    CVector2D back2D;
    fn_710007b430(&back2D, &back);
    UnkHitSegment_l82fab0 segment(start2D, back2D);
    UnkSegmentHitQuery_l82fab0 query(start2D);
    bool clear;
    if (useTree && fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        CVector3D hit = {query.hit.point.x - dir->x, query.hit.point.y - dir->y, query.hit.point.z - dir->z};
        clear = fn_7100ecd1a4(check, &hit, &start);
    } else {
        clear = fn_7100ecd1a4(check, &back, &start);
    }
    return clear;
}
