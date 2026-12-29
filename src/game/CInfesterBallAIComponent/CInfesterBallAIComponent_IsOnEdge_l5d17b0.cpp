// Unit 898 (CInfesterBallAIComponent): whether the ball sits over a gap: nothing below it, but something 100
// units ahead of and behind the point below it, the two hits 100 units apart.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkBallHitVec_l5cf2e8.h"
#include "game/UnkBallHit_l5cf2e8.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkBallSegmentQuery_l5d17b0 {
    void** vtable;
    UnkBallHit_l5cf2e8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkBallSegmentQuery_l5d17b0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkBallSegmentQuery_l5d17b0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkBallSegment_l5d17b0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkBallSegment_l5d17b0(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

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
    UnkBallSegment_l5d17b0 down(pos, pos - up * (self->owner->field_0x37c + 10.0f));
    UnkBallSegmentQuery_l5d17b0 below(self->owner->Pos());
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&down), &below, 2)) {
        const CVector2D center{self->owner->transform.m[3], self->owner->transform.m[7]};
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        const CVector2D foot{center.x - m.m[1] * (self->owner->field_0x37c + 10.0f),
                             center.y - m.m[5] * (self->owner->field_0x37c + 10.0f)};
        const CVector2D side = self->direction * 100.0f;
        UnkBallSegment_l5d17b0 ahead(foot, foot + side);
        UnkBallSegment_l5d17b0 behind(foot, foot - side);
        UnkBallSegmentQuery_l5d17b0 ahead_query(self->owner->Pos());
        UnkBallSegmentQuery_l5d17b0 behind_query(self->owner->Pos());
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
