#pragma once

// An intrusively counted object: a vtable, then the count at +8. The name is inferred: no RTTI, reflection
// string or mercury-engine-data-structures entry names it (it was the placeholder UnkRefCounted of namespace base).
//
// Its vtable (0x7101a20a08) is the base of the weak handle's (0x7101a209e0; game_s2/WeakHandle.h) and of
// the nine other vtables whose slot 2 is 0x710023de64 (0x7101a6dee0; 0x7101a9ffb8, 0x7101aa0008 and
// 0x7101aa0058; 0x7101aa50e0, 0x7101aa5130, 0x7101aa5180, 0x7101aa51d0 and 0x7101aa5220, whose complete
// destructors end by storing the base vtable). All of them keep the same three slots first:
//   slot 0  the destructor (the base's resets the vptr to the base vtable);
//   slot 1  the deleting destructor;
//   slot 2  Delete, a null-checked call of slot 1, shared by every derived class.
// The matched code that drops the last count calls Delete, not the destructors, so the tree writes p->Delete() where
// the original calls slot 2.
//
// base::CountedRef (base/CountedRef.h) and base::UnkRefPtrMember (base/UnkDestructors.h) are the slots that
// hold one. Other declarations of the same class remain, each with its count in a union and placeholder
// names for the destructor slots: ::UnkRefCounted (game/UnkCallbackBase.h), UnkRefObject
// (game_s2/UnkRefObject.h, the base of WeakHandle) and unk_handle::UnkRefCounted (src/game_s7/UnkHandleS7.h).
//
// Names, layouts and comments in this file: (checked #1409)
#include "types.h"

namespace base {

struct RefCounted {
    virtual ~RefCounted();
    // Deletes the object: `delete this` (0x710023de64; clang 9 keeps the null check). The name is inferred.
    virtual void Delete();
    s32 ref_count;
};

}  // namespace base
