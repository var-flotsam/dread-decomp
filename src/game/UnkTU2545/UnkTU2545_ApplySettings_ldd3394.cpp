// Unit 2545: stores a block of settings into the object, then hands the loading screen (created on first
// use) the parameters derived from them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2557.h"
#include "types.h"

struct UnkUnit2557Object;
struct UnkUnit2557Params;
void fn_7100e1386c(UnkUnit2557Object* self, const UnkUnit2557Params* params);

struct UnkSettings_ldd3394 {
    u32 field_0x0;
    u32 field_0x4;
    bool field_0x8;
    f32 field_0xc;
    u32 field_0x10;
    f32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 field_0x24;
    f32 field_0x28;
    bool field_0x2c;
    u8 pad_0x30[0x18];
    u32 field_0x48[6];
    f32 field_0x60[3];
};
static_assert(sizeof(UnkSettings_ldd3394) == 0x6c, "size");

struct UnkOwner_ldd3394 {
    u8 pad_0x0[0xb4];
    UnkSettings_ldd3394 settings;  // 0xb4
};

struct UnkScreenParams_ldd3394 {
    UnkScreenParams_ldd3394()
        : field_0x0(false), field_0xc(0), field_0x10(-1.0f), field_0x14(false),
          field_0x18(), field_0x30(0) {}

    bool field_0x0;
    f32 field_0x4;
    u32 field_0x8;
    u8 field_0xc;
    f32 field_0x10;
    bool field_0x14;
    u32 field_0x18[6];
    u32 field_0x30;
};

static inline f32 Positive(f32 value) {
    return !(value < 0.0f) ? value : 0.0f;
}

static inline UnkLoadingScreen* LoadingScreen() {
    UnkLoadingScreen* screen = g_unk_7101d47380;
    if (!screen) {
        screen = static_cast<UnkLoadingScreen*>(AllocateObject(0x220, 0x3f));
        fn_7100e0f89c(screen);
        g_unk_7101d47380 = screen;
    }
    return screen;
}

void fn_7100dd3394(UnkOwner_ldd3394* self, const UnkSettings_ldd3394* settings) {
    self->settings = *settings;
    const UnkSettings_ldd3394& s = self->settings;

    UnkScreenParams_ldd3394 params;
    params.field_0x4 = s.field_0x14;
    params.field_0x8 = 0;
    if (s.field_0x2c) {
        params.field_0x4 = Positive(s.field_0x60[0]) + params.field_0x4;
        params.field_0x4 += Positive(s.field_0x60[1]);
        params.field_0x4 += Positive(s.field_0x60[2]);
    }
    if (s.field_0xc > 0.0f && !s.field_0x2c && !s.field_0x8)
        params.field_0x4 = s.field_0xc + params.field_0x4;
    params.field_0x8 = s.field_0x18;
    params.field_0xc = s.field_0x24;
    params.field_0x10 = s.field_0x28;
    params.field_0x14 = s.field_0x2c;
    params.field_0x18[0] = s.field_0x48[0];
    params.field_0x18[1] = s.field_0x48[1];
    params.field_0x18[2] = s.field_0x48[2];
    params.field_0x18[3] = s.field_0x48[3];
    params.field_0x18[4] = s.field_0x48[4];
    params.field_0x18[5] = s.field_0x48[5];
    params.field_0x0 = s.field_0x8;
    params.field_0x30 = s.field_0x1c;

    fn_7100e1386c(reinterpret_cast<UnkUnit2557Object*>(LoadingScreen()),
                  reinterpret_cast<const UnkUnit2557Params*>(&params));
}
