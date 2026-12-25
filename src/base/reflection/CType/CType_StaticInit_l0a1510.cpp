// base::reflection::CType's unit (81): its static initialiser. Builds the unit's two string ids,
// registers the unit's class, then builds and registers the "void" type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"

using base::global::CStrId;
using base::reflection::CType;

// The unit's data (its statics, merged into one block).
struct UnkCTypeUnitData_l0a1510 {
    alignas(CStrId) u8 ids[2 * sizeof(CStrId)];
    u8 pad_0x10[0x18];
    u8 type_0x28[1];  // registered below
};
extern UnkCTypeUnitData_l0a1510 g_unk_7101d5b5c0 __attribute__((visibility("hidden")));
extern void* g_unk_7101a1b540[];  // CType's vtable

// Adds a type to the registry. fn_710009ec00 (src/base/reflection/CType.cpp, the same unit in the original)
// does not read its list argument, and the calls from this unit leave it unloaded.
static inline void RegisterType(void* type) {
    using RegisterFn = void (*)(UnkNoArg, void*);
    reinterpret_cast<RegisterFn>(&fn_710009ec00)(UnkNoArg(), type);
}

void fn_71000a1510() {
    CStrId* ids = reinterpret_cast<CStrId*>(g_unk_7101d5b5c0.ids);
    new (&ids[0]) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &ids[0], g_unk_7101a19000);
    new (&ids[1]) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &ids[1], g_unk_7101a19000);
    fn_710009c7b8();
    RegisterType(g_unk_7101d5b5c0.type_0x28);

    CType& type = base::reflection::TypeObject<void>::object;
    {
        CStrId name("void", true);
        *reinterpret_cast<void***>(&type) = &g_unk_7101a1b540[2];
        new (&type.sName) CStrId(name);
        type.m_kind = -1;
        type.m_size = 0;
        type.m_flags = 0;
        type.m_ownHash = -1;
        type.m_construct = nullptr;
        type.m_copyConstruct = nullptr;
        type.m_moveConstruct = nullptr;
        type.m_destroy = nullptr;
        type.m_copyAssign = nullptr;
        type.m_moveAssign = nullptr;
        type.m_equals = nullptr;
        type.m_hash = nullptr;
        type.m_typeOf = nullptr;
        type.m_addAttributes = nullptr;
        type.m_parent = nullptr;
        type.m_attributes = nullptr;
        type.m_nextRegistered = nullptr;
        new (&type.m_derivedTypes) base::global::CRntVector<CType*>;
        new (&type.m_conversions) base::global::CRntSmallDictionary<u64, base::reflection::TypeConverter*>(0x3e);
    }
    fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_710009cc04), &type, g_unk_7101a19000);
    RegisterType(&type);
}
