// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Passes a flag to the player
// registered under `key`, if the table holds a non-null one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRumbleTable.h"
#include "types.h"

struct UnkRumblePlayer_l0702a4;

void fn_7100070f00(UnkRumblePlayer_l0702a4* player, bool enabled, f32 duration);

struct UnkRumbleTable_l0702a4;

// `duration` stays in s0 untouched and goes on to the player (unit 48).
void fn_71000702a4(UnkRumbleTable_l0702a4* manager, u64 key, bool enabled, f32 duration) {
    auto* self = reinterpret_cast<UnkRumbleTable<UnkRumblePlayer_l0702a4>*>(manager);
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l0702a4* player = self->At(key))
        fn_7100070f00(player, enabled, duration);
}
