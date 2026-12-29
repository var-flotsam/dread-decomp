// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Calls fn_7100070f64 on the player
// registered under `key`, if the table holds a non-null one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRumbleTable.h"
#include "types.h"

struct UnkRumblePlayer_l070400;

// Defined by the lifter (src/lifted/lifted_007.cpp), whose definitions take untyped pointers: the
// player goes to it as a char* until that function is decompiled with a typed parameter.
char* fn_7100070f64(char* p0, f32 f0);

struct UnkRumbleTable_l070400;

// `duration` stays in s0 untouched and goes on to the player.
void fn_7100070400(UnkRumbleTable_l070400* manager, u64 key, f32 duration) {
    auto* self = reinterpret_cast<UnkRumbleTable<UnkRumblePlayer_l070400>*>(manager);
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l070400* player = self->At(key))
        fn_7100070f64(reinterpret_cast<char*>(player), duration);
}
