// CCreditsMode::CTunableCredits unit: steps a GUI position by whole pixels, nudging it until the frame's
// pixel grid cell really changes. Inferred names, layouts and comments are unchecked unless marked.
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

static inline s32 Sign(s32 v) {
    return v == 0 ? 0 : (v > 0 ? 1 : -1);
}

static inline s32 StepTowardZero(s32 v) {
    return v == 0 ? 0 : (v > 0 ? -1 : 1);
}

UnkLabelVec2 fn_7101183ab0(UnkLabelVec2* pos, s32 dx, s32 dy, s32 key) {
    UnkLabelVec2 result = *pos;
    while (dx != 0 || dy != 0) {
        UnkGuiRoot* root = g_unk_717271e8f8;
        UnkLabelVec2 scaled = fn_71011b80b8(key, *pos);
        f32 limitY = dy > 0 ? 9999.0f : -9999.0f;
        f32 limitX = dx > 0 ? 9999.0f : -9999.0f;
        scaled.x += Sign(dx);
        scaled.y += Sign(dy);
        result = fn_71011b8078(key, scaled);
        UnkLabelVec2 start = fn_71011b810c(key, *pos);
        UnkGuiFrame* frame = fn_71011b7a4c(root, key);
        f32 slope = frame->field_0x3c;
        f32 base = frame->field_0x40 - 1.0f;
        f32 scale = frame->field_0x24;
        f32 startRow = floorf(scale * (base + slope * start.y));
        if (dx != 0) {
            f32 startCol = floorf((start.x + start.x - 1.0f) * scale);
            bool moved;
            do {
                UnkLabelVec2 cur = fn_71011b810c(key, result);
                moved = false;
                if (startCol == floorf(scale * (cur.x + cur.x - 1.0f))) {
                    result.x = nextafterf(result.x, limitX);
                    moved = true;
                }
                if (dy != 0 && startRow == floorf(scale * (base + slope * cur.y))) {
                    result.y = nextafterf(result.y, limitY);
                    moved = true;
                }
            } while (moved);
        } else {
            UnkLabelVec2 cur = fn_71011b810c(key, result);
            if (dy != 0) {
                while (startRow == floorf(scale * (base + slope * cur.y))) {
                    result.y = nextafterf(result.y, limitY);
                    cur = fn_71011b810c(key, result);
                }
            }
        }
        pos->x = result.x;
        dx += StepTowardZero(dx);
        pos->y = result.y;
        dy += StepTowardZero(dy);
    }
    return result;
}
