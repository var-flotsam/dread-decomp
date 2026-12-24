#pragma once

// Static initialisers of units with reflected types: each unit has its own copy of two header-defined
// string ids (after a u32, 6), then its own statics (string ids built from strings, some through
// fn_7100de8f78), each destructor passed to __cxa_atexit (which registers nothing in this build:
// base/UnkAtExit.h), and a registration of its classes (the getter called, then fn_710009ec00 adding the type
// to the global list of types). Names and layouts are placeholders.

#include <new>

#include "base/UnkAtExit.h"
#include "base/UnkStrIdRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/TypeConverter.h"
#include "game/UnkTUProperty.h"
#include "game/UnkStaticInitIds.h"
#include "game/UnkTUSymbols.h"
#include "types.h"

namespace unk_static_init {

using base::global::CStrId;
using base::global::StrIdBase;

inline void InitHeaderIds(HeaderIds* ids) {
    ids->field_0x0 = 6;
    new (&ids->field_0x8) StrIdBase("binaries", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0x8, g_unk_7101a19000);
    new (&ids->field_0x10) StrIdBase("sources", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0x10, g_unk_7101a19000);
}

// A string id built through fn_7100de8f78, which also keeps each id once in a list of its own. Many are
// component names ("EmmyWaveMovementComponent", "TRIGGERS"), not all ("SmallExplosion").
inline void InitRegisteredId(StrIdBase* id, const char* name) {
    {
        CStrId n(name, true);
        new (id) CStrId(fn_7100de8f78(n));
    }
    fn_7100000250(CStrId_Destroy, id, g_unk_7101a19000);
}

// A file path id built from a string.
inline void InitPathId(UnkFilePathStrIdBase* id, const char* str) {
    new (id) base::global::CFilePathStrId(str, true);
    fn_7100000250(CFilePathStrId_Destroy, id, g_unk_7101a19000);
}

// A temporary string id (an element of an initializer list) whose release decrements and tests
// the count in two steps; fn_710058a070 builds a pair of ids from such a list (empty ids if it has over two).
struct UnkStrIdTmp : StrIdBase {
    using StrIdBase::StrIdBase;
    ~UnkStrIdTmp() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

void fn_710058a070(void* self, const StrIdBase* ids, size_t count);

// A string id built directly from a string.
inline void InitId(StrIdBase* id, const char* str) {
    new (id) StrIdBase(str, true);
    fn_7100000250(CStrId_Destroy, id, g_unk_7101a19000);
}

// A type's name: its entry in the string pool.
struct UnkReflTypeName {
    u8 pad_0x0[0x30];
    u64 field_0x30;  // the 64-bit key of the type's name (a TypeConverter's from and to)
};

// A reflected type of any kind (base::reflection::CType), not only an enum's.
struct UnkEnumType {
    void* vtable;
    UnkReflTypeName* field_0x8;  // CType::sName
};

// The conversion record and fn_71000a16c4 are declared in base/reflection/TypeConverter.h.
using base::reflection::TypeConverter;

// A reflected type's getter (base/reflection/ReflectedAttributes.h declares the plain types'), as
// the helpers see the type object: through the placeholder layout above.
template <const base::reflection::CType* (*Getter)()>
inline UnkEnumType* TypeOf() {
    return reinterpret_cast<UnkEnumType*>(const_cast<base::reflection::CType*>(Getter()));
}

// Tunables and named properties (UnkTunable, UnkProperty, UnkPropertyEx<> and their initialisers)
// are game/UnkTUProperty.h's, shared with include/game/UnkTUInit.h.

}  // namespace unk_static_init

namespace unk_static_init {

// A reflected enum's type object (a global shared between units, so reached through the GOT), built from its
// name by its own constructor, then two conversions registered with fn_71000a16c4: from the enum to int and
// back.
template <class Ctor, class Factory>
inline void InitEnum(UnkEnumType* type, const char* name, Ctor ctor,
                     Factory factory, char* list, TypeConverter* to_int,
                     TypeConverter::Function to_int_fn, TypeConverter* from_int,
                     TypeConverter::Function from_int_fn) {
    {
        CStrId n(name, true);
        ctor(type, n, factory, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, type, g_unk_7101a19000);
    fn_710009ec00(list, type);
    u64 from = type->field_0x8->field_0x30;
    *to_int = {from, TypeOf<base::reflection::ValueType<s32>>()->field_0x8->field_0x30, to_int_fn, nullptr};
    fn_71000a16c4(to_int);
    u64 i =TypeOf<base::reflection::ValueType<s32>>()->field_0x8->field_0x30;
    *from_int = {i, type->field_0x8->field_0x30, from_int_fn, nullptr};
    fn_71000a16c4(from_int);
}

// The same for a reflected type built without a factory (a flag set), with its own destructor
// and conversions to and from another type (int_type).
template <class Ctor>
inline void InitFlagSet(UnkEnumType* type, const char* name, Ctor ctor,
                        void (*dtor)(void*), char* list, UnkEnumType* (*int_type)(),
                        TypeConverter* to_int, TypeConverter::Function to_int_fn,
                        TypeConverter* from_int, TypeConverter::Function from_int_fn) {
    {
        CStrId n(name, true);
        ctor(type, n, nullptr);
    }
    fn_7100000250(dtor, type, g_unk_7101a19000);
    fn_710009ec00(list, type);
    u64 from = type->field_0x8->field_0x30;
    *to_int = {from, int_type()->field_0x8->field_0x30, to_int_fn, nullptr};
    fn_71000a16c4(to_int);
    u64 i =int_type()->field_0x8->field_0x30;
    *from_int = {i, type->field_0x8->field_0x30, from_int_fn, nullptr};
    fn_71000a16c4(from_int);
}

// A conversion between two reflected types, registered on its own.
inline void InitConversion(TypeConverter* c, UnkEnumType* (*from_type)(),
                                  UnkEnumType* (*to_type)(), TypeConverter::Function fn) {
    u64 from = from_type()->field_0x8->field_0x30;
    *c = {from, to_type()->field_0x8->field_0x30, fn, nullptr};
    fn_71000a16c4(c);
}

}  // namespace unk_static_init
