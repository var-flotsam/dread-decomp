// CLifeComponent unit (tools/tu_map.py, the name from reflection): a reflected function that reads
// a string from the argument's stream into the string at +0xb0 of the component at 8 and returns
// the int 0 as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/global/CRntString.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CLifeComponent.h"
#include "types.h"

using base::reflection::UnkReflValue;

UnkReflValue fn_7101161298(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    CLifeComponent* target =
        static_cast<CLifeComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    void* stream;
    if (!arg->type)
        stream = nullptr;
    else if (arg->by_reference == 1 || arg->type->m_size > 8)
        stream = arg->data;
    else
        stream = arg;
    const char* str;
    CRntFile_ReadCString(stream, &str);
    CRntString_AssignCString(&target->on_damaged_callback, str);
    s32 zero = 0;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &zero, false);
    return r;
}
