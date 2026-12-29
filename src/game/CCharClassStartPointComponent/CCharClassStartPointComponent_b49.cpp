// CCharClassStartPointComponent: after the base step (fn_71010c41bc) succeeds, copies the byte at 0x58 of the
// object at 0x10 to 0x79 when that object is a CCharClassStartPointComponent (its class descriptor is the
// static the getter returns).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/CCharClassStartPointComponent.h"
#include "reflected/CStartPointComponent.h"
#include "types.h"
#include "game/UnkComponent.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

extern char g_unk_7172a0a650[] __attribute__((visibility("hidden")));

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
bool CCharClassStartPointComponent_CopyProjectOnFloorFromCharClass(char* self, void* arg) {
    bool r = fn_71010c41bc(reinterpret_cast<UnkBaseComponent*>(self), arg);
    if (r) {
        auto* component = reinterpret_cast<CStartPointComponent*>(self);
        ReflectedObject* o = reinterpret_cast<ReflectedObject*>(component->definition);
        const CType* t = o->refl_GetDynamicClass();
        fn_710116aaa0();
        auto* p = fn_710009d50c(t, reinterpret_cast<const CType*>(g_unk_7172a0a650))
                      ? reinterpret_cast<CCharClassStartPointComponent*>(o)
                      : nullptr;
        component->bProjectOnFloor = p->bProjectOnFloor;
    }
    return r;
}
