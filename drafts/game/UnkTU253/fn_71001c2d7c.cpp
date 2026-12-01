#include "types.h"
#include "game/UnkTU218.h"

struct UnkColor4F_71001c2d7c {
    f32 field_0x0;  // 0x0
    f32 field_0x4;  // 0x4
    f32 field_0x8;  // 0x8
    f32 field_0xc;  // 0xc
};

struct Unk1_71001c2d7c {
    UnkColor4F_71001c2d7c field_0x0;   // 0x0
    UnkColor4F_71001c2d7c field_0x10;  // 0x10
    f32 field_0x20;                    // 0x20
    f32 field_0x24;                    // 0x24
    u32 field_0x28;                    // 0x28
    u32 field_0x2c;                    // 0x2c
    u32 field_0x30;                    // 0x30
};

struct Unk2_71001c2d7c {
    u8 pad_0x0[0x78];
    void* field_0x78;  // 0x78
    u8 pad_0x80[0x288];
    Unk1_71001c2d7c* field_0x308[9];  // 0x308
    u32 field_0x350;                          // 0x350
};

extern void fn_7100030728(UnkColor4F_71001c2d7c* self, const UnkColor4F_71001c2d7c* other);

bool fn_71001c2d7c(Unk2_71001c2d7c* self, f32 duration, u64 id, u32 kind, const UnkColor4F_71001c2d7c* from,
                   const UnkColor4F_71001c2d7c* to, u32 mode) {
    u32 found = 0;
    if (!fn_7100199d88(self->field_0x78, &id, &found))
        return false;
    u32 slot = found;
    u32 count = self->field_0x350;
    u64 i = 0;
    bool running = false;
    s32 index = count;
    for (; i < count; ++i) {
        Unk1_71001c2d7c* blend = self->field_0x308[i];
        if (blend->field_0x28 == slot && blend->field_0x2c == kind) {
            bool same = blend->field_0x30 == mode;
            if (same)
                index = i;
            running |= same;
        }
    }
    if (count < 9 || running) {
        if (!running)
            self->field_0x350 = count + 1;
        Unk1_71001c2d7c* blend = self->field_0x308[index];
        fn_7100030728(&blend->field_0x0, from);
        fn_7100030728(&blend->field_0x10, to);
        blend->field_0x20 = duration;
        blend->field_0x24 = duration;
        blend->field_0x28 = slot;
        blend->field_0x2c = kind;
        blend->field_0x30 = mode;
        return true;
    }
    return false;
}
