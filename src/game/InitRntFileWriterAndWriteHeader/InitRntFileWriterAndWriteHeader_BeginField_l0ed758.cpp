// Unit 90 of tools/tu_map.py: the version writer's start of a field: it pushes an entry for the field's type,
// writes the field's name as a CName, then for a field with the attribute "bBinaryDumpable" a type name and a
// placeholder for the length, else the type's name when it is a pointer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU56.h"
#include "game/UnkTU80.h"
#include "game/UnkWriter_b0202.h"
#include "types.h"

using base::global::CName;
using base::global::CStrId;
using base::reflection::AttributeKey;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::TypedValueRef;
using base::reflection::UnkReflValue;

void fn_71000ed480(UnkWriter_b0202* self, const TypedValueRef* ref);
UnkReflValue fn_71000e8044(void* cls, const AttributeKey& key);

extern u8 g_unk_7101d58bd0[];  // a type descriptor

// The constructor leaves the bytes after the flag unset.
struct UnkEntry_l0ed758 {
    const void* key;
    const CVariable* owner;
    bool flag;
    u8 field_0x11[7];
    u64 extra;

    UnkEntry_l0ed758(const void* key, const CVariable* owner) : key(key), owner(owner), flag(false), extra(0) {}
};

// The entries follow a 4-byte count, so they are only 4-aligned.
#pragma pack(push, 4)
struct UnkEntryList_l0ed758 {
    u32 count;
    UnkEntry_l0ed758 entries[1];

    UnkEntry_l0ed758& Add(UnkEntry_l0ed758 entry) {
        u32 index = count;
        entries[index] = entry;
        count = index + 1;
        return entries[index];
    }

    // Adds an entry for `key` that keeps the owner of the one before it.
    UnkEntry_l0ed758& Push(const void* key) {
        const CVariable* owner = count ? entries[count - 1].owner : nullptr;
        return Add(UnkEntry_l0ed758(key, owner));
    }
};
#pragma pack(pop)

// The value as a bool: false when it is none, else true with the value in `out`.
static inline bool GetBool(const UnkReflValue& value, bool* out) {
    if (!value.type || !fn_710009d50c(value.type, base::reflection::ValueType<bool>()))
        return false;
    const void* address = value.by_reference == 1 || value.type->m_size > 8 ? value.data : &value;
    *out = *static_cast<const u8*>(address) != 0;
    return true;
}

// Whether the field has the attribute "bBinaryDumpable" set.
static inline bool IsDumpable(const CVariable* field) {
    UnkReflValue value = fn_71000e8044(const_cast<CVariable*>(field), base::reflection::attr::bBinaryDumpable());
    bool dumpable = false;
    bool found = GetBool(value, &dumpable);
    fn_71000a1c60(&value);
    return dumpable && found;
}

static inline void WriteName(UnkWriter_b0202* self, const CStrId& name) {
    CName hashed(base::global::PrecomputedHash(), name.data->Key());
    TypedValueRef ref = {base::reflection::ValueType<CName>(), &hashed};
    fn_71000ed480(self, &ref);
}

s32 fn_71000ed758(UnkReadTarget* target, const CClass* cls, const CVariable* field, const CType* type) {
    UnkWriter_b0202* self = reinterpret_cast<UnkWriter_b0202*>(target);
    UnkEntryList_l0ed758* list = reinterpret_cast<UnkEntryList_l0ed758*>(self);
    UnkEntry_l0ed758& entry = list->Push(field->type);
    entry.owner = field;

    WriteName(self, field->name);
    if (IsDumpable(field)) {
        entry.flag = true;
        CRntFile_WriteFormat(self->file, "s", reinterpret_cast<const CType*>(g_unk_7101d58bd0)->sName.Text());
        entry.extra = self->file->position;
        CRntFile_WriteFormat(self->file, "i", 0);
        return 1;
    }

    ReflectedObject* object = reinterpret_cast<ReflectedObject*>(const_cast<CType*>(field->type));
    CStrId name = base::global::CStrId::Empty();
    if (fn_710009d760(object, reinterpret_cast<const CType*>(fn_710009bedc()))) {
        if (!type)
            type = fn_710009c640(object);
        name = type->sName;
    }
    if (name.data != &g_string_pool->empty)
        WriteName(self, name);
    return 1;
}
