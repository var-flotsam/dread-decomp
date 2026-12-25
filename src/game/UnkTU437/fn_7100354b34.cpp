// Unit 437 (aim component): true unless the hit's collider is a CCollisionComponent whose owner is
// playing one of the listed animation classes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAimComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkColliderOwner {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkColliderComponent : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkColliderOwner* owner;  // 0x30
};

struct UnkColliderRef_l354b34 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkColliderHit {
    u8 pad_0x0[0x10];
    UnkColliderRef_l354b34* collider;  // 0x10
};

struct __attribute__((packed)) UnkClassList {
    u32 count;
    const CClass* classes[1];
};

struct UnkAimFilter {
    u8 pad_0x0[0x10];
    UnkClassList* ignored;  // 0x10
};

// The hit an aim target holds in its first slot.
static inline UnkColliderHit* HitOf(const UnkAimTarget* target) {
    return static_cast<UnkColliderHit*>(target->slot.ptr);
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_7100354b34(UnkAimFilter* self, const UnkAimTarget* target) {
    if (!HitOf(target))
        return true;
    UnkColliderRef_l354b34* collider = HitOf(target)->collider;
    if (!collider || !collider->component)
        return true;
    if (!fn_710009d50c(collider->component->refl_GetDynamicClass(), fn_710085fc44()))
        return true;
    ReflectedObject* object = HitOf(target)->collider->component;
    UnkColliderComponent* component =
        fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44()) ? static_cast<UnkColliderComponent*>(object) : nullptr;
    UnkColliderOwner* owner = component->owner;
    if (!owner)
        return true;
    UnkClassList* list = self->ignored;
    UnkAnimationComponent* animation = owner->animation;
    u32 count = list->count;
    const CClass* const* it = list->classes;
    if (count == 0 || !animation)
        return true;
    for (const CClass* const* end = it + count; it != end; ++it) {
        if (fn_710117b348(animation, *it))
            return false;
    }
    return true;
}
