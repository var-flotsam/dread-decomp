// CChozoWarriorGlaiveWalljumpAttack's unit (tools/tu_map.py unit 731): whether the attack may start. Besides the base check
// the owner's life must be positive and, for a Chozo Warrior AI, it must be far enough from the reach, facing the
// walls and not in the way of the target. `arg` and `mode` reach the base untouched in the original.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CChozoWarriorAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern "C" f32 sqrtf(f32);

struct UnkWalljumpLife {
    u8 pad_0x0[0x54];
    f32 field_0x54;
};

struct UnkWalljumpAttack {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

struct UnkWarriorAI {
    u8 pad_0x0[8];
};

f32 CChozoWarriorAIComponent_GetOffsetPathEndX(UnkWarriorAI* ai);
f32 CChozoWarriorAIComponent_GetOffsetPathStartX(UnkWarriorAI* ai);

using base::math::CVector3D;

static inline CVector3D Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline const base::math::Matrix44& Matrix(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

bool CChozoWarriorGlaiveWalljumpAttack_CanStart(UnkWalljumpAttack* self, void* arg, u32 mode) {
    if (!fn_7100493b00(static_cast<void*>(self), arg, mode))
        return false;
    UnkActor* owner = self->owner;
    if (UnkWalljumpLife* life = static_cast<UnkWalljumpLife*>(owner->field_0x1b8)) {
        if (!(life->field_0x54 > 0.0f))
            return false;
    }
    ReflectedObject* component = static_cast<ReflectedObject*>(owner->field_0x240);
    if (!component)
        return true;
    if (!fn_710009d50c(component->refl_GetDynamicClass(), fn_7100497f2c()))
        return true;
    UnkWarriorAI* ai = reinterpret_cast<UnkWarriorAI*>(component);
    f32 reach;
    if (Matrix(self->owner).m[2] >= 0.0f)
        reach = CChozoWarriorAIComponent_GetOffsetPathStartX(ai);
    else
        reach = CChozoWarriorAIComponent_GetOffsetPathEndX(ai);
    u32 result = 0;
    if (!(__builtin_fabsf(self->owner->field_0x44 - reach) > 100.0f))
        goto done;
    if (__builtin_fabsf(Matrix(self->owner).m[2]) < 0.99f)
        goto done;
    if (CChozoWarriorAIComponent_IsTargetHighEnoughToForceGlaiveSpinAttack(ai)) {
        bool in_cutscene = fn_7100df5630(g_unk_7101d47310);
        result = !in_cutscene;
        if (in_cutscene)
            goto done;
    } else {
        UnkActor* target = fn_7100d7c990(self->owner);
        CVector3D d = Pos(target) - Pos(self->owner);
        f32 length = Length(d);
        if (!target)
            goto done;
        f32 inv = 1.0f / (length + 0.0001f);
        d.z *= inv;
        d.y *= inv;
        d.x *= inv;
        const base::math::Matrix44& m = Matrix(self->owner);
        f32 mx = m.m[2];
        f32 my = m.m[6];
        f32 mz = m.m[10];
        f32 dot = d.x * mx + d.y * my + d.z * mz;
        if (!(dot >= 0.0f))
            goto done;
        result = 1;
    }
    if (fn_7100df5a4c(g_unk_7101d47310))
        result = 0;
done:
    return result != 0;
}
