// CFulmiteBellyMineAIComponent unit (tools/tu_map.py unit 826): probes the collision tree from the owner's
// position down its up axis (twice its radius) and, on a hit, sends the owner's slot at +0x298 a kind-5
// parameter block and sets the mine's flag. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkHitObject_l57dccc : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l57dccc {
    UnkHitObject_l57dccc* ptr;

    UnkHitRef_l57dccc() : ptr(nullptr) {}
    ~UnkHitRef_l57dccc() {
        if (UnkHitObject_l57dccc* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l57dccc {
    f32 x, y, z;

    UnkHitVec_l57dccc(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkHit_l57dccc {
    UnkHitRef_l57dccc object;
    UnkHitRef_l57dccc field_0x8;
    s32 id;
    UnkHitVec_l57dccc point;
    UnkHitVec_l57dccc field_0x20;
    UnkHitVec_l57dccc normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l57dccc()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l57dccc) == 0x48, "UnkHit_l57dccc layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l57dccc {
    void** vtable;
    UnkHit_l57dccc hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l57dccc(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l57dccc() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l57dccc {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l57dccc(const CVector2D& s, const CVector2D& e) {
        start = s;
        end = e;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkTree;
struct UnkBox;

struct UnkMineOwner_l57dccc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x220];
    void* field_0x298;
    u8 pad_0x2a0[0xdc];
    f32 radius;
};
static_assert(__builtin_offsetof(UnkMineOwner_l57dccc, field_0x298) == 0x298, "layout");
static_assert(__builtin_offsetof(UnkMineOwner_l57dccc, radius) == 0x37c, "layout");

struct UnkMineAI_l57dccc {
    u8 pad_0x0[0x30];
    UnkMineOwner_l57dccc* owner;
    u8 pad_0x38[0x146c2];
    bool grounded;
};
static_assert(__builtin_offsetof(UnkMineAI_l57dccc, grounded) == 0x146fa, "layout");

void fn_710057dccc(UnkMineAI_l57dccc* self) {
    CVector2D start = {self->owner->transform.m[3], self->owner->transform.m[7]};
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    const UnkMineOwner_l57dccc* owner = self->owner;
    f32 length = owner->radius + owner->radius;
    CVector2D end = {start.x - m.m[1] * length, start.y - m.m[5] * length};
    UnkSegment_l57dccc segment(start, end);
    UnkSegmentQuery_l57dccc query(CVector3D{owner->transform.m[3], owner->transform.m[7], owner->transform.m[11]});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return;

    UnkParams params;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25b10 + 2;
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
