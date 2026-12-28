// CBreakableVignetteComponent's unit: unless +0x39 is set, sets it, passes its negation to the
// render manager until that no longer answers 2 (as fn_7100763318), runs fn_7100762f64, then passes
// the word at +0x18 to the list at +0x60 (fn_710076371c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableVignetteComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "types.h"

struct UnkKeyed_A5_b66 {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkBreakableVignette_A5_b66 {
    u8 pad_0x0[0x18];
    u64 field_0x18;
    u8 pad_0x20[0x19];
    bool field_0x39;
    u8 pad_0x3a[6];
    UnkKeyed_A5_b66* field_0x40;
    u8 pad_0x48[0x18];
    u8 field_0x60[1];
};

void CBreakableVignetteComponent_DisableVignette(UnkBreakableVignette_A5_b66* self) {
    if (self->field_0x39)
        return;
    self->field_0x39 = true;
    auto show = reinterpret_cast<u32 (*)(UnkRenderManager*, bool, u64, u32, bool)>(fn_7100219c6c);
    while (show(g_unk_7101d47300, !self->field_0x39, self->field_0x40->key, 0, false) == 2) {
    }
    fn_7100762f64(self);
    u64 value = self->field_0x18;
    fn_710076371c(self->field_0x60, &value);
}
