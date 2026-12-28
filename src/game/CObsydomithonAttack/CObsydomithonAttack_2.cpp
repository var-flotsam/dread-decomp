// CObsydomithonAttack: fn_710062a768 runs the attack base step (fn_71003609b8), clears +0x50, drops
// the weak handle at +0x48 (first handing its target the object at +0x30, fn_710117b3f0), resets
// the two floats at +0x58 to -1 and the flag at +0x61, then, when the actor's AI component (+0x240)
// is a CObsydomithonAIComponent, clears its word at +0x1479c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkObsydomithonAttack : UnkAttackBase {
    u8 pad_0x20[0x10];
    u8 field_0x30[0x18];
    WeakHandle* field_0x48;
    u64 field_0x50;
    f32 field_0x58;
    f32 field_0x5c;
    u8 pad_0x60;
    bool field_0x61;
};

static inline bool IsObsydomithonAI(ReflectedObject* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710062c51c());
}

static inline char* AsObsydomithonAI(ReflectedObject* ai) {
    return reinterpret_cast<char*>(IsObsydomithonAI(ai) ? ai : nullptr);
}

struct UnkObsydomithonAIComponent_710062a768 : ReflectedObject {
    u8 pad_0x8[0x14794];
    u32 field_0x1479c;  // 0x1479c
    u32 field_0x147a0;  // 0x147a0
};

static inline UnkObsydomithonAIComponent_710062a768* CastToObsydomithonAI(ReflectedObject* ai) {
    return static_cast<UnkObsydomithonAIComponent_710062a768*>(IsObsydomithonAI(ai) ? ai : nullptr);
}

void CObsydomithonAttack_Reset(UnkObsydomithonAttack* self) {
    fn_71003609b8(self);
    self->field_0x50 = 0;
    if (WeakHandle* handle = self->field_0x48) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x30);
        ResetRef(&self->field_0x48);
    }
    self->field_0x58 = -1.0f;
    self->field_0x5c = -1.0f;
    self->field_0x61 = false;
    if (IsObsydomithonAI(static_cast<ReflectedObject*>(self->field_0x8->field_0x240))) {
        UnkObsydomithonAIComponent_710062a768* ai =
            CastToObsydomithonAI(static_cast<ReflectedObject*>(self->field_0x8->field_0x240));
        ai->field_0x1479c = 0;
        ai->field_0x147a0 = 0;
    }
}
