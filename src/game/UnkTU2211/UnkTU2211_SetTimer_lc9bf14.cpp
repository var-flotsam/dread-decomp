// UnkTU2211: blocks the player's input for `time`, then stores the clamped time and flags it when non-zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CInputComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern u8 g_unk_7172795ca0[];

struct UnkInputPlayer_lc9bf14 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;
};

struct UnkTimer_lc9bf14 {
    u8 pad_0x0[8];
    u64 field_0x8;
    f32 time;
    u8 pad_0x14_[0];
    bool pending;
};

void fn_7100c9bf14(UnkTimer_lc9bf14* self, f32 time) {
    auto* player = reinterpret_cast<UnkInputPlayer_lc9bf14*>(fn_7100dec788(g_unk_7101d47310));
    if (player && player->input)
        fn_71008724b4(time, player->input, g_unk_7172795ca0, false);
    self->field_0x8 = 1;
    f32 clamped = time > 0.0f ? time : 0.0f;
    self->time = clamped;
    if (!(clamped + 0.001f >= 0.0f && clamped + -0.001f <= 0.0f))
        self->pending = true;
}
