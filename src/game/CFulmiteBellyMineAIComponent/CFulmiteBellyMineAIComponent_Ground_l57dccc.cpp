// CFulmiteBellyMineAIComponent's unit: probes the segment from the owner down its up axis (twice its radius)
// and, with ground there, sends the owner's +0x298 a kind-5 block and sets the mine's flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkCollisionHit_ovb0198u.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The segment query's callback object: the closest hit so far and the segment's origin. The
// vtables (reached through the GOT) are the callback's and its base's.
struct UnkSegmentHitQuery_ovb0198u {
    void** vtable;
    UnkCollisionHit_ovb0198u hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_ovb0198u(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_ovb0198u() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_ovb0198u {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_ovb0198u(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkMineOwner_l57dccc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220];
    void* field_0x298;
    u8 pad_0x2a0[0xdc];
    f32 radius;  // 0x37c
};
static_assert(__builtin_offsetof(UnkMineOwner_l57dccc, field_0x298) == 0x298, "layout");
static_assert(__builtin_offsetof(UnkMineOwner_l57dccc, radius) == 0x37c, "layout");

struct UnkMineAI_l57dccc {
    u8 pad_0x0[0x30];
    UnkMineOwner_l57dccc* owner;  // 0x30
    u8 pad_0x38[0x146fa - 0x38];
    bool grounded;  // 0x146fa
};

// CLEANUP(steering): fixed-store: the parameter block's zeroed runs written as single wide stores
void fn_710057dccc(UnkMineAI_l57dccc* self) {
    CVector2D start = {self->owner->transform.m[3], self->owner->transform.m[7]};
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    CVector2D down = {m.m[1], m.m[5]};
    UnkHitSegment_ovb0198u segment(start, start - down * (self->owner->radius + self->owner->radius));
    UnkSegmentHitQuery_ovb0198u query(
        CVector3D{self->owner->transform.m[3], self->owner->transform.m[7], self->owner->transform.m[11]});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return;

    UnkParams params;
    params.field_0x1c = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    __builtin_memset(params.field_0x20, 0, 16);
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x34 = 5;
    params.field_0x30 = 0;
    params.field_0x39 = 0;
    params.field_0x3d = 0;
    params.pad_0x3a = 1;
    params.field_0x3b = 1;
    fn_71006f4b0c(self->owner->field_0x298, &params, 0);
    self->grounded = true;
}
