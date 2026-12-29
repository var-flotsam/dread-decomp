// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Passes a flag to the player
// registered under `key`, if the table holds a non-null one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRumbleTable.h"
#include "types.h"

struct UnkRumbleFade_ovb0186;
typedef UnkRumbleFade_ovb0186 UnkRumblePlayer_l070204;

void fn_7100070e64(UnkRumbleFade_ovb0186*, bool, f32);

struct UnkRumbleTable_l070204;

// `duration` stays in s0 untouched and goes on to the player (unit 48).
void fn_7100070204(UnkRumbleTable_l070204* manager, u64 key, bool flag, f32 duration) {
    auto* self = reinterpret_cast<UnkRumbleTable<UnkRumblePlayer_l070204>*>(manager);
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l070204* player = self->At(key))
        fn_7100070e64(player, flag, duration);
}
