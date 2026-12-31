// Unit 259: advances two timed screen effects by the frame time. While each runs, it writes its
// strength into the shared effect parameters; when it ends, the parameters go back to their
// defaults.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU259Effects.h"
#include "game/UnkTU53.h"
#include "types.h"

extern __attribute__((visibility("hidden"))) const UnkEffectParams g_unk_7101648b48;

void fn_71001d8000(f32 dt) {
    UnkEffectTimers& s = g_unk_716e595f88;
    UnkEffectState& e = g_unk_7101a1e84c;
    UnkEffectParams& p = e.params;
    if (s.first_time > 0.0f) {
        f32 t = s.first_time / s.desc.duration;
        p.field_0x4c = t * s.desc.field_0x14 + (1.0f - t) * 0.001f;
        p.field_0x30 = t * s.desc.field_0x4;
        p.field_0x34 = (1.0f - t) * (p.field_0x38 + 1.0f);
        s.first_active = true;
        s.second_active = true;
        p.field_0x3c = fn_7100076020(t, "cs") * s.desc.field_0x18 + 1.0f;
        s.first_time -= dt;
        if (s.first_time <= 0.0f) {
            s.first_active = false;
            s.second_active = false;
            s.first_time = 0.0f;
            p = g_unk_7101648b48;
        }
    }
    if (s.second_time > 0.0f) {
        const f32 t = s.second_time / 0.15f;
        p.field_0x44 = t * e.scale;
        p.field_0x48 = t * 0.0f;
        s.second_active = true;
        s.second_time -= dt;
        if (s.second_time <= 0.0f) {
            s.second_active = false;
            s.second_time = 0.0f;
            p = g_unk_7101648b48;
        }
    }
}
