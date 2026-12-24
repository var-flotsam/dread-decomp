// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// A set of pointers whose changes are deferred while it is locked (iterated): additions and
// removals then go to pending lists (fn_71002aeebc, fn_71002ae87c and their copies). The name is
// inferred: no RTTI, reflected type, string or mercury-engine-data-structures entry names it (the
// type is not polymorphic and not reflected). It rests on what the code does with it: Add and Remove
// below; the constructors (CCameraCtrl's fn_71010ed044 among them) build the three arrays and clear
// the lock; the call loops (refl_DeferredInvoke in base/UnkCloneHelpers.h) set the lock, call each
// item last first, then clear it and apply the pending removals and additions; a move
// (src/game/UnkTU39/UnkTU39_SetMove_ovb0250.cpp) re-owns the items. A registration entry holds the
// set it is in as its first word and is added and removed by its address.

#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

template <class T>
struct DeferredSet {
    global::CRntVector<T*> items;
    global::CRntVector<T*> pending_add;
    global::CRntVector<T*> pending_remove;
    bool locked;

    void Add(T* item) {
        if (!locked)
            items.PushBack(item);
        else
            pending_add.PushBack(item);
    }

    void Remove(T* item) {
        if (!locked) {
            items.Remove(item);
        } else {
            pending_remove.PushBack(item);
            pending_add.Remove(item);
        }
    }
};
static_assert(sizeof(DeferredSet<void>) == 0x80, "DeferredSet layout");

// A callback held in a DeferredSet: the set that holds it, a context and a function called with the
// context and a value, which returns non-zero to be dropped. The name is inferred from that use; no
// RTTI, reflected type or string names it. `owner` is cleared when the set drops it or is destroyed
// (src/game/UnkTU39/UnkTU39_Dtors_ovb0250.cpp) and set to the new set when one is moved
// (UnkTU39_SetMove_ovb0250.cpp).
template <class Arg>
struct DeferredCallback {
    DeferredSet<DeferredCallback>* owner;
    void* context;
    u32 (*fn)(void* context, Arg value);
};

}  // namespace base

// The out-of-line Add and Remove of a set (the item is a registration entry's address). Both are
// the template members above, instantiated in src/clones (UnkClone_fn_71004f3cf0 and
// UnkClone_fn_71004f3ea4).
void fn_71004f3cf0(base::DeferredSet<void>* set, void* item);
void fn_71004f3ea4(base::DeferredSet<void>* set, void* item);
