// GUI::CModel3D unit (tools/tu_map.py, the name from reflection): a reflected getter that returns a copy of the
// CStrId at +0x1a0 of the object at 8 as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/GUI/CModel3D.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue CModel3D_InvokeGetter_EntityDefCharClass(void*, char* obj) {
    auto* target = static_cast<GUI::CModel3D*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    base::global::CStrId value = target->EntityDefCharClass;
    const base::reflection::CType* type = base::reflection::ValueType<base::global::CStrId>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
