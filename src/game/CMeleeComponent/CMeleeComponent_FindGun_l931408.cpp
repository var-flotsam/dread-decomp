// CMeleeComponent's unit (hint only): finds the CGun with the given id in a gun component's grouped lists.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkGunGroups.h"

UnkGroupedGun* fn_7100931408(UnkGunGroupsOwner* self, const base::global::CStrId* id) {
    UnkGroupedGun* gun = FindLastGun<fn_71008351ac>(self->primary, *id);
    return FindGunIfNone<fn_71008351ac>(gun, self->secondary, *id);
}
