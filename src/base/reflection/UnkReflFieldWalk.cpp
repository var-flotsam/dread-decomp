// A walk over a reflected object's fields (tools/tu_map.py: unit 85, next to the state checksum
// src/game_s1/fn_71000e81e8.cpp). A field record (0xb0 bytes) has the field's offset (or ~0 when
// it is reached through its accessor), its type, an accessor object and a small attribute map
// (keys and values side by side). A field with the attribute the reflection singleton keeps at
// +0xda8 is handed to fn_71000e7a80 with that attribute's value; a field of a class type is
// entered and its own fields walked with the field's object. Holds fn_71000e7b5c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkReflFieldObject.h"
#include "game/UnkReflValueArg.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

// What the accessor's read takes besides the object (both null here).
struct UnkReflReadArgs {
    void* field_0x0 = nullptr;
    void* field_0x8 = nullptr;

    UnkReflReadArgs() {}
    UnkReflReadArgs(const UnkReflReadArgs& other) : field_0x0(other.field_0x0), field_0x8(other.field_0x8) {}
};

struct UnkReflAccessor {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkReflValue Read(const UnkReflFieldObject* obj, UnkReflReadArgs args,
                              bool flag);
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual bool HasValue();
};

struct UnkReflField;

// A class type as the walk sees it: its fields at +0xe8 and their count at +0xf8.
struct UnkReflFieldClass : ReflectedObject {
    u8 pad_0x8[0xe0];
    UnkReflField* fields;
    u8 pad_0xf0[0x8];
    u32 field_count;
};

struct UnkReflField {
    u8 pad_0x0[0x8];
    u32 offset;  // ~0: reached through the accessor
    u8 pad_0xc[0x4];
    UnkReflFieldClass* type;
    UnkReflAccessor* accessor;
    u8 pad_0x20[0x8];
    void* field_0x28;
    u8 pad_0x30[0x8];
    UnkReflValue* attr_values;
    u64* attr_keys;
    u32 attr_count;
    u8 pad_0x4c[0x64];

    UnkReflValue* AttrEnd() { return attr_values + attr_count; }
    UnkReflValue* FindAttr(const u64& key) {
        for (u64 i = 0; i < attr_count; ++i) {
            if (attr_keys[i] == key)
                return attr_values + i;
        }
        return AttrEnd();
    }
};
static_assert(sizeof(UnkReflField) == 0xb0, "UnkReflField layout");

// Where a reflected value's data is: inline when it fits in 8 bytes, else through field_0x0.
static inline void* UnkReflValueData(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}

inline UnkReflValue CopyValue_l0e7b5c(UnkReflValue* from) {
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = from->alloc_flags;
    fn_71000a18d4(&r, from->type, UnkReflValueData(from), false);
    return r;
}

// The object a field holds, with its type: at its offset in the object, or the value its accessor gives.
// An inline value is read through `ptr` after it is destroyed, as in the original.
static inline UnkReflFieldObject FieldObject_l0e7b5c(UnkReflField* self, const UnkReflFieldObject* obj) {
    char* type;
    void* ptr;
    if (self->offset != 0xFFFFFFFF) {
        type = reinterpret_cast<char*>(self->type);
        ptr = static_cast<char*>(obj->ptr) + self->offset;
        if (ptr)
            type = fn_710009dcd8(type, ptr);
    } else {
        UnkReflValue v = self->accessor->Read(obj, UnkReflReadArgs(), false);
        type = const_cast<char*>(reinterpret_cast<const char*>(v.type));
        ptr = UnkReflValueData(&v);
        fn_71000a1c60(&v);
    }
    return {fn_710009dcd8(type, ptr), ptr};
}

bool fn_71000e7b5c(UnkReflField* self, const UnkReflFieldObject* obj) {
    if (!self->field_0x28 && self->offset == 0xFFFFFFFF &&
        !(self->accessor && self->accessor->HasValue()))
        return false;
    // The attribute keys are string ids' entries, compared as words.
    const u64& key = reinterpret_cast<const u64&>(GameManagerIdTable().field_0xda8);
    UnkReflValue* it = self->FindAttr(key);
    UnkReflValue attr = it != self->AttrEnd() ? CopyValue_l0e7b5c(it) : base::reflection::refl_EmptyValue();
    if (attr.type) {
        UnkReflValueArg arg;
        fn_71000a1710(&arg, &attr);
        bool result = SetReflectedFieldValue(self, obj, &arg);
        fn_71000a1c60(&attr);
        return result;
    }
    UnkReflFieldClass* cls = self->type;
    if (cls && fn_710009d50c(cls->refl_GetDynamicClass(), fn_7100096100())) {
        if (self->offset != 0xFFFFFFFF || (self->accessor && self->accessor->HasValue())) {
            UnkReflFieldObject inner = FieldObject_l0e7b5c(self, obj);
            for (UnkReflField *f = cls->fields, *end = f + cls->field_count; f != end; ++f)
                fn_71000e7b5c(f, &inner);
        }
    }
    fn_71000a1c60(&attr);
    return false;
}
