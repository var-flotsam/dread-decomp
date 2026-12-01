// Unit 99 (base::snd::CSoundSystemATK, the sound system's): fn_7100100628 sets an effect's two
// parameters by kind: kind 1 and 7 clamp `b` to [-1, 0] for the first, kinds 2-5 and 8-12 clamp `a`
// to [0, 1] for the second at index kind - 1 or kind - 7. Names are placeholders.
#include <nn/os.h>

#include "types.h"
#include "game/UnkTU2772.h"

extern u8 g_unk_7108b6b600[] __attribute__((visibility("hidden")));
void fn_7101209ce0(void* effect, f32 value);
void fn_7101209ce8(void* effect, s32 index, f32 value);

static inline f32 Clamp(f32 value, f32 lo, f32 hi) {
    return value <= lo ? lo : (value >= hi ? hi : value);
}

void fn_7100100628(void* self, u32 id, u32 kind, f32 a, f32 b) {
    nn::os::GetCurrentThread();
    void* effect = fn_710120806c(g_unk_7108b6b600, id + 0x4000000);
    switch (kind) {
    case 0:
        fn_7101209ce0(effect, 0.0f);
        fn_7101209ce8(effect, -1, 0.0f);
        break;
    case 1:
    case 7:
        fn_7101209ce0(effect, Clamp(b, -1.0f, 0.0f));
        fn_7101209ce8(effect, -1, 0.0f);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        fn_7101209ce0(effect, 0.0f);
        fn_7101209ce8(effect, kind - 1, Clamp(a, 0.0f, 1.0f));
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        fn_7101209ce0(effect, 0.0f);
        fn_7101209ce8(effect, kind - 7, Clamp(a, 0.0f, 1.0f));
        break;
    }
}
