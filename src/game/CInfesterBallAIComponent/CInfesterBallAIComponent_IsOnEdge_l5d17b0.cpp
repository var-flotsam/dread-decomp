// Unit 898 (CInfesterBallAIComponent): whether the ball sits over a gap: nothing below it, but something 100
// units ahead of and behind the point below it, the two hits 100 units apart.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkBallHitVec_l5cf2e8.h"
#include "game/UnkBallHit_l5cf2e8.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The owner: its transform (translation in the last column) and a height.
struct UnkBallOwner_l5d17b0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x304];
    f32 field_0x37c;

    CVector3D Pos() const { return CVector3D{transform.m[3], transform.m[7], transform.m[11]}; }
};
static_assert(__builtin_offsetof(UnkBallOwner_l5d17b0, field_0x37c) == 0x37c, "owner layout");

struct UnkInfesterBallAI_l5d17b0 {
    u8 pad_0x0[0x30];
    UnkBallOwner_l5d17b0* owner;  // 0x30
    u8 pad_0x38[0x14740];
    CVector2D direction;  // 0x14778
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5d17b0, direction) == 0x14778, "AI layout");

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline f32 HitDistanceSq(const UnkBallHitVec_l5cf2e8& a, const UnkBallHitVec_l5cf2e8& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

bool fn_71005d17b0(UnkInfesterBallAI_l5d17b0* self) {
    const CVector2D pos{self->owner->transform.m[3], self->owner->transform.m[7]};
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    const CVector2D up{m.m[1], m.m[5]};
    UnkHitSegment2D down(pos, pos - up * (self->owner->field_0x37c + 10.0f));
    UnkNearestHitQuery<UnkBallHit_l5cf2e8> below(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&down), &below, 2)) {
        const CVector2D center{self->owner->transform.m[3], self->owner->transform.m[7]};
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        const CVector2D foot{center.x - m.m[1] * (self->owner->field_0x37c + 10.0f),
                             center.y - m.m[5] * (self->owner->field_0x37c + 10.0f)};
        const CVector2D side = self->direction * 100.0f;
        UnkHitSegment2D ahead(foot, foot + side);
        UnkHitSegment2D behind(foot, foot - side);
        UnkNearestHitQuery<UnkBallHit_l5cf2e8> ahead_query(self->owner->Pos());
        UnkNearestHitQuery<UnkBallHit_l5cf2e8> behind_query(self->owner->Pos());
        bool found_ahead = fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ahead), &ahead_query, 2);
        bool found_behind = fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&behind), &behind_query, 2);
        if (found_ahead && found_behind) {
            const f32 apart_sq = HitDistanceSq(ahead_query.hit.point, behind_query.hit.point);
            if (IsNear(apart_sq, 10000.0f, 1.0f))
                return true;
        }
    }
    return false;
}
