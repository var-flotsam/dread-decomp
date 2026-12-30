// CAbilityMultiLockon unit: whether the ability may lock on to a target: its parts allow it and fewer than five
// locks are held.
#include "base/reflection/UnkReflStatics.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

struct UnkRefl_fn_710031ca1c;
struct UnkRefl_fn_710031caf8;
struct UnkRefl_fn_710031cbd4;
struct UnkRefl_fn_710031ccb0;
struct UnkRefl_fn_710031cd8c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031ca1c>(void*);
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031caf8>(void*);
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cbd4>(void*);
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031ccb0>(void*);
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(void*);

struct UnkSonarPart_la0fbd8;
bool fn_71008c5898(UnkSonarPart_la0fbd8* part);

struct UnkLockOnState_l31c8c8 {
    u8 pad_0x0[0x3d];
    bool field_0x3d;
};

struct UnkTargetAI_l31c8c8;
struct UnkTargetAIVtbl_l31c8c8 {
    void* pad_0x0[0x6c8 / 8];
    bool (*vf_0x6c8)(UnkTargetAI_l31c8c8* self);
};
struct UnkTargetAI_l31c8c8 {
    UnkTargetAIVtbl_l31c8c8* vtbl;
};

struct UnkEntity_l31c8c8 {
    u8 pad_0x0[0x230];
    void* field_0x230;
    u8 pad_0x238[8];
    void* field_0x240;
};

struct UnkHolder_l31c8c8 {
    u8 pad_0x0[0x10];
    UnkEntity_l31c8c8* entity;
};

struct UnkTargetRef_l31c8c8 {
    UnkHolder_l31c8c8* holder;

    UnkEntity_l31c8c8* Get() const { return holder ? holder->entity : nullptr; }
};

inline bool IsHeld_l31c8c8(UnkEntity_l31c8c8* entity, const UnkTargetRef_l31c8c8* target) {
    using namespace base::reflection;
    if (entity->field_0x240 || entity->field_0x230)
        return false;
    if (refl_FindTyped<UnkRefl_fn_710031cbd4>(entity) && !refl_FindTyped<UnkRefl_fn_710031ccb0>(target->Get()))
        return false;
    if (!refl_FindTyped<UnkRefl_fn_710031cd8c>(target->Get()))
        return true;
    return fn_71008c5898(reinterpret_cast<UnkSonarPart_la0fbd8*>(
        refl_FindTyped<UnkRefl_fn_710031cd8c>(target->Get())));
}

struct UnkAbilityMultiLockon_l31c8c8 {
    u8 pad_0x0[0x390];
    s32 field_0x390;
};

struct UnkMultiLockon_l31a958;

bool fn_710031c8c8(UnkMultiLockon_l31a958* ability, const UnkRefPtr* ref) {
    using namespace base::reflection;

    auto* self = reinterpret_cast<UnkAbilityMultiLockon_l31c8c8*>(ability);
    auto* target = reinterpret_cast<const UnkTargetRef_l31c8c8*>(ref);
    bool canLock;
    if (!target->holder->entity) {
        canLock = true;
    } else if (auto* state = reinterpret_cast<UnkLockOnState_l31c8c8*>(
                   refl_FindTyped<UnkRefl_fn_710031ca1c>(target->holder->entity))) {
        canLock = !state->field_0x3d;
    } else if (auto* ai = reinterpret_cast<UnkTargetAI_l31c8c8*>(
                   refl_FindTyped<UnkRefl_fn_710031caf8>(target->Get()))) {
        canLock = ai->vtbl->vf_0x6c8(ai);
    } else {
        canLock = true;
    }

    UnkEntity_l31c8c8* entity = target->holder->entity;
    s32 count = self->field_0x390;
    bool held = IsHeld_l31c8c8(entity, target);
    if (!canLock)
        return false;
    if (count >= 5 || held || entity == nullptr)
        return false;
    return true;
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
