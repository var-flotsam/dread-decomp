// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): whether the block's owner has a "HUSK"
// collider that is switched on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkCollisionRecord.h"
#include "types.h"

using base::global::CStrId;

struct UnkDemolitionCollider_l8c5898 {
    u8 pad_0x0[0x6a];
    u8 enabled;  // 0x6a
};

struct UnkDemolitionOwner_l8c5898 {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* colliders;  // 0x2a0
};

struct UnkDemolitionBlock_l8c5898 {
    u8 pad_0x0[0x30];
    UnkDemolitionOwner_l8c5898* owner;  // 0x30
};

// Whether the named collider is missing or disabled.
static inline bool IsColliderOff(UnkCollisionContainer* colliders, const char* text) {
    CStrId name(text, true);
    auto* collider = reinterpret_cast<UnkDemolitionCollider_l8c5898*>(fn_7100864194(colliders, &name));
    if (collider && collider->enabled != 0)
        return false;
    return true;
}

struct UnkSonarPart_la0fbd8;  // the block, as its caller declares it

bool fn_71008c5898(UnkSonarPart_la0fbd8* part) {
    auto* self = reinterpret_cast<UnkDemolitionBlock_l8c5898*>(part);
    UnkCollisionContainer* colliders = self->owner->colliders;
    if (colliders && !IsColliderOff(colliders, "HUSK"))
        return true;
    return false;
}
