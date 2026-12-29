// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Sets the flag at +0x9e of the
// player given when the table holds no player under it (or a null one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRumbleTable.h"
#include "types.h"

struct UnkRumblePlayer_l07049c {
    u8 pad_0x0[0x9e];
    u8 field_0x9e;
};

struct UnkRumbleTable_l07049c;

void fn_710007049c(UnkRumbleTable_l07049c* manager, UnkRumblePlayer_l07049c* player) {
    auto* self = reinterpret_cast<UnkRumbleTable<UnkRumblePlayer_l07049c>*>(manager);
    u64 key = reinterpret_cast<u64>(player);
    if (!self->Has(key)) {
        player->field_0x9e = 1;
        return;
    }
    player->field_0x9e = self->At(key) == nullptr;
}
