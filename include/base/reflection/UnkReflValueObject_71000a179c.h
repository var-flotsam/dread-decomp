#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"

// A reflected value copied by fn_71000a179c and destroyed by fn_71000a1c60. UnkScopedReflValue
// (base/reflection/UnkReadTypedValue.h) and UnkTunableReflValue (game/UnkTunableReflValue.h) derive from the value too
// and are destroyed the same way without that copy; UnkStoredReflValue (game/UnkStoredReflValue.h) has neither.
// UnkReflValueElem_7100095acc (base/UnkReflValueElem_7100095acc.h) and CSpawnerActorBlueprint
// (game/CSpawnerActorBlueprint.h) hold the value as a member and move it with fn_71000a179c;
// UnkReflValueBlock_71000a1c60 (base/reflection/UnkReflValueBlock_71000a1c60.h) holds it with the destructor alone.
// UnkReflValueFields (base/reflection/UnkReflValueFields.h) has the value's fields and the same destructor.
struct UnkReflValueObject_71000a179c : base::reflection::UnkReflValue {
    // Empty until a type is set.
    UnkReflValueObject_71000a179c() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }
    UnkReflValueObject_71000a179c(const UnkReflValueObject_71000a179c& other) { fn_71000a179c(this, &other); }
    ~UnkReflValueObject_71000a179c() { fn_71000a1c60(this); }
};
