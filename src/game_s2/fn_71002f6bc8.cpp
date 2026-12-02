// Creates an object through the global allocator from a type description: the description is
// chosen by whether the source's first word equals the global's, checked with the is-kind-of
// test (fn_710009d50c), and, when it has a constructor hook (CType::m_construct), its storage is
// allocated (CType::m_size, alignment 8) and constructed through the hook. Returns the object or
// null.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2527.h"
#include "types.h"

using base::reflection::CClass;

struct UnkSource_2f6bc8 {
    u64 field_0x0;
};

// NON_MATCHING(functional): Conditions differ from the original (the two description calls are laid out the other way round: the branch on the comparison is b.ne where the original has b.eq); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void* fn_71002f6bc8(void* self, UnkSource_2f6bc8* source, u32 flags) {
    const CClass* desc = source->field_0x0 == g_unk_71727b9db0 ? fn_71002effc4() : fn_71002e970c();
    if (fn_710009d50c(desc, fn_7100016894()) && desc->m_construct) {
        void* obj = GetDefaultAllocator()->Allocate(desc->m_size, 8, flags);
        if (obj)
            reinterpret_cast<void (*)(void*)>(desc->m_construct)(obj);
        return obj;
    }
    return nullptr;
}
