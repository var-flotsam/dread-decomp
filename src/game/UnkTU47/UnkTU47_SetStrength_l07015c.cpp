// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Sets the strength at +0x184 of
// the player registered under `key` and marks it dirty (+0x1a3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRumbleTable.h"
#include "types.h"

struct UnkRumblePlayer_l07015c {
    u8 pad_0x0[0x184];
    f32 strength;  // 0x184
    u8 pad_0x188[0x1b];
    u8 dirty;  // 0x1a3
};

struct UnkRumbleTable_l07015c;

void fn_710007015c(UnkRumbleTable_l07015c* manager, u64 key, f32 strength) {
    auto* self = reinterpret_cast<UnkRumbleTable<UnkRumblePlayer_l07015c>*>(manager);
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l07015c* player = self->At(key)) {
        player->strength = strength;
        player->dirty = 1;
    }
}
