// CAbilitySpeedBooster unit: whether the speed booster may run, from the owner's animation tracks and the
// game manager's modes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkBoosterActor_l33c174 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkBoosterOwner_l33c174 {
    u8 pad_0x0[0x30];
    UnkBoosterActor_l33c174* actor;
};

struct UnkBoosterAbility_l33c174 {
    u8 pad_0x0[0xc0];
    UnkBoosterOwner_l33c174* owner;
};

struct UnkBoosterTrack_l33c174 {
    u8 pad_0x0[0x14];
    s32 field_0x14;
    u8 pad_0x18[0x30];
    u64 name;
};

struct UnkBoosterModes_l33c174 {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7[0x1];
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
};

bool fn_710033c174(UnkSmAbility2_A2_b63* ability) {
    auto* self = reinterpret_cast<UnkBoosterAbility_l33c174*>(ability);
    UnkBoosterActor_l33c174* actor = self->owner->actor;
    if (!actor)
        return false;
    UnkAnimationComponent* animation = actor->animation;
    if (!animation)
        return false;
    if (fn_710117b348(animation, fn_7100c35498()))
        return false;
    if (fn_7100df5740(g_unk_7101d47310))
        return false;
    auto* modes = reinterpret_cast<UnkBoosterModes_l33c174*>(g_unk_7101d47310);
    if ((modes->field_0xc8 || modes->field_0x10c) && modes->field_0xc4 && !modes->field_0xc6)
        return false;
    if (fn_710117b348(animation, fn_7100cea268()))
        return true;
    auto* track = static_cast<UnkBoosterTrack_l33c174*>(fn_7101177d2c(animation, 0xf4061ff25a2163d6ull));
    if (!track)
        return false;
    return track->name == GameManagerIdTable().field_0x1e50.data->Key() && track->field_0x14 != 0;
}
