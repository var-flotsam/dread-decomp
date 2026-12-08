// GUI::CText's unit (tools/tu_map.py unit 1724): lays the text out. Shows the text object while the
// text is active, shown and not transparent, then places it in its frame by the alignment, sets its
// mode, depth and colour. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkLabelTextObject.h"
#include "types.h"

using base::global::CStrId;

struct UnkToggle;
struct UnkModeOwner257;
struct UnkTextStyle_da92b0;

void fn_710020c128(UnkToggle* self, bool on);
void fn_710020bbe4(void* position, const f32* value);
void SetColorAndCacheRGBA8Bytes(UnkTextStyle_da92b0* style, const f32* colour);
void fn_71001c465c(UnkModeOwner257* self, s32 mode);
char* fn_71011b7e74(char* p0);

extern f32 g_unk_710164d1c8;

struct UnkTextValue_b0080 {
    u8 unk_0x0[0x8];
    const s32* value;
};

struct UnkText_b0080 {
    u8 unk_0x0[0x190];
    UnkLabelTextObject* object;  // 0x190
    f32 width;                   // 0x198
    f32 height;                  // 0x19c
    u8 unk_0x1a0[0x8];
    CStrId font_id;              // 0x1a8
    void* font;                  // 0x1b0
    u8 unk_0x1b8[0x60];
    UnkTextValue_b0080 value;    // 0x218
    u8 unk_0x228[0x10];
    bool dirty;                  // 0x238
};

// The text object's node, as the layout sees it.
struct UnkTextNodeLayout {
    u8 unk_0x0[0x78];
    UnkTextStyle_da92b0* style;  // 0x78
    u8 unk_0x80[0x14];
    u32 scale[2];                // 0x94
    u8 unk_0x9c[0x40];
    u32 style_bits;              // 0xdc
};
static_assert(__builtin_offsetof(UnkTextNodeLayout, style_bits) == 0xdc, "layout");

// The text object, as the layout sees it.
struct UnkTextObjectLayout {
    u8 unk_0x0[0x20];
    u8 toggle[0xfb];             // 0x20
    bool dirty;                  // 0x11b
    u8 unk_0x11c[0x14];
    UnkTextNodeLayout* node;     // 0x130
};
static_assert(__builtin_offsetof(UnkTextObjectLayout, node) == 0x130, "layout");

// The text's members the layout reads.
struct UnkTextLayout {
    u8 unk_0x0[0x190];
    UnkTextObjectLayout* object;  // 0x190
    f32 width;                    // 0x198
    f32 height;                   // 0x19c
    f32 offset_x;                 // 0x1a0
    f32 offset_y;                 // 0x1a4
    u8 unk_0x1a8[0x10];
    s32 align;                    // 0x1b8
    u8 unk_0x1bc[0x34];
    s32 mode;                     // 0x1f0
};
static_assert(__builtin_offsetof(UnkTextLayout, mode) == 0x1f0, "layout");

// The display state, as the layout sees it.
struct UnkTextState {
    u8 unk_0x0[0x8];
    f32 x;            // 0x8
    f32 y;            // 0xc
    u8 unk_0x10[0x4];
    f32 size_x;       // 0x14
    u8 unk_0x18[0x4];
    f32 scale_x;      // 0x1c
    u8 unk_0x20[0x4];
    f32 depth;        // 0x24
    f32 colour[4];    // 0x28
    s32 frame;        // 0x38
    bool active;      // 0x3c
    bool shown;       // 0x3d
};
static_assert(__builtin_offsetof(UnkTextState, frame) == 0x38, "layout");

static inline f32 Positive(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

// A point in the frame's -1..1 space to its pixels.
static inline UnkLabelVec2 ToPixels(s32 frame, f32 x, f32 y) {
    UnkLabelVec2 point(x, y);
    return fn_71011b7ec0(frame, &point);
}

void fn_7100b86b84(UnkText_b0080* self) {
    UnkGuiDisplayObject* display = reinterpret_cast<UnkGuiDisplayObject*>(self);
    UnkTextLayout* text = reinterpret_cast<UnkTextLayout*>(self);
    const UnkTextState* state = reinterpret_cast<const UnkTextState*>(fn_71011cde14(display));
    if (state->frame != 0x7fffffff && state->active) {
        bool visible = state->shown && state->colour[3] > 0.0f;
        fn_710020c128(reinterpret_cast<UnkToggle*>(text->object->toggle), visible);
        if (visible) {
            const UnkTextState* frame = reinterpret_cast<const UnkTextState*>(fn_71011cde14(display));
            f32 x = 0.0f;
            switch (text->align) {
            case 1:
                x = (frame->size_x * frame->scale_x - text->width) * 0.5f;
                break;
            case 2:
                x = frame->size_x * frame->scale_x - text->width;
                break;
            }
            text->offset_x = x;
            UnkTextNodeLayout* node = text->object->node;
            *reinterpret_cast<u32*>(reinterpret_cast<char*>(node->style) + 0x160) = node->style_bits;
            UnkTextObjectLayout* moded = text->object;
            s32 mode = text->mode;
            fn_71001c465c(reinterpret_cast<UnkModeOwner257*>(moded->node), mode);

            UnkLabelVec2 scaled = fn_71011b810c(state->frame, UnkLabelVec2(text->offset_x + state->x, state->y + 0.0f));
            f32 offset_y = text->offset_y;
            UnkLabelVec2 placed = ToPixels(state->frame, scaled.x + 0.0f, offset_y + scaled.y);

            const u32* root_scale = reinterpret_cast<const u32*>(fn_71011b7e74(reinterpret_cast<char*>(g_unk_717271e8f8)));
            UnkTextObjectLayout* object = text->object;
            u32 scale_x = root_scale[0];
            u32 scale_y = root_scale[1];
            UnkTextNodeLayout* placed_node = object->node;
            placed_node->scale[0] = scale_x;
            placed_node->scale[1] = scale_y;
            object->dirty = true;

            {
                f32 depth = state->depth;
                f32 position[3] = {placed.x, placed.y, depth};
                fn_710020bbe4(text->object->toggle, position);
            }
            {
                f32 alpha = g_unk_710164d1c8;
                f32 colour[4] = {Positive(state->colour[0] * alpha), Positive(alpha * state->colour[1]),
                                 Positive(alpha * state->colour[2]), Positive(alpha * state->colour[3])};
                SetColorAndCacheRGBA8Bytes(text->object->node->style, colour);
            }
        }
        display->vf_0x68();
    }
    display->vf_0x90();
}
