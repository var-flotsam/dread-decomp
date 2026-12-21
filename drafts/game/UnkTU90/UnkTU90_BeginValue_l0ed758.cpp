// Unit 90 of tools/tu_map.py (no class hint): the version writer's start of a nested value: it pushes
// an entry, writes the value's name as a CName, and for a dumpable value writes the type's name and a
// length placeholder, else the class name of the value's object. Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU56.h"
#include "game/UnkTU80.h"
#include "game/UnkWriter_b0202.h"
#include "types.h"

using base::global::CName;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::TypedValueRef;
using base::reflection::UnkReflValue;

void fn_71000ed480(UnkWriter_b0202* self, const TypedValueRef* ref);
UnkReflValue fn_71000e8044(void* cls, const base::reflection::AttributeKey& key);

extern char g_unk_7101d58bd0[];

struct UnkNode_l0ed758 {
    CStrId name;             // 0x0
    u64 field_0x8;
    ReflectedObject* object;  // 0x10
};

// The constructor leaves the bytes after the flag unset.
struct UnkEntry_l0ed758 {
    ReflectedObject* key;
    UnkNode_l0ed758* owner;
    bool flag;
    u8 field_0x11[7];
    u64 extra;

    UnkEntry_l0ed758(ReflectedObject* key, UnkNode_l0ed758* owner) : key(key), owner(owner), flag(false), extra(0) {}
};

// The entries follow a 4-byte count, so they are only 4-aligned.
#pragma pack(push, 4)
struct UnkEntryList_l0ed758 {
    u32 count;
    UnkEntry_l0ed758 entries[1];
};
#pragma pack(pop)

s32 fn_71000ed758(UnkWriter_b0202* self, void* unused, UnkNode_l0ed758* node, const CType* type) {
    UnkEntryList_l0ed758* list = reinterpret_cast<UnkEntryList_l0ed758*>(self);
    u32 count = list->count;
    UnkEntry_l0ed758& entry = list->entries[count];
    entry = UnkEntry_l0ed758(node->object, node);
    list->count = count + 1;

    {
        CName nodeName(base::global::PrecomputedHash(), node->name.data->Key());
        TypedValueRef nameRef = {base::reflection::ValueType<CName>(), &nodeName};
        fn_71000ed480(self, &nameRef);
    }

    bool dumpable = false;
    bool isBool = false;
    {
        UnkReflValue value = fn_71000e8044(node, base::reflection::attr::bBinaryDumpable());
        if (value.type) {
            isBool = fn_710009d50c(value.type, base::reflection::ValueType<bool>());
            if (isBool) {
                void* address = value.by_reference == 1 || value.type->m_size > 8 ? value.data : &value;
                dumpable = *static_cast<u8*>(address) != 0;
            }
        }
        fn_71000a1c60(&value);
    }
    if (dumpable && isBool) {
        entry.flag = true;
        CRntFile_WriteFormat(self->file, "s", reinterpret_cast<const CType*>(g_unk_7101d58bd0)->sName.Text());
        entry.extra = self->file->position;
        CRntFile_WriteFormat(self->file, "i", 0);
        return 1;
    }

    ReflectedObject* object = node->object;
    CStrId name = base::global::CStrId::Empty();
    if (fn_710009d760(object, reinterpret_cast<const CType*>(fn_710009bedc()))) {
        if (!type)
            type = fn_710009c640(object);
        name = type->sName;
    }
    if (name.data != &g_string_pool->empty) {
        CName hashed(base::global::PrecomputedHash(), name.data->Key());
        TypedValueRef ref = {base::reflection::ValueType<CName>(), &hashed};
        fn_71000ed480(self, &ref);
    }
    return 1;
}
