// Unit 898 (CInfesterBallAIComponent): looks ahead from the owner's projected position towards its facing side
// (or along its roll direction on a slope) and hands what it meets to fn_71005d1ff0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkInfesterBallShapeAI_ovb0128;
bool CInfesterBallAIComponent_IsPointAheadInShape(UnkInfesterBallShapeAI_ovb0128* self);
struct UnkInfesterBallAI_71005d1ff0;
struct UnkHit_71005d1ff0;
bool fn_71005d1ff0(UnkInfesterBallAI_71005d1ff0* self, UnkHit_71005d1ff0* hit, bool flag);

// A reference to a counted object, released when the count drops to zero.
struct UnkBallHitRef_l5d13f8 {
    base::RefCounted* ptr;

    UnkBallHitRef_l5d13f8() : ptr(nullptr) {}
    ~UnkBallHitRef_l5d13f8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkBallHitVec_l5d13f8 {
    f32 x, y, z;

    UnkBallHitVec_l5d13f8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkBallHit_l5d13f8 {
    UnkBallHitRef_l5d13f8 object;
    UnkBallHitRef_l5d13f8 field_0x8;
    s32 id;
    UnkBallHitVec_l5d13f8 point;
    UnkBallHitVec_l5d13f8 field_0x20;
    UnkBallHitVec_l5d13f8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkBallHit_l5d13f8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkBallHit_l5d13f8) == 0x48, "UnkBallHit_l5d13f8 layout");

// The segment query's callback object: the closest hit, whether there is one, and the segment's origin.
struct UnkBallSegmentQuery_l5d13f8 {
    void** vtable;
    UnkBallHit_l5d13f8 hit;
    u8 hits;  // 0x50
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkBallSegmentQuery_l5d13f8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        hits = 0;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkBallSegmentQuery_l5d13f8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkBallSegment_l5d13f8 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkBallSegment_l5d13f8(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
    UnkBallSegment_l5d13f8& operator=(const UnkBallSegment_l5d13f8& other) asm("fn_71001259f4");
};

// The owner: its transform (translation in the last column) and a height.
struct UnkBallOwner_l5d13f8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x304];
    f32 field_0x37c;

    CVector3D Pos() const { return CVector3D{transform.m[3], transform.m[7], transform.m[11]}; }
};
static_assert(__builtin_offsetof(UnkBallOwner_l5d13f8, field_0x37c) == 0x37c, "owner layout");

struct UnkInfesterBallAI_l5d13f8 {
    u8 pad_0x0[0x30];
    UnkBallOwner_l5d13f8* owner;  // 0x30
    u8 pad_0x38[0x146d5];
    bool backwards;  // 0x1470d
    u8 pad_0x1470e[0x6a];
    UnkVec2Result direction;  // 0x14778
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5d13f8, direction) == 0x14778, "AI layout");

// A point projected onto the plane.
struct UnkBallPoint2D_l5d13f8 : CVector2D {
    explicit UnkBallPoint2D_l5d13f8(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The direction along the ground that the ball rolls in.
static inline UnkVec2Result SideOf(const bool& backwards) {
    const UnkVec2Result right(1.0f, 0.0f);
    if (backwards)
        return right;
    return UnkVec2Result(-right.x, -right.y);
}

static inline CVector2D Scaled(const UnkVec2Result& v, f32 s) {
    return CVector2D{v.x * s, v.y * s};
}

bool fn_71005d13f8(UnkInfesterBallAI_l5d13f8* self, bool* burst) {
    const bool backwards = self->backwards;
    UnkBallSegment_l5d13f8 segment(
        UnkBallPoint2D_l5d13f8(self->owner->Pos()),
        UnkBallPoint2D_l5d13f8(self->owner->Pos()) + Scaled(SideOf(backwards), self->owner->field_0x37c + 10.0f));

    if (fn_710002614c(&self->owner->transform).m[5] > 0.7f && fn_710002614c(&self->owner->transform).m[5] < 1.0f) {
        const CVector2D from{self->owner->transform.m[3], self->owner->transform.m[7]};
        const UnkVec2Result ahead = self->direction;
        segment = UnkBallSegment_l5d13f8(from, Scaled(ahead, self->owner->field_0x37c + 30.0f) + from);
    }

    UnkBallSegmentQuery_l5d13f8 query(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    bool hit = fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
    bool in_shape =
        CInfesterBallAIComponent_IsPointAheadInShape(reinterpret_cast<UnkInfesterBallShapeAI_ovb0128*>(self));
    if (hit || ((query.hits != 0) & in_shape)) {
        *burst = fn_71005d1ff0(reinterpret_cast<UnkInfesterBallAI_71005d1ff0*>(self),
                               reinterpret_cast<UnkHit_71005d1ff0*>(&query.hit), in_shape);
        return true;
    }
    return false;
}
