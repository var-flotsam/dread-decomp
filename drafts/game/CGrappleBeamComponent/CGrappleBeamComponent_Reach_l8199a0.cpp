// CGrappleBeamComponent unit: works out how far back along the beam the owner reaches (cut short by the
// collision tree when the reach is checked) and hands the beam's ends to the beam update. Names and layouts
// are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkGun_b44a2;
void fn_71008350e0(UnkGun_b44a2* self, UnkActor* actor, f32* distance, bool* found);
extern UnkGun_b44a2 g_unk_7172725ea8;

struct UnkHitObject_l8199a0 : base::RefCounted {};

struct UnkHitRef_l8199a0 {
    UnkHitObject_l8199a0* ptr;

    UnkHitRef_l8199a0() : ptr(nullptr) {}
    ~UnkHitRef_l8199a0() {
        if (UnkHitObject_l8199a0* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l8199a0 {
    f32 x, y, z;
    UnkHitVec_l8199a0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes): the object hit, a second reference, an id, the point, two vectors, the
// fraction of the segment travelled and flags.
struct UnkHit_l8199a0 {
    UnkHitRef_l8199a0 object;
    UnkHitRef_l8199a0 field_0x8;
    s32 id;
    UnkHitVec_l8199a0 point;
    UnkHitVec_l8199a0 field_0x20;
    UnkHitVec_l8199a0 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkHit_l8199a0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l8199a0) == 0x48, "UnkHit_l8199a0 layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l8199a0 {
    void** vtable;
    UnkHit_l8199a0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l8199a0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l8199a0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l8199a0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l8199a0(const CVector2D& s, const CVector2D& e) {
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

struct UnkGrappleLink_l8199a0 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkGrappleBeam_l8199a0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[8];
    f32 dirX;  // 0x40
    f32 dirY;  // 0x44
    f32 dirZ;  // 0x48
    u8 pad_0x4c[0x230 - 0x4c];
    UnkGrappleLink_l8199a0* link;  // 0x230
};

void fn_7100819e90(UnkGrappleBeam_l8199a0* self, const CVector3D* end, const CVector3D* origin, bool flag, f32 sx,
                   f32 sy, f32 sz);

void fn_71008199a0(UnkGrappleBeam_l8199a0* self) {
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return;

    f32 distance = 0.0f;
    bool checked = false;
    fn_71008350e0(&g_unk_7172725ea8, self->link ? self->link->actor : nullptr, &distance, &checked);

    UnkActor* owner = self->owner;
    f32 reach = distance;
    CVector3D end;
    CVector3D origin = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
    end.x = origin.x - reach * self->dirX;
    end.y = origin.y - reach * self->dirY;
    end.z = origin.z - reach * self->dirZ;

    if (checked) {
        UnkSegment_l8199a0 segment(CVector2D{origin.x, origin.y}, CVector2D{end.x, end.y});
        UnkSegmentQuery_l8199a0 query(origin);
        if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            distance = query.hit.fraction * distance;
            end.x = query.hit.point.x;
            end.y = query.hit.point.y;
        }
    }
    fn_7100819e90(self, &end, &origin, false, distance, distance, distance);
}
