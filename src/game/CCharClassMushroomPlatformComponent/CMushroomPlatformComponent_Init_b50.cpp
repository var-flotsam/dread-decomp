// CCharClassMushroomPlatformComponent unit (tools/tu_map.py, the name from reflection): after the base
// step (fn_710115fbe4), keeps the character class (+0x10) when it is a
// CCharClassMushroomPlatformComponent (fn_710009d50c against the type in the unit's TU data; the getter
// runs first so the type is registered) at +0x520, copies two of its values when +0x21 is set, and
// succeeds only when both the base step did and the class is one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/CCharClassMushroomPlatformComponent.h"
#include "reflected/CMushroomPlatformComponent.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

extern CType g_unk_717272c1a8 __attribute__((visibility("hidden")));  // the class's type

bool fn_710115fbe4(char* s, void* arg);

static inline CCharClassMushroomPlatformComponent* AsMushroom(ReflectedObject* obj) {
    if (__builtin_expect(obj == nullptr, 0))
        return nullptr;
    const CType* type = obj->refl_GetDynamicClass();
    fn_710088a0bc();
    return fn_710009d50c(type, &g_unk_717272c1a8) ? reinterpret_cast<CCharClassMushroomPlatformComponent*>(obj)
                                                  : nullptr;
}

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
bool fn_710088a88c(char* self, void* arg) {
    bool ok = fn_710115fbe4(self, arg);
    auto* component = reinterpret_cast<CMushroomPlatformComponent*>(self);
    CCharClassMushroomPlatformComponent* cls = AsMushroom(reinterpret_cast<ReflectedObject*>(component->definition));
    asm("" : "+r"(cls));  // the original tests the stored class again instead of threading the jumps
    component->mushroom_platform_def = cls;
    if (cls && component->bUseDefaultValues) {
        component->fAlertTimeToRetract = cls->fTimeToRetract;
        component->fRetractedTimeToRelax = cls->fRetractedTime;
    }
    return ok & (cls != nullptr);
}
