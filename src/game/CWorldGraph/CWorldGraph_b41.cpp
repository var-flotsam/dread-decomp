// CWorldGraph unit (tools/tu_map.py, the name from reflection): a reflected function of the object at 8
// that passes a u32 argument and two nullable arguments to fn_7100acc2f0 and returns the node it finds
// by reference, typed as SWorldGraphNode (the class object g_unk_7172755e70, named where
// fn_7100adcf10 registers it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU1629.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkReflType;
void* CWorldGraph_InsertNodeAt(char* self, u32 value, void* arg1, void* arg2);

static inline void* ArgPtr_b41a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_7100accfc8(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* target = static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    u32 value = *base::reflection::refl_ArgValue<u32>(&a[0]);
    void* p1 = ArgPtr_b41a3(&a[1]);
    void* p2 = ArgPtr_b41a3(&a[2]);
    void* node = CWorldGraph_InsertNodeAt(target, value, p1, p2);
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, reinterpret_cast<const CType*>(&g_type_SWorldGraphNode), node, true);
    return r;
}
