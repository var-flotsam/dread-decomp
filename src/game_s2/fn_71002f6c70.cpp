// Creates an object through the global allocator from a type description: the description is
// chosen by whether the source's type id is the global's, checked with the is-kind-of test
// (fn_710009d50c), and, when it has a constructor hook (CType::m_construct), its storage is allocated
// (CType::m_size, alignment 8) and constructed through the hook. Returns the object or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2527.h"
#include "types.h"

using base::reflection::CClass;

struct UnkSource_2f6c70 {
    const void* type_id;
};

void* fn_71002f6c70(void* self, UnkSource_2f6c70* source, u32 flags) {
    const void* def_id = *reinterpret_cast<const void* const*>(&g_unk_71727b9db0);
    const CClass* desc = source->type_id == def_id ? fn_71002effc4() : fn_71002e970c();
    if (fn_710009d50c(desc, fn_7100016894()) && desc->m_construct) {
        void* obj = GetDefaultAllocator()->Allocate(desc->m_size, 8, flags);
        if (obj)
            reinterpret_cast<void (*)(void*)>(desc->m_construct)(obj);
        return obj;
    }
    return nullptr;
}
