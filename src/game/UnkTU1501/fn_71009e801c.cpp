// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU1501.h"
#include "game/UnkSamusSettings.h"
#include "../../game_s7/PropertyBagS7.h"

extern "C" float powf(float, float);

extern base::global::CStrId g_unk_7172740fe8 __attribute__((visibility("hidden")));

struct UnkAnim_71009e801c {
    u8 pad_0x0[0x80];
    PropertyBag field_0x80;  // 0x80
};

struct Unk0_71009e801c {
    u8 pad_0x0[0x220];
    UnkAnim_71009e801c* field_0x220;  // 0x220
};

struct UnkMove_71009e801c {
    u8 pad_0x0[0x30];
    Unk0_71009e801c* field_0x30;  // 0x30
    u8 pad_0x38[0x230c];
    f32 field_0x2344;  // 0x2344
    bool field_0x2348;  // 0x2348
};

static inline f32 SmootherStep_71009e801c(f32 x) {
    return 6.0f * powf(x, 5.0f) + -15.0f * powf(x, 4.0f) + 10.0f * powf(x, 3.0f);
}

// While running, advances the timer at +0x2344 by the settings' rate and writes the eased value of
// the curve under the id g_unk_7172740fe8 into the bag at +0x80; past the end it stops at 1.
void fn_71009e801c(UnkMove_71009e801c* self, f32 dt) {
    if (!self->field_0x2348)
        return;
    self->field_0x2344 += g_tunable_samus_movement.field_0x68 * dt;
    f32 time = self->field_0x2344;
    f32 value;
    if (time < 0.15f) {
        f32 x = (time - 0.15f) / 0.15f;
        value = x * (x * 0.3f) + 0.0f;
    } else if (time < 0.75f) {
        f32 x = (time - 0.15f) / 0.6f;
        value = SmootherStep_71009e801c(x) + 0.0f;
    } else {
        f32 x = (time - 0.75f) / 0.25f;
        value = SmootherStep_71009e801c(x) * (0.95f - 1.0f) + 1.0f;
    }
    if ((value >= 0.999f && self->field_0x2344 > 0.75f) || self->field_0x2344 > 1.0f) {
        value = 1.0f;
        self->field_0x2344 = 0.0f;
        self->field_0x2348 = false;
    }
    fn_710033187c(&self->field_0x30->field_0x220->field_0x80, g_unk_7172740fe8, value);
}
