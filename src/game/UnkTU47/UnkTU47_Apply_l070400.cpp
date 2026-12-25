// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Calls fn_7100070f64 on the player
// registered under `key`, if the table holds a non-null one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumblePlayer_l070400;

// Defined by the lifter (src/lifted/lifted_007.cpp), whose definitions take untyped pointers: the
// player goes to it as a char* until that function is decompiled with a typed parameter.
char* fn_7100070f64(char* p0, f32 f0);

struct UnkRumbleTable_l070400 {
    u8 pad_0x0[0x20a0];
    UnkRumblePlayer_l070400** values;  // 0x20a0
    u64* keys;                         // 0x20a8
    u32 count;                         // 0x20b0

    UnkRumblePlayer_l070400** End() { return &values[count]; }
    UnkRumblePlayer_l070400** Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u64 key) { return Find(key) != End(); }
    UnkRumblePlayer_l070400*& At(u64 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};

// `duration` stays in s0 untouched and goes on to the player.
void fn_7100070400(UnkRumbleTable_l070400* self, u64 key, f32 duration) {
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l070400* player = self->At(key))
        fn_7100070f64(reinterpret_cast<char*>(player), duration);
}
