// Unit 898 (CInfesterBallAIComponent): whether the collision tree has something on the segment from
// the owner's position (projected) down by its +0x37c plus 10 units.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A reference to a counted object, released when the count drops to zero.
struct UnkBallHitRef_l5cf2e8 {
    base::RefCounted* ptr;

    UnkBallHitRef_l5cf2e8() : ptr(nullptr) {}
    ~UnkBallHitRef_l5cf2e8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkBallHitVec_l5cf2e8 {
    f32 x, y, z;

    UnkBallHitVec_l5cf2e8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkBallHit_l5cf2e8 {
    UnkBallHitRef_l5cf2e8 object;
    UnkBallHitRef_l5cf2e8 field_0x8;
    s32 id;
    UnkBallHitVec_l5cf2e8 point;
    UnkBallHitVec_l5cf2e8 field_0x20;
    UnkBallHitVec_l5cf2e8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkBallHit_l5cf2e8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkBallHit_l5cf2e8) == 0x48, "UnkBallHit_l5cf2e8 layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkBallSegmentQuery_l5cf2e8 {
    void** vtable;
    UnkBallHit_l5cf2e8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkBallSegmentQuery_l5cf2e8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkBallSegmentQuery_l5cf2e8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkBallSegment_l5cf2e8 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkBallSegment_l5cf2e8(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The owner: its transform's translation column and a height.
struct UnkBallOwner_l5cf2e8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x314];
    f32 field_0x37c;

    CVector3D Pos() const { return CVector3D{x, y, z}; }
};
static_assert(__builtin_offsetof(UnkBallOwner_l5cf2e8, field_0x37c) == 0x37c, "owner layout");

struct UnkBallAI_l5cf2e8 {
    u8 pad_0x0[0x30];
    UnkBallOwner_l5cf2e8* owner;  // 0x30
};

// A point projected onto the plane.
struct UnkBallPoint2D_l5cf2e8 : CVector2D {
    explicit UnkBallPoint2D_l5cf2e8(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The point moved down by depth.
static inline CVector2D Lowered_l5cf2e8(const CVector2D& p, f32 depth) {
    CVector2D out;
    out.x = p.x - 0.0f * depth;
    out.y = p.y - depth;
    return out;
}

bool fn_71005cf2e8(UnkBallAI_l5cf2e8* self) {
    UnkBallPoint2D_l5cf2e8 start(self->owner->Pos());
    CVector3D pos = self->owner->Pos();
    UnkBallPoint2D_l5cf2e8 below(pos);
    UnkBallSegment_l5cf2e8 segment(start, Lowered_l5cf2e8(below, self->owner->field_0x37c + 10.0f));
    UnkBallSegmentQuery_l5cf2e8 query(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    return fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}
