#pragma once

// A component's table of blackboard ids for the properties a unit registers (the polymorphic property
// objects of game/UnkTUProperty.h, which add themselves to a registry through refl_Register). The name is
// inferred: refl_InitPropertyBlackboardIds (base/reflection/UnkReflStatics.h) fills it once from the
// registry, binding each property's own name (its vtable slot 0x28), the key, to the property's id in the
// game blackboard, the value ("owner:group:name", built by fn_71004f1748 from the property and the owner's
// name). Readers look a property's name up among the keys and use the value at the same index:
// CActivatableComponent_LoadEnabledFromBlackboard (fn_7100878570) and
// CActivatableComponent_StoreEnabledToBlackboard (fn_7100878680), both guessed names.
//
// The ids are a base::global::CRntSmallDictionary from property names to CGameBBPropID, the layout the
// code uses: fn_71007b1528 and fn_7100822ffc construct it (the step 10 and the allocation flags 0xe in one
// store, then the default allocator), fn_71004f11f8 releases the names of both arrays, and the grow step
// (fn_71004f1558) is written against the dictionary (allocating and freeing the two arrays through its
// allocator, passing its flags).
//
// Names, layouts and comments in this file: (checked #1411)
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkGameBlackboard.h"
#include "types.h"

namespace base::reflection {

struct PropertyBlackboardIds {
    // A property's blackboard id: the id and the property (16 bytes; the layout CGameBBPropID's reflected
    // copy and destroy functions use, 0x7100aecef8 and 0x7100aecf68).
    using Value = CGameBBPropID;

    bool initialized;
    base::global::CStrId name;  // the owner's name, the prefix of every id
    base::global::CRntSmallDictionary<base::global::CStrId, Value> ids;  // each property's own name to its id
};
static_assert(sizeof(PropertyBlackboardIds) == 0x38, "PropertyBlackboardIds size");
static_assert(__builtin_offsetof(PropertyBlackboardIds, ids) == 0x10, "PropertyBlackboardIds layout");

}  // namespace base::reflection
