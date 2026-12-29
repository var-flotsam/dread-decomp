// Unit 898 (CInfesterBallAIComponent): whether the collision tree has something on the segment from
// the owner's position (projected) down by its +0x37c plus 10 units.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkProjected2D.h"
#include "game/UnkBallHitRef_l5cf2e8.h"
#include "game/UnkBallHitVec_l5cf2e8.h"
#include "game/UnkBallHit_l5cf2e8.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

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

bool fn_71005cf2e8(UnkBallAI_l5cf2e8* self) {
    const CVector2D down{-0.0f, -1.0f};
    UnkHitSegment2D segment(
        UnkProjected2D(self->owner->Pos()),
        UnkProjected2D(self->owner->Pos()) + down * (self->owner->field_0x37c + 10.0f));
    UnkNearestHitQuery<UnkBallHit_l5cf2e8> query(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    return fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}
