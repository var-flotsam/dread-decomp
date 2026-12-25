// Reflection getters (invokers) that always return true as a reflected bool, the counterpart of
// fn_7100711508 (which returns false): fn_7100254728 and fn_7100254784. Each is followed by a
// setter that ignores its argument (fn_7100254770, fn_71002547cc). Called only through their
// function descriptors.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

static inline UnkReflValue ReturnTrue() {
    bool value = true;
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

UnkReflValue CActorComponentDef_InvokeGetter_bPrePhysicsUpdateInEditor() { return ReturnTrue(); }

UnkReflValue CActorComponentDef_InvokeGetter_bPostPhysicsUpdateInEditor() { return ReturnTrue(); }

// Identical copies: fn_710094fe70, fn_71009f0f7c.
UnkReflValue CMorphBallMovement_InvokeGetter_bIsMorphBall() { return ReturnTrue(); }
UnkReflValue CSamusMovement_InvokeGetter_m_bIsSamus() { return ReturnTrue(); }
