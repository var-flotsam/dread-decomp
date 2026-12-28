// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Passes a flag to the player
// registered under `key`, if the table holds a non-null one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleFade_ovb0186;
typedef UnkRumbleFade_ovb0186 UnkRumblePlayer_l070204;

void fn_7100070e64(UnkRumbleFade_ovb0186*, bool, f32);

struct UnkRumbleTable_l070204 {
    u8 pad_0x0[0x20a0];
    UnkRumblePlayer_l070204** values;  // 0x20a0
    u64* keys;                         // 0x20a8
    u32 count;                         // 0x20b0

    UnkRumblePlayer_l070204** End() { return &values[count]; }
    UnkRumblePlayer_l070204** Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u64 key) { return Find(key) != End(); }
    UnkRumblePlayer_l070204*& At(u64 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};

// `duration` stays in s0 untouched and goes on to the player (unit 48).
void fn_7100070204(UnkRumbleTable_l070204* self, u64 key, bool flag, f32 duration) {
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l070204* player = self->At(key))
        fn_7100070e64(player, flag, duration);
}
