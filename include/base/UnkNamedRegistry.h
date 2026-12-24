#pragma once

// A registry of objects keyed by "<prefix>|<short class name>" (fn_7100072940 and 181 identical
// copies, one per instantiation in the original). The object's class comes from its first
// virtual; the short name is the class name after the last "::". Names are placeholders.
//
// Names, layouts and comments in this file: (checked #1411)

#include <string.h>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base {

// The type name's entry in the string pool (base::global::StringPoolEntry): the text, and at +0x44 the
// counter each read of it raises. What vf_0x0 below returns is the object's reflected type (CType), whose
// sName is at +8.
struct UnkTypeNameEntry {
    u8 unk_0x0[0x10];
    const char* text;
    u8 unk_0x18[0x2c];
    // A union member: the original reloads the name's pointer after the increment.
    union {
        s32 reads;
    };
};

struct UnkNamedTypeRef {
    void* unk_0x0;
    UnkTypeNameEntry* name;
};

struct UnkNamedObject {
    virtual UnkNamedTypeRef* vf_0x0();
    global::CStrId field_0x8;   // the prefix
    global::CStrId field_0x10;  // the short class name
};

// A key: a global::CRntString (the same layout), built by CRntString's constructor from a C string
// (fn_710007e704).
struct UnkNamedEntry {
    u8 unk_0x0[0x30];
};

// Two parallel arrays, laid out as CRntSmallDictionary's: the values (`objects`) and their keys.
struct UnkNamedRegistry {
    UnkNamedObject** objects;
    UnkNamedEntry* keys;
    // A union member: the original reloads the count after storing the object pointer.
    union {
        u32 count;
    };
    u32 capacity;
    u32 step;
};

}  // namespace base

void CRntString_ConstructFromCString(base::UnkNamedEntry* entry, const char* key);
void CRntString_CopyConstruct(base::UnkNamedEntry* dst, const base::UnkNamedEntry* src);
void fn_710007547c(base::UnkNamedRegistry* registry, u32 capacity);
void fn_7100136f38(base::UnkNamedObject* obj);

namespace base {

// Tag is the placeholder for the original's template argument; the code doesn't depend on it.
template <class Tag>
UnkNamedObject* refl_RegisterNamed(UnkNamedRegistry* reg, UnkNamedObject* obj, const char* prefix) {
    char key[0x80] = {};
    if (prefix) {
        u32 len = strlen(prefix);
        if (len) {
            strcpy(key, prefix);
            key[len] = '|';
        }
    }
    UnkNamedTypeRef* type = obj->vf_0x0();
    type->name->reads++;
    const char* name = type->name->text ? type->name->text : "";
    const char* p = strstr(name, "::");
    while (p) {
        name = p + 2;
        p = strstr(name, "::");
    }
    strcat(key, name);
    // Copy-assigned from named temporaries (a move-assignment compiles differently).
    {
        global::CStrId id(prefix, true);
        obj->field_0x8 = id;
    }
    {
        global::CStrId id(name, true);
        obj->field_0x10 = id;
    }
    UnkNamedEntry entry;
    CRntString_ConstructFromCString(&entry, key);
    if (reg->count == reg->capacity)
        fn_710007547c(reg, reg->step + reg->count);
    CRntString_CopyConstruct(&reg->keys[reg->count], &entry);
    reg->objects[reg->count] = obj;
    reg->count++;
    CRntString_Destroy(reinterpret_cast<global::CRntString*>(&entry));
    fn_7100136f38(obj);
    return obj;
}

}  // namespace base
