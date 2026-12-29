// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Sets the flag at +0x9e of the
// player given, if the table holds a player under it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRumbleTable.h"
#include "types.h"

struct UnkRumblePlayer_l06ff68 {
    u8 pad_0x0[0x9e];
    u8 field_0x9e;
};

struct UnkRumbleTable_l06ff68;

void fn_710006ff68(UnkRumbleTable_l06ff68* manager, UnkRumblePlayer_l06ff68* player) {
    auto* self = reinterpret_cast<UnkRumbleTable<UnkRumblePlayer_l06ff68>*>(manager);
    u64 key = reinterpret_cast<u64>(player);
    if (!self->Has(key))
        return;
    if (self->At(key))
        player->field_0x9e = 1;
}
