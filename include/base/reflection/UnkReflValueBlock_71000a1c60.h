#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"

// A reflected value as a member, destroyed by fn_71000a1c60. UnkReflValueElem_7100095acc
// (base/UnkReflValueElem_7100095acc.h) and CSpawnerActorBlueprint (game/CSpawnerActorBlueprint.h) hold just the value
// too, with constructors; UnkResolvedValue (base/UnkResolvedValue.h), UnkEntryBase_0x30 (game/UnkEntry_0x150.h) and
// UnkValueEventBase (game/UnkValueEventBase.h) hold it with other members. UnkReflValueFields
// (base/reflection/UnkReflValueFields.h) has the value's fields and the same destructor. UnkScopedReflValue
// (base/reflection/UnkReadTypedValue.h), UnkTunableReflValue (game/UnkTunableReflValue.h), UnkStoredReflValue
// (game/UnkStoredReflValue.h) and UnkReflValueObject_71000a179c (base/reflection/UnkReflValueObject_71000a179c.h)
// derive from the value.
struct UnkReflValueBlock_71000a1c60 {
    base::reflection::UnkReflValue value;

    ~UnkReflValueBlock_71000a1c60() { fn_71000a1c60(&value); }
};
