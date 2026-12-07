#pragma once

// A counted reference: a slot holding a pointer to an intrusively counted object (base::UnkRefCounted:
// count at +8, deleted through its vtable). Set takes a count on the new object before it drops
// the old one, and deletes the old one when its count reaches zero. The tree uses it for an
// object's own weak handle slot (what UnkRefSource::vf_0x28 returns) and for the
// references to that handle that others keep (base::refl_AssignHandle in base/UnkCloneHelpers.h,
// CGameLink::handle). The name is inferred: no RTTI, reflection string or
// mercury-engine-data-structures entry names this type. Reflection does name
// base::global::CWeakPtr<T> (data/inline_statics.csv), but nothing in the tree ties that template
// to this untyped slot, so it is not used here. It was base::UnkRefHandle.
//
// The pointer is a union member: the original reloads the old pointer after the count increment.

#include "base/UnkDestructors.h"
#include "types.h"

namespace base {

struct CountedRef {
    union {
        UnkRefCounted* ptr;
    };
    void Set(UnkRefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (UnkRefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    delete old;
            }
            ptr = p;
        }
    }
};

// The old name, kept only for the generated clones (src/clones/) until gen_clones.py is rerun;
// the generator now spells CountedRef.
using UnkRefHandle = CountedRef;

}  // namespace base

// Makes `self` refer to the handle of the object `other` refers to (the 0x18-byte handle with the
// vtable g_unk_7101a209e0 that the object's source hands out, created on first use), or to
// nothing. Two identical copies, instantiations of base::refl_AssignHandle generated in
// src/clones/ (tools/tu_map.py puts the first in the CActor unit, the second in the
// CAbilityMultiLockon unit). Both return self.
base::CountedRef* fn_7100234f78(base::CountedRef* self, const base::CountedRef* other);
base::CountedRef* fn_710031d208(base::CountedRef* self, const base::CountedRef* other);
