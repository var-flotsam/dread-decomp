// CFulmiteBellyMineAIComponent's unit: bounces the mine back: flips its 2D direction, records where the owner
// is, turns its velocity against the new direction, clamps and scales it, tells the owner's +0x298 which way
// it now faces and sends an event for that side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CFulmiteBellyMineAIComponent.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkBellyMineOwner_l57d858 {
    u8 pad_0x0[0x1d8];
    CVector3D velocity;  // 0x1d8
};

struct UnkBellyMineTuning_l57d858 {
    u8 pad_0x0[0x53c];
    f32 scale_x;  // 0x53c
    f32 scale_y;  // 0x540
    u8 pad_0x544[0xc];
    f32 max_x;  // 0x550
    f32 max_y;  // 0x554
};

struct UnkBellyMineBounce_l57d858 {
    UnkBellyMineOwner_l57d858* owner;    // 0x0
    UnkBellyMineTuning_l57d858* tuning;  // 0x8
    u8 pad_0x10[0x28];
    CVector3D push;  // 0x38
    bool push_set;   // 0x44
    u8 pad_0x45[0x3];
    CVector2D dir;  // 0x48
    u8 pad_0x50[0x10];
    bool bounced;  // 0x60
    u8 pad_0x61[0x3];
    CVector2D origin;  // 0x64
};

struct UnkBellyMineAI_l57d858 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkBellyMineBounce_l57d858 bounce;  // 0x146c8
};

template <class T>
struct UnkOpt_l57d858 {
    T value;
    bool has;
};

// The facing query handed to the actor's +0x298 (vtable g_unk_7101a24b58).
struct UnkFaceQuery_l57d858 {
    void** vtable;
    UnkOpt_l57d858<CVector3D> dir;  // 0x8
    u8 pad_0x18[4];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
};
static_assert(sizeof(UnkFaceQuery_l57d858) == 0x38, "layout");

void fn_710057d858(UnkBellyMineAI_l57d858* self) {
    UnkBellyMineBounce_l57d858& bounce = self->bounce;
    bounce.dir.y = -bounce.dir.y;
    bounce.dir.x = -bounce.dir.x;
    bounce.bounced = true;

    CVector2D origin;
    {
        UnkActor* actor = self->actor;
        f32 x = actor->field_0x44;
        f32 y = actor->field_0x54;
        f32 z = actor->field_0x64;
        CVector3D pos = {x, y, z};
        fn_710007b430(&origin, &pos);
    }
    bounce.origin.x = origin.x;
    bounce.origin.y = origin.y;

    CVector2D dir = bounce.dir;
    const CVector3D& velocity = bounce.owner->velocity;
    bounce.push.x = velocity.x;
    bounce.push.y = velocity.y;
    bounce.push.z = velocity.z;
    f32 z = bounce.push.z;
    f32 abs_x = fabsf(bounce.push.x);
    UnkBellyMineTuning_l57d858* tuning = bounce.tuning;
    f32 limit_x = abs_x > tuning->max_x ? tuning->max_x : abs_x;
    f32 abs_y = fabsf(bounce.push.y);
    f32 limit_y = abs_y > tuning->max_y ? tuning->max_y : abs_y;

    CVector3D normal = {dir.x, dir.y, 0.0f};
    normal = base::math::Normalized(normal);
    CVector3D heading = bounce.push;
    heading = base::math::Normalized(heading);
    f32 side = base::math::Dot(CVector3D{normal.y, -normal.x, 0.0f}, heading);
    bounce.push = CVector3D{normal.x + side, normal.y + side, normal.z + side};

    bounce.push.x = bounce.push.x * (limit_x * fabsf(bounce.tuning->scale_x));
    bounce.push.y = bounce.push.y * (limit_y * fabsf(bounce.tuning->scale_y));
    bounce.push.z = z;

    UnkFaceQuery_l57d858 query;
    query.vtable = g_unk_7101a24b58 + 2;
    query.field_0x1c = false;
    query.field_0x20 = 0;
    query.field_0x28 = 0;
    query.field_0x30 = false;
    query.field_0x34 = 0;
    query.dir.value = {bounce.dir.x, bounce.dir.y, 0.0f};
    query.dir.has = true;
    fn_71006f4b0c(self->actor->field_0x298, &query, 1);

    u64 hash = bounce.dir.x > 0.0f ? 0xc34291fe505e9459ULL : 0x3244dfad058d513fULL;
    bounce.push_set = true;
    fn_710057ec5c(reinterpret_cast<UnkBellyMineAI_A3_b64*>(self), hash);
}
