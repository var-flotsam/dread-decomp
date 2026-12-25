// CMorphBallMovement's unit (hint only): the speed limit for the movement's mode, reduced in slow motion
// and raised while the speed booster ability asks for it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilitySpeedBooster.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "types.h"

struct UnkPlayer;

struct UnkMorphBallTunable_l9403c4 {
    u8 pad_0x0[0x34];
    f32 speed_booster_scale;  // 0x34
};

struct UnkMorphBallMovement_l9403c4 {
    u8 pad_0x0[0x2288];
    s32 mode;         // 0x2288
    f32 limit_mode1;  // 0x228c
    f32 limit_mode2;  // 0x2290
    f32 limit_mode3;  // 0x2294
};

f32 fn_71009403c4(UnkMorphBallMovement_l9403c4* self) {
    f32 limit;
    switch (self->mode) {
    case 1:
        limit = self->limit_mode1;
        break;
    case 2:
    case 4:
    case 5:
        limit = self->limit_mode2;
        break;
    case 3:
        limit = self->limit_mode3;
        break;
    default:
        limit = 0.0f;
        break;
    }
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0xc8 != 0 || manager->field_0x10c) {
        UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
        if (slomo->enabled && !slomo->paused)
            limit *= fn_71010d6858();
    }
    UnkAbility* ability = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    if (ability && fn_710033cf20(ability)) {
        const auto* tunable = reinterpret_cast<const UnkMorphBallTunable_l9403c4*>(&g_tunable_ability_speed_booster);
        limit *= tunable->speed_booster_scale;
    }
    return limit;
}
