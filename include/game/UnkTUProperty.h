#pragma once

// The tunable and named-property statics a unit's static initialiser builds, shared by both helper families
// (include/game/UnkTUInit.h, and unk_static_init in src/game_5821e4/UnkStaticInit.h). Each is a global
// reached through the GOT, built in place, with its destructor passed to __cxa_atexit (base/UnkAtExit.h). A
// property is linked into the global list g_unk_71726db788 (game/UnkTUSymbols.h) as it is built; then, when
// its vtable's slot 2 returns true and slot 3 false, it is added to a registry (a refl_Register instance,
// base/reflection/UnkReflStatics.h). Slot 2 is true in every plain property's table read and false in every
// extended one's, so the extended ones are not added. Layouts are placeholders.
//
// The original links a property into the list and stores its vtable in either order, unit by unit:
// the property and the list head are distinct globals, so the scheduler may, and the order in the
// source steers it. Each property initialiser therefore comes in two forms: the plain one links
// first, the VtableFirst one stores the vtable first.
//
// Names, layouts and comments in this file: (checked #1411)

#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkTUSymbols.h"
#include "types.h"

namespace base::reflection {
class CType;
}

// A tunable: its base constructor is out of line, then its own vtable is stored and its destructor passed to
// __cxa_atexit.
struct UnkTunable {
    void** vtable;
};

// The base constructor most tunables pass to InitTunable (src/base/tunable/CTunable/fn_7100138090.cpp).
void fn_7100136ecc(UnkTunable* self);

__attribute__((always_inline)) inline void InitTunable(UnkTunable* tunable, void (*ctor)(UnkTunable*), void** vtable,
                                                       void (*dtor)(void*)) {
    ctor(tunable);
    tunable->vtable = vtable + 2;
    fn_7100000250(dtor, tunable, g_unk_7101a19000);
}

// Storage of a property's name: a string id constructed in place, so the property stays trivially
// constructible.
struct UnkPropertyName {
    base::global::StringPoolEntry* data;
};

// The plain property: its name at 0x10 and its value's reflected type at 0x18.
struct UnkProperty : UnkPropertyHead {
    UnkPropertyName name;
    const base::reflection::CType* type;
    u32 field_0x20;

    __attribute__((always_inline)) UnkProperty(void** vt, UnkPropertyHead*& head, const char* str,
                                               const void* value_type) {
        next = head;
        head = this;
        vtable = vt + 2;
        new (&name) base::global::StrIdBase(str, true);
        type = static_cast<const base::reflection::CType*>(value_type);
        field_0x20 = 0;
    }
    bool vf_0x10() { return reinterpret_cast<bool (*)(UnkProperty*)>(vtable[2])(this); }
    bool vf_0x18() { return reinterpret_cast<bool (*)(UnkProperty*)>(vtable[3])(this); }
};

template <class Init>
__attribute__((always_inline)) inline void InitProperty(UnkProperty* p, void** vtable, UnkPropertyHead*& head,
                                                        const char* name, const void* type, Init add_to_registry,
                                                        void (*dtor)(void*)) {
    new (p) UnkProperty(vtable, head, name, type);
    if (p->vf_0x10() && !p->vf_0x18())
        add_to_registry(p);
    fn_7100000250(dtor, p, g_unk_7101a19000);
}

template <class Init>
__attribute__((always_inline)) inline void InitPropertyVtableFirst(UnkProperty* p, void** vtable,
                                                                   UnkPropertyHead*& head, const char* name,
                                                                   const void* type, Init add_to_registry,
                                                                   void (*dtor)(void*)) {
    p->next = head;
    p->vtable = vtable + 2;
    head = p;
    new (&p->name) base::global::CStrId(name, true);
    p->type = static_cast<const base::reflection::CType*>(type);
    p->field_0x20 = 0;
    if (p->vf_0x10() && !p->vf_0x18())
        add_to_registry(p);
    fn_7100000250(dtor, p, g_unk_7101a19000);
}

// The extended property: its base holds a member at 0x10 that the base's own constructor builds out of line
// (fn_71002ef5bc for the first form, a CGameBBPropID followed by 8 bytes it does not write; fn_7100ae9cc8 for
// the 0x160-byte one), between the base's vtable and the property's own; then a name, its value's reflected
// type and a word.
void fn_71002ef5bc(void* member);
void fn_7100ae9cc8(void* member);

template <u32 MemberSize = 0x18>
struct UnkPropertyEx : UnkPropertyHead {
    u8 field_0x10[MemberSize];
    UnkPropertyName name;
    const base::reflection::CType* type;
    u32 field_0x38;  // at 0x38 after the 0x18-byte member, at 0x180 after the 0x160-byte one

    bool vf_0x10() { return reinterpret_cast<bool (*)(UnkPropertyEx*)>(vtable[2])(this); }
    bool vf_0x18() { return reinterpret_cast<bool (*)(UnkPropertyEx*)>(vtable[3])(this); }
};

template <class P, class Init>
__attribute__((always_inline)) inline void InitPropertyEx(P* p, void** base_vtable, UnkPropertyHead*& head,
                                                          void** vtable, void (*member_ctor)(void*), const char* name,
                                                          void* type, Init add_to_registry, void (*dtor)(void*),
                                                          u32 field_0x38 = 0) {
    p->next = head;
    head = p;
    p->vtable = base_vtable + 2;
    member_ctor(p->field_0x10);
    p->vtable = vtable + 2;
    new (&p->name) base::global::StrIdBase(name, true);
    p->type = static_cast<const base::reflection::CType*>(type);
    p->field_0x38 = field_0x38;
    if (p->vf_0x10() && !p->vf_0x18())
        add_to_registry(p);
    fn_7100000250(dtor, p, g_unk_7101a19000);
}

// `dtor` may take the property typed: __cxa_atexit is handed it as taking the object untyped.
template <class P, class Init, class Object>
__attribute__((always_inline)) inline void InitPropertyExVtableFirst(P* p, void** base_vtable, UnkPropertyHead*& head,
                                                                     void** vtable, void (*member_ctor)(void*),
                                                                     const char* name, void* type, Init add_to_registry,
                                                                     void (*dtor)(Object*)) {
    p->next = head;
    p->vtable = base_vtable + 2;
    head = p;
    member_ctor(p->field_0x10);
    p->vtable = vtable + 2;
    new (&p->name) base::global::CStrId(name, true);
    p->type = static_cast<const base::reflection::CType*>(type);
    p->field_0x38 = 0;
    if (p->vf_0x10() && !p->vf_0x18())
        add_to_registry(p);
    fn_7100000250(reinterpret_cast<void (*)(void*)>(dtor), p, g_unk_7101a19000);
}
