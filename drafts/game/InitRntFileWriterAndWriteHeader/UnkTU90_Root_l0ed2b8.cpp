// Unit 90 of tools/tu_map.py (no class hint): the version writer's start of the root value: pushes an
// entry for its type (owned as the previous entry is), writes the name "Root", then, for a pointer
// type, the type's name as a CName. Names and layouts are placeholders.
#include "base/global/CName.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkWriter_b0202.h"
#include "types.h"

using base::global::CName;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::TypedValueRef;

struct UnkVersionEntry;
struct UnkVersionWriter_A1b71;

void fn_71000ed480(UnkWriter_b0202* self, const TypedValueRef* ref);

// The constructor leaves the bytes after the flag unset.
struct UnkWriterEntry_l0ed2b8 {
    const CType* type;  // 0x0
    u64 owner;          // 0x8
    bool flag;          // 0x10
    u8 field_0x11[7];
    u64 extra;  // 0x18

    UnkWriterEntry_l0ed2b8(const CType* type, u64 owner) : type(type), owner(owner), flag(false), extra(0) {}
};

// The entries follow a 4-byte count, so they are only 4-aligned.
#pragma pack(push, 4)
struct UnkWriterList_l0ed2b8 {
    u32 count;
    UnkWriterEntry_l0ed2b8 entries[1];
};
#pragma pack(pop)

s32 fn_71000ed2b8(UnkVersionWriter_A1b71* writer, UnkVersionEntry* entry) {
    UnkWriter_b0202* self = reinterpret_cast<UnkWriter_b0202*>(writer);
    UnkWriterList_l0ed2b8* list = reinterpret_cast<UnkWriterList_l0ed2b8*>(writer);
    const CType* type = reinterpret_cast<const CType*>(entry);
    u32 count = list->count;
    list->entries[count] = UnkWriterEntry_l0ed2b8(type, count ? list->entries[count - 1].owner : 0);
    list->count = count + 1;

    CName root("Root");
    CRntFile_Write(self->file, &root, sizeof(root));

    CStrId name = base::global::CStrId::Empty();
    if (fn_710009d760(reinterpret_cast<const ReflectedObject*>(entry), reinterpret_cast<const CType*>(fn_710009bedc())))
        name = type->sName;
    if (name.data != &g_string_pool->empty) {
        CName hashed(base::global::PrecomputedHash(), name.data->Key());
        TypedValueRef value = {base::reflection::ValueType<CName>(), &hashed};
        fn_71000ed480(self, &value);
    }
    return 1;
}
