#pragma once

// A counted reference: a slot holding a pointer to an intrusively counted object (base::RefCounted: count at
// +8, deleted through its vtable). Set takes a count on the new object before it drops the old one, and
// deletes the old one when its count reaches zero. The tree uses it for an object's own weak handle slot
// (what UnkRefSource::vf_0x28 returns) and for the references to that handle that others keep
// (base::refl_AssignHandle in base/UnkCloneHelpers.h, CGameLink::handle). Of those that others keep, the ones
// reflection reaches are base::global::CWeakPtr<T>: the copy assignments of
// KeyElementValue<CRntVector<CWeakPtr<CActor>>> (fn_7100240f04) and of the one for CEntity (fn_7100d83a9c)
// assign the element with fn_7100234f78 and fn_710031d208 below. CGameLink<CActor>'s assigns its handle with
// the first too (0x71002457ec), and the others are likely the same type. The name CountedRef is inferred: no
// RTTI, reflection string or mercury-engine-data-structures entry names the plain counted slot.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/UnkDestructors.h"
#include "types.h"

namespace base {

struct CountedRef {
    RefCounted* ptr;
    void Set(RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};

}  // namespace base

// Makes `self` refer to the handle of the object `other` refers to (the 0x18-byte handle with the
// vtable g_unk_7101a209e0 that the object's source hands out, created on first use), or to
// nothing. Two identical copies, instantiations of base::refl_AssignHandle generated in
// src/clones/ (tools/tu_map.py puts the first in the CActor unit, the second in the
// CAbilityMultiLockon unit). Both return self.
base::CountedRef* fn_7100234f78(base::CountedRef* self, const base::CountedRef* other);
base::CountedRef* fn_710031d208(base::CountedRef* self, const base::CountedRef* other);
