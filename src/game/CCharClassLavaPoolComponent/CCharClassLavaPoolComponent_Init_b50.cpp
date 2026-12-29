// CCharClassLavaPoolComponent unit (tools/tu_map.py, the name from reflection): after the base step
// (fn_7100900610), keeps the character class (+0x10) when it is a CCharClassLavaPoolComponent
// (fn_710009d50c against the type in the unit's TU data; the getter runs first so the type is
// registered) at +0xca8 and, when +0x21 is set, copies five of its values to +0xc90. Answers the base
// step's result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkLavaPoolComponent_71008fbb64.h"
#include "reflected/CActorComponent.h"
#include "reflected/CCharClassLavaPoolComponent.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

extern CType g_unk_7172733578 __attribute__((visibility("hidden")));  // the class's type

bool fn_7100900610(char* s, void* arg);

static inline CCharClassLavaPoolComponent* AsLavaPool(ReflectedObject* obj) {
    if (__builtin_expect(obj == nullptr, 0))
        return nullptr;
    const CType* type = obj->refl_GetDynamicClass();
    fn_71008fabac();
    return fn_710009d50c(type, &g_unk_7172733578) ? reinterpret_cast<CCharClassLavaPoolComponent*>(obj) : nullptr;
}

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
bool CLavaPoolComponent_InitFromCharClass(char* self, void* arg) {
    bool ok = fn_7100900610(self, arg);
    auto* component = reinterpret_cast<CActorComponent*>(self);
    CCharClassLavaPoolComponent* cls = AsLavaPool(reinterpret_cast<ReflectedObject*>(component->definition));
    auto* pool = reinterpret_cast<UnkLavaPoolComponent_71008fbb64*>(self);
    pool->field_0xca8 = cls;
    if (component->bUseDefaultValues) {
        pool->field_0xc90[0] = cls->fDamagePerTime;
        pool->field_0xc90[1] = cls->fInBetweenDamageTime;
        pool->field_0xc90[2] = cls->fInitTimeDamageIncrease;
        pool->field_0xc90[3] = cls->fDamageIncreaseAmount;
        pool->field_0xc90[4] = cls->fMaxDamage;
    }
    return ok;
}
