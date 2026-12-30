// CFulmiteBellyMineAIComponent's unit: on a hit message, probes the segment below the actor; with ground
// there it hands the message to the owner, otherwise it launches back along the hit normal, flips its
// direction, tells the actor's +0x298 and sends an event for that side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CFulmiteBellyMineAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkSegmentHitQuery_ovb0198u.h"
#include "game/UnkTU2510.h"
#include "game/UnkTurnQuery.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassFulmiteBellyMineAIComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkBellyMineHit_l57e7c4;

struct UnkBellyMineOwner_l57e7c4 {
    void** vtable;
    u8 pad_0x8[0x1d0];
    CVector3D velocity;  // 0x1d8

    void vf_0x218(const UnkBellyMineHit_l57e7c4* hit) {
        reinterpret_cast<void (*)(UnkBellyMineOwner_l57e7c4*, const UnkBellyMineHit_l57e7c4*)>(
            vtable[0x218 / 8])(this, hit);
    }
};

struct UnkBellyMineRebound_l57e7c4 {
    UnkBellyMineOwner_l57e7c4* owner;               // 0x0
    CCharClassFulmiteBellyMineAIComponent* tuning;  // 0x8
    u8 pad_0x10[0x23];
    bool handed_over;  // 0x33
    u8 pad_0x34[0x4];
    CVector3D push;  // 0x38
    bool push_set;   // 0x44
    u8 pad_0x45[0x3];
    CVector2D dir;  // 0x48
    u8 pad_0x50[0x10];
    bool launched;  // 0x60
    u8 pad_0x61[0x3];
    CVector2D origin;  // 0x64
};

struct UnkBellyMineAI_l57e7c4 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkBellyMineRebound_l57e7c4 rebound;  // 0x146c8
};

struct UnkBellyMineHit_l57e7c4 {
    u8 pad_0x0[0x14];
    CVector3D pos;     // 0x14
    CVector3D normal;  // 0x20
    f32 side;          // 0x2c
};

void fn_710057e7c4(UnkBellyMineAI_l57e7c4* self, const UnkBellyMineHit_l57e7c4* hit) {
    UnkBellyMineRebound_l57e7c4& rebound = self->rebound;
    UnkActor* actor = self->actor;
    f32 reach = actor->field_0x37c + 10.0f;
    CVector2D start = {actor->field_0x44, actor->field_0x54};
    UnkHitSegment2D segment(start, CVector2D{reach * -0.0f + start.x, start.y - reach});
    UnkSegmentHitQuery_ovb0198u query(CVector3D{start.x, start.y, actor->field_0x64});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        rebound.owner->vf_0x218(hit);
        rebound.handed_over = true;
        return;
    }

    rebound.launched = true;
    {
        CVector2D origin;
        fn_710007b430(&origin, &hit->pos);
        rebound.origin.x = origin.x;
        rebound.origin.y = origin.y;
    }

    const CVector3D& velocity = rebound.owner->velocity;
    rebound.push.x = velocity.x;
    rebound.push.y = velocity.y;
    rebound.push.z = velocity.z;
    f32 z = rebound.push.z;
    f32 abs_x = fabsf(rebound.push.x);
    CCharClassFulmiteBellyMineAIComponent* tuning = rebound.tuning;
    f32 limit_x = abs_x > tuning->fImpulseVelocityXLimit ? tuning->fImpulseVelocityXLimit : abs_x;
    f32 abs_y = fabsf(rebound.push.y);
    f32 limit_y = abs_y > tuning->fImpulseVelocityYLimit ? tuning->fImpulseVelocityYLimit : abs_y;

    CVector3D normal = hit->normal;
    normal = base::math::Normalized(normal);
    CVector3D heading = rebound.push;
    heading = base::math::Normalized(heading);
    f32 side = base::math::Dot(CVector3D{-normal.y, normal.x, 0.0f}, heading);
    rebound.push = CVector3D{side - normal.x, side - normal.y, side - normal.z};

    rebound.push.x = rebound.push.x * (limit_x * fabsf(rebound.tuning->fWallImpulseXFactor));
    rebound.push.y = rebound.push.y * (limit_y * fabsf(rebound.tuning->fWallImpulseYFactor));
    rebound.push.z = z;

    rebound.dir.x = -rebound.dir.x;
    rebound.dir.y = -rebound.dir.y;

    // The facing query handed to the actor's +0x298.
    UnkTurnQuery face;
    face.Set({rebound.dir.x, rebound.dir.y, 0.0f});
    fn_71006f4b0c(self->actor->field_0x298, &face, 1);

    rebound.push_set = true;
    u64 hash = hit->side > 0.0f ? 0xc34291fe505e9459ULL : 0x3244dfad058d513fULL;
    fn_710057ec5c(reinterpret_cast<UnkBellyMineAI_A3_b64*>(self), hash);
}
