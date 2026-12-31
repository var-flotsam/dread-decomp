// CModelUpdaterComponent unit (tools/tu_map.py, the name from reflection): reflected functions that
// read three floats from the argument's stream into a vector of the object at 8 (at +0x100 or
// +0x10c), run the virtual at 0xa8, and return the int 1 as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkModelUpdater_ovb0032.h"
#include "game/UnkTU218.h"
#include "types.h"

using base::reflection::UnkReflValue;

using base::math::CVector3D;

template <u32 Offset>
static inline UnkReflValue ReadVector_b40a3(char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    char* target = static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    void* stream;
    if (!arg->type)
        stream = nullptr;
    else if (arg->by_reference == 1 || arg->type->m_size > 8)
        stream = arg->data;
    else
        stream = arg;
    {
        f32 x, y, z;
        CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "fff", &x, &y, &z);
        *reinterpret_cast<CVector3D*>(target + Offset) = CVector3D{x, y, z};
    }
    void** vtable = *reinterpret_cast<void***>(target);
    reinterpret_cast<void (*)(char*, f32)>(vtable[0xa8 / 8])(target, 0.0f);
    s32 one = 1;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &one, false);
    return r;
}

UnkReflValue fn_71011747bc(void*, char* obj, UnkReflValue* const* args) {
    return ReadVector_b40a3<0x100>(obj, args);
}

UnkReflValue fn_7101174880(void*, char* obj, UnkReflValue* const* args) {
    return ReadVector_b40a3<0x10c>(obj, args);
}

// Reads a name and a flag from the argument's stream and, when the object at 8 has the component at
// +0x50, passes the name's hash and the flag to fn_7100199420 on the component's owner; returns 1
// when it did, else 0.
UnkReflValue fn_71011745dc(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    auto* target =
        static_cast<UnkModelUpdater_ovb0032*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    void* stream;
    if (!arg->type)
        stream = nullptr;
    else if (arg->by_reference == 1 || arg->type->m_size > 8)
        stream = arg->data;
    else
        stream = arg;
    char name[0x80];
    bool flag;
    CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "sb", name, &flag);
    s32& done = *reinterpret_cast<s32*>(name);
    s32 v = 0;
    if (target->model) {
        u64 hash;
        fn_710006663c(&hash, name);
        if (UnkModel_ovb0032* model = target->model)
            fn_7100199420(model->slots->parts, &hash, flag);
        v = 1;
    }
    done = v;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &done, false);
    return r;
}
