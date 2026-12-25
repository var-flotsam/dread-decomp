// CCreditsMode::CTunableCredits unit: steps a position by whole units of the space fn_71011b80b8 takes it to, nudging
// each result until it falls in another cell of the frame's grid.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"

struct UnkGuiFrame {
    u8 pad_0x0[0x8];
    s32 key;
    u8 pad_0xc[0x18];
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    u8 pad_0x44[0x4];
};
static_assert(sizeof(UnkGuiFrame) == 0x48, "UnkGuiFrame layout");

UnkLabelVec2 fn_71011b80b8(s32 key, const UnkLabelVec2& v);

// Copies a position coordinate by coordinate.
static inline void Assign(UnkLabelVec2& to, const UnkLabelVec2& from) {
    to.x = from.x;
    to.y = from.y;
}

// One step in the direction of `v`, or none when it does not move.
static inline s32 Step(bool moves, s32 v) {
    return moves ? (v > 0 ? 1 : -1) : 0;
}

// The step that takes `v` closer to zero, or none when it does not move.
static inline s32 StepBack(bool moves, s32 v) {
    return moves ? (v > 0 ? -1 : 1) : 0;
}

UnkLabelVec2 fn_7101183ab0(UnkLabelVec2 pos, s32 dx, s32 dy, s32 key) {
    UnkLabelVec2 result = pos;
    while (dx != 0 || dy != 0) {
        UnkGuiRoot* root = g_unk_717271e8f8;
        const bool moves_x = dx != 0;
        const bool moves_y = dy != 0;
        UnkLabelVec2 scaled = fn_71011b80b8(key, pos);
        const f32 step_y = Step(moves_y, dy);
        const f32 limit_y = dy > 0 ? 9999.0f : -9999.0f;
        scaled.x += Step(moves_x, dx);
        scaled.y += step_y;
        const f32 limit_x = dx > 0 ? 9999.0f : -9999.0f;
        Assign(result, fn_71011b8078(key, scaled));

        // The cell the position started in.
        UnkLabelVec2 start = fn_71011b810c(key, pos);
        UnkGuiFrame* frame = fn_71011b7a4c(root, key);
        const f32 across = start.x + start.x - 1.0f;
        const f32 slope = frame->field_0x3c;
        const f32 base = frame->field_0x40 - 1.0f;
        const f32 down = base + slope * start.y;
        const f32 scale = frame->field_0x24;
        const f32 start_column = floorf(across * scale);
        const f32 start_row = floorf(down * scale);

        // Nudges the new position until it lies in another cell.
        UnkLabelVec2 now(0.0f, 0.0f);
        s32 nudged;
        do {
            Assign(now, fn_71011b810c(key, result));
            nudged = 0;
            if (moves_x && start_column == floorf((now.x + now.x - 1.0f) * scale)) {
                result.x = nextafterf(result.x, limit_x);
                nudged = 1;
            }
            if (moves_y && start_row == floorf((base + slope * now.y) * scale)) {
                result.y = nextafterf(result.y, limit_y);
                nudged = 1;
            }
        } while (nudged != 0);
        pos.x = result.x;
        dx += StepBack(moves_x, dx);
        pos.y = result.y;
        dy += StepBack(moves_y, dy);
    }
    return result;
}
