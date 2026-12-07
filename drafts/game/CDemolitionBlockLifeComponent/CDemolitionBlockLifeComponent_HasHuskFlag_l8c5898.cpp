// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): whether the owner's collision container holds
// a "HUSK" object with its flag (+0x6a) set. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkCollisionRecord.h"
#include "types.h"

using base::global::CStrId;

struct UnkHuskCollisionObject {
    u8 pad_0x0[0x6a];
    bool flag;  // 0x6a
};

struct UnkHuskOwner {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* container;  // 0x2a0
};

struct UnkHuskComponent {
    u8 pad_0x0[0x30];
    UnkHuskOwner* owner;  // 0x30
};

bool fn_71008c5898(UnkHuskComponent* self) {
    UnkCollisionContainer* container = self->owner->container;
    if (!container)
        return false;
    bool found;
    {
        CStrId name("HUSK", true);
        UnkHuskCollisionObject* object = reinterpret_cast<UnkHuskCollisionObject*>(fn_7100864194(container, &name));
        if (object && object->flag)
            found = true;
        else
            found = false;
    }
    if (!found)
        return false;
    return true;
}
