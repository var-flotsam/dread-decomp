// CFXComponent unit (tools/tu_map.py, the name from reflection): a reflected function that reads a
// name and two flags (the second defaulting to false) from the argument's stream and passes the
// name's hash and the flags to fn_710114fe8c on the object at 8; it returns the int 0 as a reflected
// value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkWorld;

UnkReflValue fn_710115790c(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    UnkWorld* target = static_cast<UnkWorld*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    void* stream;
    if (!arg->type)
        stream = nullptr;
    else if (arg->by_reference == 1 || arg->type->m_size > 8)
        stream = arg->data;
    else
        stream = arg;
    {
        char name[0x80];
        bool a;
        bool b = false;
        CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "sbb", name, &a, &b);
        u64 hash;
        fn_710006663c(&hash, name);
        u32 fa = a;
        u32 fb = b;
        fn_710114fe8c(target, hash, fa, fb);
    }
    s32 zero = 0;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &zero, false);
    return r;
}
