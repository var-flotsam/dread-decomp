// CSamusMovement's unit (1501): after the base set-up (fn_71010d9a1c), takes over state from the movement it
// follows, if any: the fall timer starts at 0 when that one has a movement of its own and at -1 otherwise, the
// ledge byte at +0x2608 is copied to both grab bytes, and the slow-motion flag (+0x2308) is raised when the
// other movement had +0xf9 set while the game manager's slow motion is on and not paused. Then the push timer
// and its direction are cleared, as are the six words at +0x2cdc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkSlomoFlags.h"
#include "types.h"

struct UnkSamusMovement_e9390 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;  // 0xf9
    u8 pad_0xfa[0x2308 - 0xfa];
    bool slomo;  // 0x2308
    u8 pad_0x2309[0x2324 - 0x2309];
    u8 field_0x2324;  // 0x2324
    u8 field_0x2325;  // 0x2325
    u8 pad_0x2326[0x2608 - 0x2326];
    u8 field_0x2608;  // 0x2608
    u8 pad_0x2609[0x2cdc - 0x2609];
    u32 field_0x2cdc[6];  // 0x2cdc
    u8 pad_0x2cf4[0x51a8 - 0x2cf4];
    f32 field_0x51a8;  // 0x51a8
    u8 pad_0x51ac[0x5220 - 0x51ac];
    bool field_0x5220;  // 0x5220
    u8 pad_0x5221[0x5368 - 0x5221];
    f32 field_0x5368;  // 0x5368
    u8 pad_0x536c[0x5398 - 0x536c];
    bool field_0x5398;  // 0x5398
    u8 pad_0x5399[0x5450 - 0x5399];
    f32 push_time;       // 0x5450, a timer
    f32 push_direction;  // 0x5454
};
static_assert(__builtin_offsetof(UnkSamusMovement_e9390, push_time) == 0x5450, "layout");

struct UnkSamusMovementOwner_e9390 {
    u8 pad_0x0[0x210];
    UnkSamusMovement_e9390* movement;  // 0x210
};

void fn_71010d9a1c(UnkSamusMovement_e9390* self, UnkSamusMovementOwner_e9390* other);

void fn_71009e9390(UnkSamusMovement_e9390* self, UnkSamusMovementOwner_e9390* other) {
    fn_71010d9a1c(self, other);
    self->slomo = false;
    if (other) {
        self->field_0x5368 = other->movement ? 0.0f : -1.0f;
        self->field_0x51a8 = 0.27f;
        if (UnkSamusMovement_e9390* p = other->movement) {
            u8 b = p->field_0x2608;
            if (b) {
                self->field_0x2324 = b;
                self->field_0x2325 = b;
            }
            if (p->field_0xf9) {
                UnkGameManager* gm = g_unk_7101d47310;
                const UnkSlomoFlags* flags = reinterpret_cast<const UnkSlomoFlags*>(&gm->field_0xc4);
                if ((gm->field_0xc8 != 0 || gm->field_0x10c) && flags->enabled && !flags->paused)
                    self->slomo = true;
            }
        }
    } else {
        self->field_0x5368 = -1.0f;
    }
    self->field_0x5220 = true;
    self->field_0x5398 = false;
    self->push_time = 0.0f;
    self->push_direction = 0.0f;
    for (u32& word : self->field_0x2cdc)
        word = 0;
}
