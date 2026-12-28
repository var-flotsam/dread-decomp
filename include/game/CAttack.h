#pragma once

// What CAttack's unit and its subclasses share beyond the class itself, which is generated
// (reflected/CAttack.h, from data/class_members.csv and data/class_methods.csv), and the types shared by
// the reflected copy and move constructors of CAttack's subclasses (the class names come from
// reflection, src/reflection/). Each reflected class has a copy constructor (descriptor slot 0x30) and a
// move constructor (0x38); for these classes both are the implicit ones, and their members have no
// separate moves, so the two are identical.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "game/UnkActor.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"
#include "types.h"

// CAttack's vtable (the generated class's `vtable` row) under its address name, which the subclasses'
// hand-written copy constructors store as their base's table.
extern void* g_unk_7101a24060[];

// The attack's owner as the hand-written sources read an entity (game/UnkActor.h).
inline UnkActor* OwnerActor(const CAttack* attack) {
    return reinterpret_cast<UnkActor*>(attack->owner);
}

// The base check at slot 0x58 of CAttack's vtable, by its uses whether an attack may start: the derived checks
// pass on the pointer (x1) and the mode (w2) they are given.
bool fn_7100360b84(CAttack* self, void* arg, u32 mode);

namespace base::global {
class CStrId;
}
struct UnkGoliathXSlamAttack_b58a3;
// A string id from the text of the attack's id followed by the owner's playing animation state, or
// the empty id when the attack has no target object (CAttack_Entries_ovb0086.cpp).
base::global::CStrId CAttack_MakeIdWithAnimState(UnkGoliathXSlamAttack_b58a3* attack, UnkActor* owner);

// A counted pointer whose copy starts empty and assigns only when the source holds an object (the
// reference-counted types are game_s2/WeakHandle.h's).
template <class T>
struct UnkAttackCountedRef {
    T* ptr = nullptr;

    UnkAttackCountedRef(const UnkAttackCountedRef& other) {
        if (other.ptr)
            *this = other;
    }

    // Unlike AssignRef there is no test for the same object.
    UnkAttackCountedRef& operator=(const UnkAttackCountedRef& other) {
        T* p = other.ptr;
        if (p)
            ++p->ref_count;
        if (T* old = ptr) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        ptr = p;
        return *this;
    }
};

using UnkAttackRefPtr = UnkAttackCountedRef<UnkRefObject>;

// A polymorphic member (vtable 0x7101a22d48) with the weak handle of what it is registered with
// (`source`). Its copy constructor is user-written (the words are copied one by one). Assignment takes
// the other's target and shares that target's weak handle, creating it if needed.
// UnkAttackListener_7101a2aef8 below is another class of the same shape.
struct UnkAttackListener {
    virtual ~UnkAttackListener();
    u64 field_0x8;
    u64 field_0x10;
    UnkAttackCountedRef<WeakHandle> source;

    UnkAttackListener(const UnkAttackListener& other)
        : field_0x8(other.field_0x8), field_0x10(other.field_0x10), source(other.source) {}

    __attribute__((always_inline)) UnkAttackListener& operator=(const UnkAttackListener& other) {
        __builtin_memcpy(&field_0x8, &other.field_0x8, 0x10);
        CopyWeakRef(&source.ptr, other.source.ptr);
        return *this;
    }
};

// Another listener (CGooplotJumpAttack, CGooplotUndoJumpAttack, CAutclastChargeAttack,
// CAutsniperShootAttack and others have one): UnkAttackListener's shape with its own class (vtable
// 0x7101a2aef8). One name for both would give the vtable two addresses (tools/port_addresses.py).
struct UnkAttackListener_7101a2aef8 {  // vtable g_unk_7101a2aef8
    virtual ~UnkAttackListener_7101a2aef8();
    u64 field_0x8;
    u64 field_0x10;
    UnkAttackCountedRef<WeakHandle> source;

    UnkAttackListener_7101a2aef8(const UnkAttackListener_7101a2aef8& other)
        : field_0x8(other.field_0x8), field_0x10(other.field_0x10), source(other.source) {}

    __attribute__((always_inline)) UnkAttackListener_7101a2aef8& operator=(const UnkAttackListener_7101a2aef8& other) {
        __builtin_memcpy(&field_0x8, &other.field_0x8, 0x10);
        CopyWeakRef(&source.ptr, other.source.ptr);
        return *this;
    }
};

// Words that are copied one by one (a member with a user-written copy).
template <int N>
struct UnkAttackWords {
    u32 w[N];

    UnkAttackWords(const UnkAttackWords& other) {
        for (int i = 0; i < N; i++)
            w[i] = other.w[i];
    }
};
void fn_710036069c(void* attack);
// How many entries the attack has.
s32 fn_71003623a4(CAttack* attack);
const u64* fn_7100360890(CAttack*);
void fn_71003606c0(void*);
extern char g_unk_7101a21540[];
