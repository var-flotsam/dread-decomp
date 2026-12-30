// CYamplotXStepAttack unit (tools/tu_map.py): hands the owner's target (+0x298 of the actor at +0x8) a
// kind-5 block (game_s2/UnkParams.h) facing along the third column of the actor's matrix, with 1. The
// same block as fn_710068cf4c (src/game/behaviortree/CScorpiusRegereratingMaskAction/
// CScorpiusRegereratingMaskAction_b38.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkBlock_7101a25b10.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkStepAttack_yxs {
    u8 pad_0x0[8];
    UnkActor* actor;  // 0x8
};

void fn_71006edb88(UnkStepAttack_yxs* self) {
    UnkActor* actor = self->actor;
    if (void* target = actor->field_0x298) {
        UnkBlock_7101a25b10 params;
        params.field_0x1c = 0;
        params.field_0x8.value = {};
        params.field_0x8.has_value = false;
        params.field_0x30 = 0;
        params.field_0x20 = nullptr;
        params.field_0x28 = nullptr;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
        f32 x = m.m[2];
        f32 y = m.m[6];
        f32 z = m.m[10];
        params.field_0x8.value.x = x;
        params.field_0x8.value.y = y;
        params.field_0x8.value.z = z;
        params.field_0x8.has_value = true;
        fn_71006f4b0c(target, &params, 1);
    }
}
