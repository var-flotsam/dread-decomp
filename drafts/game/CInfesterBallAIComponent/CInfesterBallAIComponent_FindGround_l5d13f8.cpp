// Unit 898 (CInfesterBallAIComponent): casts a segment from the owner's projected position down and
// toward its facing side (or along its roll direction on a slope) and hands a hit to fn_71005d1ff0.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A moving point: where it starts, where it ends and the step between them.
struct UnkSweep2D {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;
    UnkSweep2D() : start(0.0f, 0.0f), end(0.0f, 0.0f), delta(0.0f, 0.0f) {}
    UnkSweep2D(UnkVec2Result s, UnkVec2Result d)
        : start(s), end(d.x + s.x, d.y + s.y), delta(end.x - start.x, end.y - start.y) {}
    UnkSweep2D(const CVector2D& s, const CVector2D& e)
        : start(s.x, s.y), end(e.x, e.y), delta(end.x - start.x, end.y - start.y) {}
    UnkSweep2D& operator=(const UnkSweep2D& other) asm("fn_71001259f4");
};

struct UnkInfesterBallShapeAI_ovb0128;
bool CInfesterBallAIComponent_IsPointAheadInShape(UnkInfesterBallShapeAI_ovb0128* self);
struct UnkInfesterBallAI_71005d1ff0;
struct UnkHit_71005d1ff0;
bool fn_71005d1ff0(UnkInfesterBallAI_71005d1ff0* self, UnkHit_71005d1ff0* hit, bool flag);

// A reference to a counted object, released when the count drops to zero.
struct UnkGroundHitRef_l5d13f8 {
    base::RefCounted* ptr;

    UnkGroundHitRef_l5d13f8() : ptr(nullptr) {}
    ~UnkGroundHitRef_l5d13f8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkGroundHitVec_l5d13f8 {
    f32 x, y, z;

    UnkGroundHitVec_l5d13f8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkGroundHit_l5d13f8 {
    UnkGroundHitRef_l5d13f8 object;
    UnkGroundHitRef_l5d13f8 field_0x8;
    s32 id;
    UnkGroundHitVec_l5d13f8 point;
    UnkGroundHitVec_l5d13f8 field_0x20;
    UnkGroundHitVec_l5d13f8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkGroundHit_l5d13f8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkGroundHit_l5d13f8) == 0x48, "UnkGroundHit_l5d13f8 layout");

// The segment query's callback object: the closest hit, whether there is one, and the origin.
struct UnkGroundQuery_l5d13f8 {
    void** vtable;
    UnkGroundHit_l5d13f8 hit;
    bool found;  // 0x50
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkGroundQuery_l5d13f8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkGroundQuery_l5d13f8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The owner: its transform (translation in the last column) and a height.
struct UnkGroundOwner_l5d13f8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x304];
    f32 height;  // 0x37c

    CVector3D Pos() const { return CVector3D{transform.m[3], transform.m[7], transform.m[11]}; }
};
static_assert(__builtin_offsetof(UnkGroundOwner_l5d13f8, height) == 0x37c, "owner layout");

struct UnkGroundAI_l5d13f8 {
    u8 pad_0x0[0x30];
    UnkGroundOwner_l5d13f8* owner;  // 0x30
    u8 pad_0x38[0x146d5];
    bool facing_right;  // 0x1470d
    u8 pad_0x1470e[0x6a];
    f32 roll_dir_x;  // 0x14778
    f32 roll_dir_y;  // 0x1477c
};
static_assert(__builtin_offsetof(UnkGroundAI_l5d13f8, roll_dir_x) == 0x14778, "AI layout");

// A point projected onto the plane.
struct UnkGroundPoint2D_l5d13f8 : CVector2D {
    explicit UnkGroundPoint2D_l5d13f8(const CVector3D& v) { fn_710007b430(this, &v); }
};

bool fn_71005d13f8(UnkGroundAI_l5d13f8* self, bool* out) {
    bool facing_right = self->facing_right;
    UnkGroundPoint2D_l5d13f8 start(self->owner->Pos());
    CVector3D pos = self->owner->Pos();
    UnkGroundPoint2D_l5d13f8 ahead(pos);
    f32 reach = self->owner->height + 10.0f;
    f32 dir_x = !facing_right ? -1.0f : 1.0f;
    f32 dir_y = !facing_right ? -0.0f : 0.0f;
    CVector2D end;
    end.x = ahead.x + dir_x * reach;
    end.y = ahead.y + dir_y * reach;
    UnkSweep2D segment(start, end);

    f32 slope = fn_710002614c(&self->owner->transform).m[5];
    if (slope > 0.7f && fn_710002614c(&self->owner->transform).m[5] < 1.0f) {
        UnkGroundOwner_l5d13f8* owner = self->owner;
        f32 roll_reach = owner->height + 30.0f;
        segment = UnkSweep2D(UnkVec2Result(owner->transform.m[3], owner->transform.m[7]),
                             UnkVec2Result(self->roll_dir_x * roll_reach, self->roll_dir_y * roll_reach));
    }

    UnkGroundQuery_l5d13f8 query(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    bool hit = fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
    bool in_shape =
        CInfesterBallAIComponent_IsPointAheadInShape(reinterpret_cast<UnkInfesterBallShapeAI_ovb0128*>(self));
    if (!hit && (!query.found | !in_shape))
        return false;
    *out = fn_71005d1ff0(reinterpret_cast<UnkInfesterBallAI_71005d1ff0*>(self),
                         reinterpret_cast<UnkHit_71005d1ff0*>(&query.hit), in_shape);
    return true;
}
