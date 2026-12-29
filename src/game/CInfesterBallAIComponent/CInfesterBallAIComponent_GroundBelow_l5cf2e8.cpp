// Unit 898 (CInfesterBallAIComponent): whether the collision tree has something on the segment from
// the owner's position (projected) down by its +0x37c plus 10 units.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkBallHitRef_l5cf2e8.h"
#include "game/UnkBallHitVec_l5cf2e8.h"
#include "game/UnkBallHit_l5cf2e8.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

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

bool fn_71005cf2e8(UnkBallAI_l5cf2e8* self) {
    const CVector2D down{-0.0f, -1.0f};
    UnkBallSegment_l5cf2e8 segment(
        UnkBallPoint2D_l5cf2e8(self->owner->Pos()),
        UnkBallPoint2D_l5cf2e8(self->owner->Pos()) + down * (self->owner->field_0x37c + 10.0f));
    UnkBallSegmentQuery_l5cf2e8 query(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    return fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}
