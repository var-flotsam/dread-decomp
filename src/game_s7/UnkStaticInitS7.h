#pragma once

// Additions to slice 3's static-initialiser helpers (../game_5821e4/UnkStaticInit.h) for the
// larger units. Names and layouts are placeholders.
//
// The units here build each vector of ids from its list inside an immediately called lambda: in
// the original each global has its own initialiser function, inlined into the unit's, and the
// inliner then lets lists of the same length share one stack array (so their element addresses
// are computed once). One block per list in a single function gives each its own array.

#include "../game_5821e4/UnkStaticInit.h"
#include "base/UnkResType.h"
#include "base/global/CRntString.h"

namespace unk_static_init {

// The header statics in units where a word sits between the u32 and the two ids.
struct HeaderIds2 {
    u32 field_0x0;
    u64 field_0x8;
    StrIdBase field_0x10;
    StrIdBase field_0x18;
};

inline void InitHeaderIds(HeaderIds2* ids) {
    ids->field_0x0 = 6;
    new (&ids->field_0x10) StrIdBase("binaries", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0x10, g_unk_7101a19000);
    new (&ids->field_0x18) StrIdBase("sources", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0x18, g_unk_7101a19000);
}


// The header statics in units whose merged globals put the u32 directly before the ids (4-byte
// aligned).
struct __attribute__((packed, aligned(4))) HeaderIds4 {
    u32 field_0x0;
    StrIdBase field_0x4;
    StrIdBase field_0xc;
};

inline void InitHeaderIds(HeaderIds4* ids) {
    ids->field_0x0 = 6;
    new (&ids->field_0x4) StrIdBase("binaries", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0x4, g_unk_7101a19000);
    new (&ids->field_0xc) StrIdBase("sources", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0xc, g_unk_7101a19000);
}

// The header statics in units built from the other order: "sources" first, the u32 last.
struct HeaderIdsRev {
    u32 field_0x0;
    StrIdBase field_0x8;
    StrIdBase field_0x10;
};

inline void InitHeaderIds(HeaderIdsRev* ids) {
    new (&ids->field_0x8) StrIdBase("sources", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0x8, g_unk_7101a19000);
    new (&ids->field_0x10) StrIdBase("binaries", true);
    fn_7100000250(CStrId_Destroy, &ids->field_0x10, g_unk_7101a19000);
    ids->field_0x0 = 6;
}
}  // namespace unk_static_init

namespace unk_static_init {

// A conversion between a reflected type object of this unit and a type reached through its getter.
inline void InitConversion(TypeConverter* c, UnkEnumType* from_type,
                           UnkEnumType* (*to_type)(), TypeConverter::Function fn) {
    u64 from = from_type->field_0x8->field_0x30;
    *c = {from, to_type()->field_0x8->field_0x30, fn, nullptr};
    fn_71000a16c4(c);
}

inline void InitConversion(TypeConverter* c, UnkEnumType* (*from_type)(),
                           UnkEnumType* to_type, TypeConverter::Function fn) {
    u64 from = from_type()->field_0x8->field_0x30;
    *c = {from, to_type->field_0x8->field_0x30, fn, nullptr};
    fn_71000a16c4(c);
}

}  // namespace unk_static_init

namespace unk_static_init {

// The type object behind a typed value (base::reflection::CType): its copy-construct (+0x30), move-construct
// (+0x38) and destroy (+0x40) functions.
struct UnkValueType {
    u8 pad_0x0[0x30];
    void (*copy_construct)(void* value, const void* from);
    void (*move_construct)(void* value, const CStrId* from);
    void (*destroy)(void* value);
};

// A static value held in place with its type (base::reflection::InlineValue's layout), here a string id such
// as "Min" or "pShape": its type is fetched, any previous value destroyed, then the id moved in.
struct UnkInlineValue {
    u64 field_0x0;
    UnkValueType* type;
};

inline void InitInlineId(UnkInlineValue* v, const char* str,
                                  UnkEnumType* (*type_getter)(), void (*dtor)(void*)) {
    {
        CStrId id(str, true);
        v->type = nullptr;
        UnkValueType* t = reinterpret_cast<UnkValueType*>(type_getter());
        if (v->type) {
            v->type->destroy(v);
            v->type = nullptr;
        }
        v->type = t;
        if (t->move_construct)
            t->move_construct(v, &id);
    }
    fn_7100000250(dtor, v, g_unk_7101a19000);
}

}  // namespace unk_static_init

namespace unk_static_init {

// A temporary copy of such a value, handed to an object's constructor.
struct UnkInlineValueTmp {
    u64 field_0x0;
    UnkValueType* type;

    explicit UnkInlineValueTmp(const UnkInlineValue& from) {
        type = nullptr;
        UnkValueType* t = from.type;
        if (t->copy_construct) {
            type = t;
            t->copy_construct(this, &from);
        }
    }
    ~UnkInlineValueTmp() {
        if (type) {
            type->destroy(this);
            type = nullptr;
        }
    }
};

// An object built from such a value of this unit (through a temporary copy) by its own constructor, which
// takes the values and how many there are; its destructor is passed to __cxa_atexit.
template <class T>
inline void InitFromInlineValue(T* obj, const UnkInlineValue& from,
                               void (*ctor)(T*, UnkInlineValueTmp*, u64),
                               void (*dtor)(void*)) {
    {
        UnkInlineValueTmp tmp(from);
        ctor(obj, &tmp, 1);
    }
    fn_7100000250(dtor, obj, g_unk_7101a19000);
}

// The parameters of a timed curve (base/UnkTimedCurve.h), 0x80 bytes: the values it runs between, its
// duration, its modifier letters ("as"), a base::global::CRntString with 0x20 bytes of inline storage, and
// whether it repeats. The map menu copies them to +0x50 of the object that runs the curve (fn_7100eb7358
// turns it on and off, fn_7100eb7470 advances it).
struct UnkTimedCurveParams {
    f32 field_0x0;  // the off value
    f32 field_0x4;  // the on value
    f32 field_0x8;  // the duration
    u8 pad_0xc[4];
    u8 field_0x10[0x30];  // the CRntString
    void** field_0x40;    // the string's allocator object: its vtable,
    u8 pad_0x48[0x20];    // the storage,
    u64 field_0x68;       // the end of what is in use
    u32 field_0x70;       // and the number of allocations
    u8 pad_0x74[4];
    u32 field_0x78;  // 0: runs once, 1: starts again at the end, 2: runs back and forth
};

inline void InitTimedCurveParams(UnkTimedCurveParams* p, f32 a, f32 b, f32 c, void** vtable,
                                   void (*dtor)(void*)) {
    p->field_0x0 = a;
    p->field_0x4 = b;
    p->field_0x8 = c;
    auto* str = reinterpret_cast<base::global::CRntString*>(p->field_0x10);
    CRntString_InitWithAllocator(str, reinterpret_cast<base::IAllocator*>(&p->field_0x40));
    p->field_0x40 = vtable + 2;
    p->field_0x68 = 0;
    p->field_0x70 = 0;
    CRntString_AssignCString(str, "as");
    p->field_0x78 = 0;
    fn_7100000250(dtor, p, g_unk_7101a19000);
}

}  // namespace unk_static_init

namespace unk_static_init {

// An empty string id (the pool's empty string): built in place (an element of an array of them),
// or on its own with its destructor passed to __cxa_atexit.
inline void MakeEmptyId(StrIdBase* id) {
    id->data = nullptr;
    if (!::g_string_pool)
        base::global::EnsureStringPool();
    id->data = &::g_string_pool->empty;
}

inline void InitEmptyId(StrIdBase* id) {
    MakeEmptyId(id);
    fn_7100000250(CStrId_Destroy, id, g_unk_7101a19000);
}

}  // namespace unk_static_init

namespace unk_static_init {

// A tunable whose own part is a block of zeroed words after the base.
template <u32 Offset, u32 Size>
inline void InitTunableZeroed(UnkTunable* tunable, void (*ctor)(UnkTunable*),
                              void** vtable, void (*dtor)(void*)) {
    ctor(tunable);
    tunable->vtable = vtable + 2;
    __builtin_memset(reinterpret_cast<char*>(tunable) + Offset, 0, Size);
    fn_7100000250(dtor, tunable, g_unk_7101a19000);
}

}  // namespace unk_static_init

namespace unk_static_init {

// An element of a list of ids that may also be empty. An empty one is made like InitEmptyId's
// (the string set once the pool exists, with no check of the pointer); otherwise this is
// UnkStrIdTmp, whose constructor and destructor it reuses.
struct UnkEmptyIdTag {};
struct UnkIdElem {
    base::global::StringPoolEntry* data;

    UnkIdElem(const char* str, bool flag) { new (this) StrIdBase(str, flag); }
    explicit UnkIdElem(UnkEmptyIdTag) {
        data = nullptr;
        if (!::g_string_pool)
            base::global::EnsureStringPool();
        data = &::g_string_pool->empty;
    }
    ~UnkIdElem() { reinterpret_cast<UnkStrIdTmp*>(this)->~UnkStrIdTmp(); }
};

}  // namespace unk_static_init

namespace unk_static_init {

// An element of a list of (id, value) pairs.
struct UnkIdValue {
    UnkStrIdTmp id;
    u32 value;
};

}  // namespace unk_static_init

namespace unk_static_init {

// A string id built through fn_7100de8f78 from a component's name ("LIFE", "SPAWNPOINT", "INVENTORY") held in
// a function-local static (built on first use, guarded).
inline void InitRegisteredIdFrom(StrIdBase* id, const CStrId& name) {
    new (id) CStrId(fn_7100de8f78(name));
    fn_7100000250(CStrId_Destroy, id, g_unk_7101a19000);
}

}  // namespace unk_static_init
