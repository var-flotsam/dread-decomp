#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkFXEffect_l153c6c;

struct UnkFXEffectVtable_l153c6c {
    void* unk_0x0[9];
    void (*set_visible)(UnkFXEffect_l153c6c* self, bool on);  // 0x48
    void* unk_0x50[34];
    void (*stop)(UnkFXEffect_l153c6c* self);  // 0x160
};
