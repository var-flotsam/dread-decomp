// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py, the name from reflection): a reflected
// function of the object at 8 that passes a u32 argument and a second (nullable) argument to
// fn_7100eef488 and returns the pointer it gives (typed by fn_7100ef0e00). Same shape as
// fn_71011dc794.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

void* fn_7100eef488(char* self, u32 index, void* arg);

static inline void* ArgPtr_b41a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_7100ef1140(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* target = static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    u32 index = *base::reflection::refl_ArgValue<u32>(&a[0]);
    void* p1 = ArgPtr_b41a3(&a[1]);
    void* v = fn_7100eef488(target, index, p1);
    const CType* type = fn_7100ef0e00();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}
