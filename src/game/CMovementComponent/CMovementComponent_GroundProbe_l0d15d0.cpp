// CMovementComponent (unit 2688): probes for ground below a point with a downward segment query
// from 40 units above it; on a hit facing up, reports it to the component and returns the point at
// the hit's height.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CMovementComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkProbeResult.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A counted reference, released when the count drops to zero.
struct UnkGroundHitRef_l0d15d0 {
    base::RefCounted* ptr;

    UnkGroundHitRef_l0d15d0() : ptr(nullptr) {}
    ~UnkGroundHitRef_l0d15d0() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A collision hit (0x48 bytes).
struct UnkGroundHit_l0d15d0 {
    UnkGroundHitRef_l0d15d0 object;
    UnkGroundHitRef_l0d15d0 field_0x8;
    s32 id;
    CVector3D point;
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkGroundHit_l0d15d0()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkGroundHit_l0d15d0) == 0x48, "UnkGroundHit_l0d15d0 layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkGroundQuery_l0d15d0 {
    void** vtable;
    UnkGroundHit_l0d15d0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkGroundQuery_l0d15d0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkGroundQuery_l0d15d0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkGroundSegment_l0d15d0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkGroundSegment_l0d15d0(const CVector2D& s, const CVector2D& e) : start(s), end(e), delta(e - s) {}
};

struct UnkMovementOwner_l0d15d0 {
    u8 pad_0x0[0x378];
    u32 collision_mask;  // 0x378
};

struct UnkMovementSelf_l0d15d0;
struct UnkMovementVtable_l0d15d0 {
    void* pad_0x0[0x218 / 8];
    void (*OnGroundHit)(UnkMovementSelf_l0d15d0* self, UnkGroundHit_l0d15d0* hit);  // 0x218
};

struct UnkMovementSelf_l0d15d0 {
    UnkMovementVtable_l0d15d0* vtable;
    u8 pad_0x8[0x28];
    UnkMovementOwner_l0d15d0* owner;  // 0x30
};

bool fn_71010d15d0(char* self_, const CVector3D* pos, UnkProbeResult* result, f32 radius) {
    using base::math::operator+;
    using base::math::operator-;
    UnkMovementSelf_l0d15d0* self = reinterpret_cast<UnkMovementSelf_l0d15d0*>(self_);
    UnkGameManager* gm = g_unk_7101d47310;
    if (gm->field_0x608) {
        UnkTree* tree = static_cast<UnkTree*>(gm->field_0x608->field_0x820);
        const f32 depth = radius + 40.0f;
        UnkGroundQuery_l0d15d0 query(*pos + CVector3D{0.0f, 40.0f, 0.0f});
        UnkGroundSegment_l0d15d0 segment(CVector2D{query.origin.x, query.origin.y},
                                         CVector2D{pos->x, pos->y} - CVector2D{0.0f, (radius + 40.0f)});
        if (fn_7100d5c518(tree, self->owner->collision_mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2) &&
            query.hit.field_0x20.y < -0.2f) {
            self->vtable->OnGroundHit(self, &query.hit);
            *reinterpret_cast<CVector3D*>(result) = CVector3D{pos->x, query.hit.point.y, pos->z};
            return true;
        }
    }
    return false;
}
