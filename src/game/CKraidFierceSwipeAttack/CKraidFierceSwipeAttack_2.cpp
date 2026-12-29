// CKraidFierceSwipeAttack: fn_71005f4444 drops the weak handle at +0x50 (first handing its target
// the object at +0x38, fn_710117b3f0), runs fn_71005f2020, then sets the flag at +0x149e1 of the
// actor's AI component (+0x240) cast to CKraidAIComponent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkLinkedAttack.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CKraidAIComponent.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkKraidFierceSwipe;  // a UnkLinkedAttack

void fn_71005f2020(UnkKraidFierceSwipe* self);

void fn_71005f4444(UnkKraidFierceSwipe* self) {
    auto* attack = reinterpret_cast<UnkLinkedAttack*>(self);
    if (WeakHandle* handle = attack->field_0x50) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, attack->field_0x38);
        ResetRef(&attack->field_0x50);
    }
    fn_71005f2020(self);
    ReflectedObject* ai = static_cast<ReflectedObject*>(attack->field_0x8->field_0x240);
    auto* kraid = reinterpret_cast<CKraidAIComponent*>(
        fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74()) ? ai : nullptr);
    kraid->field_0x149e1 = true;
}
