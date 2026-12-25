// CCharClassFakeDropEvent's unit: finds the CMissileBaseGun with the given id in a gun component's grouped
// lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassFakeDropEvent.h"
#include "game/UnkGunGroups.h"

void* fn_7100bab1e8(void* owner, void* key) {
    UnkGunGroupsOwner* self = static_cast<UnkGunGroupsOwner*>(owner);
    const base::global::CStrId& id = *static_cast<const base::global::CStrId*>(key);
    UnkGroupedGun* gun = FindLastGun<fn_710084de80>(self->primary, id);
    return FindGunIfNone<fn_710084de80>(gun, self->secondary, id);
}
