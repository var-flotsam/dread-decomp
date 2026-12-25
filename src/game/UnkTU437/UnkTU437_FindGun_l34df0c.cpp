// Unit 437 (CAimComponent's neighbourhood): finds the CGun with the given id in a gun component's grouped
// lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkGunGroups.h"
#include "game/UnkTU437.h"

void* fn_710034df0c(char* self, const base::global::CStrId* id) {
    UnkGunGroupsOwner* owner = reinterpret_cast<UnkGunGroupsOwner*>(self);
    UnkGroupedGun* gun = FindLastGun<fn_71008351ac>(owner->primary, *id);
    return FindGunIfNone<fn_71008351ac>(gun, owner->secondary, *id);
}
