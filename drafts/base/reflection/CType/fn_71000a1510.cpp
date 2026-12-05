// base::reflection::CType's unit (81): its static initialiser. Builds the unit's two string ids, registers
// the unit's type object, then builds and registers the "void" type. Names and layouts are placeholders.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"

using base::global::CStrId;
using base::reflection::CType;

// The unit's data (its statics, merged into one block).
struct UnkCTypeUnitData {
    CStrId sources;
    CStrId binaries;
    u8 pad_0x10[0x18];
    u8 type_0x28[1];  // a type object registered below
};
extern UnkCTypeUnitData g_unk_7101d5b5c0 __attribute__((visibility("hidden")));
extern void* g_unk_7101a1b540[];  // CType's vtable

void fn_71000a1510() {
    UnkCTypeUnitData& unit = g_unk_7101d5b5c0;
    new (&unit.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &unit.sources, &g_unk_7101a19000);
    new (&unit.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &unit.binaries, &g_unk_7101a19000);
    fn_710009c7b8();
    // The registry's list argument is not read by fn_710009ec00 (the original, which shares its unit,
    // leaves the register as it is).
    fn_710009ec00(nullptr, unit.type_0x28);

    {
        CStrId name("void", true);
        CType& type = g_unk_7101d5af48;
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
    fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_710009cc04), &g_unk_7101d5af48, &g_unk_7101a19000);
    fn_710009ec00(nullptr, &g_unk_7101d5af48);
}
