// Unit 430 (0x7100306910-0x71003162a8), whose reflected class is CAbilityGhostAura (the Flash
// Shift ability). Holds fn_710030c5fc, the lookup of the grapple beam gun among an owner's guns by
// its id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkGunGroups.h"

// The owner under the name this unit's callers give it.
struct UnkAuraGunOwner : UnkGunGroupsOwner {};

CGrappleBeamGun* fn_710030c5fc(UnkAuraGunOwner* self, const base::global::CStrId& id) {
    UnkGroupedGun* gun = FindLastGun<fn_7100832034>(self->primary, id);
    return reinterpret_cast<CGrappleBeamGun*>(FindGunIfNone<fn_7100832034>(gun, self->secondary, id));
}
