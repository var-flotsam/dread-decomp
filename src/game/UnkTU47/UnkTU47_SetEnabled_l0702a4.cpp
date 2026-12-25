// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Passes a flag to the player
// registered under `key`, if the table holds a non-null one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumblePlayer_l0702a4;

void fn_7100070f00(UnkRumblePlayer_l0702a4* player, bool enabled, f32 duration);

struct UnkRumbleTable_l0702a4 {
    u8 pad_0x0[0x20a0];
    UnkRumblePlayer_l0702a4** values;  // 0x20a0
    u64* keys;                         // 0x20a8
    u32 count;                         // 0x20b0

    UnkRumblePlayer_l0702a4** End() { return &values[count]; }
    UnkRumblePlayer_l0702a4** Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u64 key) { return Find(key) != End(); }
    UnkRumblePlayer_l0702a4*& At(u64 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};

// `duration` stays in s0 untouched and goes on to the player (unit 48).
void fn_71000702a4(UnkRumbleTable_l0702a4* self, u64 key, bool enabled, f32 duration) {
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l0702a4* player = self->At(key))
        fn_7100070f00(player, enabled, duration);
}
