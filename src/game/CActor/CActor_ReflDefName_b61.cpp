// CActor unit (tools/tu_map.py, hint from reflection): a reflected getter (fn_710023e1ac) that answers,
// by reference, the string id at +0x98 of the actor's definition (+0x28, cast to CActorDef), or the
// global empty id when either of the actor's own ids at +0x18 (string pool) and +0x20 (file-path
// pool) is empty. The cast's null is not checked before taking the field.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkActorDef_b61 {
    u8 pad_0x0[0x98];
    base::global::CStrId field_0x98;
};

struct UnkActorIds_b61 {
    u8 pad_0x0[0x18];
    base::global::StringPoolEntry* name;  // 0x18
    base::global::StringPoolEntry* path;  // 0x20
    ReflectedObject* def;                 // 0x28
};

UnkReflValue CActor_InvokeGetter_sActorDefName(void*, char* obj) {
    auto* self = static_cast<UnkActorIds_b61*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    const base::global::CStrId* value = &base::global::CStrId::Empty();
    if (self->name != &g_string_pool->empty && self->path != &g_file_path_pool->empty) {
        ReflectedObject* def = self->def;
        if (def && !fn_710009d50c(reinterpret_cast<const CType*>(def->refl_GetDynamicClass()),
                                  reinterpret_cast<const CType*>(fn_7100254b14())))
            def = nullptr;
        value = &reinterpret_cast<UnkActorDef_b61*>(def)->field_0x98;
    }
    const CType* type = base::reflection::ValueType<base::global::CStrId>();
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, type, value, true);
    return r;
}
