// Unit 347 (tools/tu_map.py, no name hint): a reflected function, the shape of fn_7101115b5c
// (CAIComponent), that passes its first two arguments (null when an argument has no type) to
// fn_71002634f8 on the object at 8 and returns its pointer result as a reflected value described by fn_71002295ac.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

void* fn_71002634f8(char* self, void* a, void* b);
struct UnkEnumType;
UnkEnumType* fn_71002295ac();  // the signature src/game_s7/fn_710024cc40.cpp declares

static inline void* ArgPtr_b41a1(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_7100264040(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* target = static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    void* p0 = ArgPtr_b41a1(&a[0]);
    void* p1 = ArgPtr_b41a1(&a[1]);
    void* v = fn_71002634f8(target, p0, p1);
    const auto* type = reinterpret_cast<const base::reflection::CType*>(fn_71002295ac());
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}
