// CCreditsMode::CTunableCredits's unit (tools/tu_map.py unit 2724): scrolls the credits by whole pixels. Moves
// each shown line and its shadow up, stops the scrolling when the last line reaches its place, and hides the
// lines that left the screen, asking for the next one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiWidget_b0209.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2755.h"
#include "types.h"

struct UnkCreditsMode_ovb0070;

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

// A credits line: its text and shadow objects, the height it stops at and whether it is the last one.
struct UnkCreditsLine_l1843d0 {
    UnkGuiDisplayObject* text;
    UnkGuiDisplayObject* shadow;
    u8 pad_0x10[0xc];
    f32 stop_y;  // 0x1c
    bool is_last;
};

struct UnkCreditsNode_l1843d0 {
    UnkCreditsLine_l1843d0* line;
    UnkCreditsNode_l1843d0* next;
};

struct UnkCreditsMode_l1843d0 {
    u8 pad_0x0[0x54];
    u32 flags;  // bit 1: waiting for the end
    f32 wait;
    u8 pad_0x5c[0x28];
    f32 rest;      // 0x84: the scroll not yet made whole pixels
    f32 distance;  // 0x88: the whole scroll
    u8 pad_0x8c[0x14];
    UnkCreditsNode_l1843d0* lines;  // 0xa0
};
static_assert(__builtin_offsetof(UnkCreditsMode_l1843d0, lines) == 0xa0, "placeholder layout");

// The screen's height in pixels, by whether the frame is the larger one.
extern const s32 g_unk_7101647918[] __attribute__((visibility("hidden")));

// `pos` moved by whole pixels of the frame `key` names.
UnkLabelVec2 fn_7101183ab0(UnkLabelVec2 pos, s32 dx, s32 dy, s32 key);
bool fn_7101185904(void* self);  // Shows the next line; false when none is left.

static inline u32 ResolutionIndex() {
    UnkGuiFrame* frame = fn_71011b7a4c(g_unk_717271e8f8, 2);
    if (!frame || IsNear(frame->field_0x30, 1.0f / 720.0f))
        return 0;
    return IsNear(frame->field_0x30, 1.33f);
}

static inline void Place(UnkGuiDisplayObject* object, const UnkLabelVec2& position) {
    fn_71011cde64(object, reinterpret_cast<const base::math::CVector2D*>(&position), 0, 0);
}

static inline void Update(UnkGuiDisplayObject* object, f32 dt) {
    reinterpret_cast<UnkGuiWidget_b0209*>(object)->vf_0x58(dt);
}

static inline bool IsOnScreen(const UnkCreditsLine_l1843d0* line) {
    return line->text && fn_71011f6240(&line->text->field_0x78, 0, 0).y > -1.0f;
}

void fn_71011843d0(UnkCreditsMode_ovb0070* mode, f32 dt) {
    auto* self = reinterpret_cast<UnkCreditsMode_l1843d0*>(mode);
    u32 resolution = ResolutionIndex();
    f32 step = dt * 22.510345f;
    f32 rest = step + self->rest;
    self->distance = step + self->distance;
    s32 height = g_unk_7101647918[resolution];
    s32 pixels = static_cast<s32>(rest * height);
    self->rest = rest - static_cast<f32>(pixels) / height;

    bool removed = false;
    for (UnkCreditsNode_l1843d0* node = self->lines; node; node = node->next) {
        if (!IsOnScreen(node->line))
            continue;
        UnkGuiDisplayObject* text = node->line->text;
        if (!text)
            continue;
        UnkGuiDisplayObject* shadow = node->line->shadow;
        const UnkGuiItemState* state = &text->field_0x78;
        Place(text, fn_7101183ab0(fn_71011f6240(state, 0, 0), 0, -pixels, 2));
        f32 stop_y = node->line->stop_y;
        UnkLabelVec2 position = fn_71011f6240(state, 0, 0);
        if (position.y < stop_y) {
            Place(text, UnkLabelVec2(position.x, stop_y));
            if (node->line->is_last && !(self->flags & 2)) {
                self->flags |= 2;
                self->wait = 0.0f;
            }
        }
        if (shadow) {
            Place(shadow, fn_7101183ab0(fn_71011f6240(state, 0, 0), 0, height, 2));
            Update(text, 0.0f);
            Update(shadow, 0.0f);
        } else {
            Update(text, 0.0f);
        }
        if (!IsOnScreen(node->line)) {
            fn_71011cdc30(text, false);
            if (shadow)
                fn_71011cdc30(shadow, false);
            fn_71011cd5a0(text);
            if (shadow)
                fn_71011cd5a0(shadow);
            removed = true;
        } else {
            fn_71011cd5a0(text);
            if (shadow)
                fn_71011cd5a0(shadow);
        }
    }
    if (removed)
        fn_7101185904(self);
}
