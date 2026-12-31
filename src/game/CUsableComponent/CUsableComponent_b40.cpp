// CUsableComponent unit (tools/tu_map.py, the name from reflection): a reflected function of the
// component at 8 of the object that reads a bool flag (default true) from the argument's stream and,
// when it changes, stores it at +0xfa and runs an update and one of two virtuals; it returns the int 1
// as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CUsableComponent.h"
#include "reflected/CUsableComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue fn_7100aa41d0(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    char* target = static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    void* stream;
    if (!arg->type)
        stream = nullptr;
    else if (arg->by_reference == 1 || arg->type->m_size > 8)
        stream = arg->data;
    else
        stream = arg;
    bool value = true;
    CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "b", &value);
    bool v = value;
    bool* flag = &reinterpret_cast<CUsableComponent*>(target)->activated;
    if (*flag != v) {
        *flag = v;
        fn_7100a9f7f0(target);
        void** vtable = *reinterpret_cast<void***>(target);
        if (v)
            reinterpret_cast<void (*)(char*)>(vtable[0x2c0 / 8])(target);
        else
            reinterpret_cast<void (*)(char*)>(vtable[0x2c8 / 8])(target);
    }
    s32 one = 1;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &one, false);
    return r;
}
