#pragma once

// Static initialisers of reflected component units: each unit has its own copy of two
// header-defined string ids (after a u32, 6), then its own statics (string ids built from the
// class name through fn_7100de8f78, or directly from strings), each destructor registered with
// __cxa_atexit, and a registration of the class (its getter called, then fn_710009ec00 adding
// an entry to a list). Names and layouts are placeholders.

#include <new>

#include "base/UnkAtExit.h"
#include "base/UnkStrIdRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflConverter.h"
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

// A string id built from a class name through fn_7100de8f78.
inline void InitClassId(StrIdBase* id, const char* name) {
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
// the count in two steps; fn_710058a070 builds a vector of ids from such a list.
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

// A reflected enum's type object (a global shared between units, so reached through the GOT),
// built from its name by its own constructor, then two conversions registered with
// fn_71000a16c4: from the enum to int and back. Layouts are placeholders.
struct UnkTypeInfo {
    u8 pad_0x0[0x30];
    void* field_0x30;
};

struct UnkEnumType {
    void* vtable;
    UnkTypeInfo* field_0x8;
};

// The conversion record and fn_71000a16c4 are declared in base/reflection/UnkReflConverter.h.
using base::reflection::FromUntypedDecl;
using base::reflection::TypeConverter;
// The older spelling of TypeConverter, still used by the static initialisers of about 110 units; the next pass over
// them replaces it.
using UnkConversion = TypeConverter;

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

template <class Ctor, class Factory>
inline void InitEnum(UnkEnumType* type, const char* name, Ctor ctor,
                     Factory factory, char* list, UnkConversion* to_int,
                     void (*to_int_fn)(), UnkConversion* from_int,
                     void (*from_int_fn)()) {
    {
        CStrId n(name, true);
        ctor(type, n, factory, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, type, g_unk_7101a19000);
    fn_710009ec00(list, type);
    void* from = type->field_0x8->field_0x30;
    *to_int = {from, TypeOf<base::reflection::ValueType<s32>>()->field_0x8->field_0x30, FromUntypedDecl(to_int_fn),
               nullptr};
    fn_71000a16c4(to_int);
    void* i = TypeOf<base::reflection::ValueType<s32>>()->field_0x8->field_0x30;
    *from_int = {i, type->field_0x8->field_0x30, FromUntypedDecl(from_int_fn), nullptr};
    fn_71000a16c4(from_int);
}

// The same for a reflected type built without a factory (a flag set), with its own destructor
// and conversions to and from another type (int_type).
template <class Ctor>
inline void InitFlagSet(UnkEnumType* type, const char* name, Ctor ctor,
                        void (*dtor)(void*), char* list, UnkEnumType* (*int_type)(),
                        UnkConversion* to_int, void (*to_int_fn)(),
                        UnkConversion* from_int, void (*from_int_fn)()) {
    {
        CStrId n(name, true);
        ctor(type, n, nullptr);
    }
    fn_7100000250(dtor, type, g_unk_7101a19000);
    fn_710009ec00(list, type);
    void* from = type->field_0x8->field_0x30;
    *to_int = {from, int_type()->field_0x8->field_0x30, FromUntypedDecl(to_int_fn), nullptr};
    fn_71000a16c4(to_int);
    void* i = int_type()->field_0x8->field_0x30;
    *from_int = {i, type->field_0x8->field_0x30, FromUntypedDecl(from_int_fn), nullptr};
    fn_71000a16c4(from_int);
}

// A conversion between two reflected types, registered on its own.
inline void InitConversion(UnkConversion* c, UnkEnumType* (*from_type)(),
                                  UnkEnumType* (*to_type)(), void (*fn)()) {
    void* from = from_type()->field_0x8->field_0x30;
    *c = {from, to_type()->field_0x8->field_0x30, FromUntypedDecl(fn), nullptr};
    fn_71000a16c4(c);
}

}  // namespace unk_static_init
