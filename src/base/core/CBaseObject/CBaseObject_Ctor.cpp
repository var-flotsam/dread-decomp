// base::core::CBaseObject's unit (unit 29 of tools/tu_map.py): the constructor of a class
// (vtable g_unk_7101a196f0) that makes sure base::core::CBaseObject's class exists
// (CBaseObject::refl_GetClass), then runs fn_71000e7b5c over each 0xb0-byte entry of that class's array at
// +0xe8 (g_unk_7101d4ea78, inside the getter's static) with the object's dynamic class and the
// object as the context, as fn_7100023854 does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkClassEntry.h"
#include "base/UnkClassEntryContext.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU85.h"
#include "reflected/base/core/CBaseObject.h"
#include "types.h"

using base::reflection::CClass;

extern void* g_unk_7101a196f0[];
extern base::global::CRntSmallDictionary<u64, base::reflection::CVariable> g_unk_7101d4ea78
    __attribute__((visibility("hidden")));

// The entry walk's types as src/base/core/CBaseObject/fn_7100023854.cpp declares them.
struct UnkNode;

struct UnkBaseObject_7100024e38 {
    void** vtable;

    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkBaseObject_7100024e38*)>(vtable[0])(this); }
};

void fn_7100024e38(UnkBaseObject_7100024e38* self) {
    self->vtable = g_unk_7101a196f0 + 2;
    base::core::CBaseObject::refl_GetClass();
    const CClass* cls = self->vf_0x0();
    u32 count = g_unk_7101d4ea78.count;
    UnkClassEntryContext context;
    context.cls = cls;
    context.object = reinterpret_cast<UnkNode*>(self);
    base::reflection::CVariable* entry = g_unk_7101d4ea78.values;
    for (auto* end = entry + count; entry != end; ++entry)
        fn_71000e7b5c(reinterpret_cast<UnkClassEntry*>(entry), &context);
}
