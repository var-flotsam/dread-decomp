// Unit 2689: while the input's axis is outside +-0.001, adds the axis, weighted up to fn_7100f0e230 = 0.1 and times dt,
// to the step's x values at +0x6c and +0x60, clearing what points the other way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CPlayerInfo.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkMorphBallMovement_293c;
struct UnkMorphBallStep_293c;

f32 fn_7100f0e4cc(char* p0);
u32 fn_7100f0e4d4(char* p0);
f32 fn_7100f0e230(char* p0);

struct UnkStep_l0daf1c {
    u8 pad_0x0[0x60];
    f32 field_0x60;
    u8 pad_0x64[0x6c - 0x64];
    f32 field_0x6c;
};

inline char* Input() {
    return reinterpret_cast<char*>(g_unk_7101d47310->field_0x38);
}

void fn_71010daf1c(UnkMorphBallMovement_293c* self, f32 dt, UnkMorphBallStep_293c* step, bool flag) {
    UnkStep_l0daf1c* values = reinterpret_cast<UnkStep_l0daf1c*>(step);
    if (!fn_7100f0e228(Input()))
        return;
    f32 axis = fn_7100f0e4cc(Input());
    if (axis + 0.001f >= 0.0f && axis - 0.001f <= 0.0f)
        return;
    s32 side = fn_7100f0e4d4(Input());
    if (side != 0) {
        if (side > 0 ? values->field_0x6c >= 0.0f : values->field_0x6c <= 0.0f) {
            values->field_0x6c = 0.0f;
            values->field_0x60 = 0.0f;
            return;
        }
    }
    if (values->field_0x6c != 0.0f)
        values->field_0x6c = 0.0f;
    f32 value = fn_7100f0e4cc(Input());
    f32 closeness = fn_7100f0e230(Input());
    f32 weight = 1.0f - (0.1f - (!(closeness >= 0.1f) ? closeness : 0.1f)) / 0.1f;
    if (closeness <= 0.0f)
        weight = 0.0f;
    f32 amount = value * weight * dt;
    if (values->field_0x6c != 0.0f)
        amount = amount * 0.5f;
    values->field_0x6c += amount;
    values->field_0x60 += amount;
}
