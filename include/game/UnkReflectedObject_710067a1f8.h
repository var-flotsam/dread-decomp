#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

// An object whose first virtual function returns its class. UnkWaterEntry_b57 (game/UnkWaterEntry_b57.h),
// UnkActor_71003b4718 (game/UnkActor_71003b4718.h), UnkRodotukAI (game/UnkRodotukAI.h), UnkReflObj
// (game/UnkReflObj.h), UnkObject_710050ccc8 (game/UnkObject_710050ccc8.h), UnkGoliathAI_7100590414
// (game/UnkGoliathAI_7100590414.h) and base::reflection::ReflectedObject (base/reflection/CClass.h) start the same
// way.
struct UnkReflectedObject_710067a1f8 {
    void** vtable;

    const base::reflection::CClass* GetClass() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkReflectedObject_710067a1f8*)>(vtable[0])(this);
    }
};

// Whether the object's class is, or derives from, the one `Class` returns.
template <const base::reflection::CClass* (*Class)()>
static inline bool IsKindOf(UnkReflectedObject_710067a1f8* object) {
    return fn_710009d50c(object->GetClass(), Class());
}
