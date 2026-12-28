// GUI::CText's unit (tools/tu_map.py unit 1724): lays the text out. Shows the text object while the
// text is active, shown and not transparent, then places it in its frame by the alignment, sets its
// mode, depth and colour.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

struct UnkModeOwner257;
struct UnkText_b0080;
struct UnkTextStyle_da92b0;
struct UnkToggle;

void fn_710020c128(UnkToggle* self, bool on);
void fn_710020bbe4(void* position, const f32* value);
void SetColorAndCacheRGBA8Bytes(UnkTextStyle_da92b0* style, const f32* colour);
void fn_71001c465c(UnkModeOwner257* self, s32 mode);
const UnkLabelVec2* fn_71011b7e74(UnkGuiRoot* root);  // The root's scale.

extern const f32 g_unk_710164d1c8;

// The original loads a third argument that the two-parameter declaration lacks.
using UnkFramePixelsFn = UnkLabelVec2 (*)(s32 key, const UnkLabelVec2* v, bool flag);

static inline void SetPoint(UnkLabelVec2& point, const UnkLabelVec2& value) {
    point.x = value.x;
    point.y = value.y;
}

static inline UnkLabelVec2 Sum(const UnkLabelVec2& a, const UnkLabelVec2& b) {
    return UnkLabelVec2(a.x + b.x, a.y + b.y);
}

static inline UnkLabelVec2 ToPixels(s32 frame, const UnkLabelVec2& point) {
    return reinterpret_cast<UnkFramePixelsFn>(fn_71011b7ec0)(frame, &point, true);
}

// A colour scaled by the global tint, no channel below zero.
static inline base::color::CColor4F Tinted(const base::color::CColor4F& in) {
    f32 r = in.r * g_unk_710164d1c8;
    f32 g = in.g * g_unk_710164d1c8;
    f32 b = in.b * g_unk_710164d1c8;
    f32 a = in.a * g_unk_710164d1c8;
    base::color::CColor4F color;
    color.r = r <= 0.0f ? 0.0f : r;
    color.g = g <= 0.0f ? 0.0f : g;
    color.b = b <= 0.0f ? 0.0f : b;
    color.a = a <= 0.0f ? 0.0f : a;
    return color;
}

struct UnkTextStyle_lb86b84 {
    u8 pad_0x0[0x160];
    u32 style_bits;  // 0x160
};

// The text object's node.
struct UnkTextNode_lb86b84 {
    u8 pad_0x0[0x78];
    UnkTextStyle_lb86b84* style;  // 0x78
    u8 pad_0x80[0x14];
    UnkLabelVec2 scale;  // 0x94
    u8 pad_0x9c[0x40];
    u32 style_bits;  // 0xdc
};
static_assert(__builtin_offsetof(UnkTextNode_lb86b84, style_bits) == 0xdc, "UnkTextNode_lb86b84 layout");

// Where the text object is placed.
struct UnkTextPlacement_lb86b84 {
    UnkLabelVec2 pos;
    f32 depth;
};

struct UnkTextObject_lb86b84 {
    u8 pad_0x0[0x20];
    u8 toggle[0xfb];  // 0x20
    bool dirty;       // 0x11b
    u8 pad_0x11c[0x14];
    UnkTextNode_lb86b84* node;  // 0x130

    void SetVisible(bool on) { fn_710020c128(reinterpret_cast<UnkToggle*>(toggle), on); }
    void SetMode(s32 mode) { fn_71001c465c(reinterpret_cast<UnkModeOwner257*>(node), mode); }
    void SetScale(UnkLabelVec2 scale) {
        SetPoint(node->scale, scale);
        dirty = true;
    }
    void Place(f32 depth, const UnkLabelVec2& pos) {
        UnkTextPlacement_lb86b84 placement = {pos, depth};
        fn_710020bbe4(toggle, &placement.pos.x);
    }
    void SetColor(const base::color::CColor4F& color) {
        SetColorAndCacheRGBA8Bytes(reinterpret_cast<UnkTextStyle_da92b0*>(node->style), &color.r);
    }
};
static_assert(__builtin_offsetof(UnkTextObject_lb86b84, node) == 0x130, "UnkTextObject_lb86b84 layout");

// The text's members the layout reads.
struct UnkTextLayout_lb86b84 {
    u8 pad_0x0[0x190];
    UnkTextObject_lb86b84* object;  // 0x190
    f32 width;                      // 0x198
    f32 height;                     // 0x19c
    f32 offset_x;                   // 0x1a0
    f32 offset_y;                   // 0x1a4
    u8 pad_0x1a8[0x10];
    s32 align;  // 0x1b8
    u8 pad_0x1bc[0x34];
    s32 mode;  // 0x1f0
};
static_assert(__builtin_offsetof(UnkTextLayout_lb86b84, mode) == 0x1f0, "UnkTextLayout_lb86b84 layout");

// The display state, as the layout reads it.
struct UnkTextState_lb86b84 {
    u8 pad_0x0[0x8];
    UnkLabelVec2 pos;  // 0x8
    u8 pad_0x10[0x4];
    UnkLabelVec2 size;            // 0x14
    UnkLabelVec2 scale;           // 0x1c
    f32 depth;                    // 0x24
    base::color::CColor4F color;  // 0x28
    s32 stage_key;                    // 0x38
    bool active;                  // 0x3c
    bool shown;                   // 0x3d
};
static_assert(__builtin_offsetof(UnkTextState_lb86b84, stage_key) == 0x38, "UnkTextState_lb86b84 layout");

void fn_7100b86b84(UnkText_b0080* self) {
    auto* display = reinterpret_cast<UnkGuiDisplayObject*>(self);
    auto* text = reinterpret_cast<UnkTextLayout_lb86b84*>(self);
    auto* state = reinterpret_cast<const UnkTextState_lb86b84*>(fn_71011cde14(display));
    if (state->stage_key != 0x7fffffff && state->active) {
        const bool visible = state->shown && state->color.a > 0.0f;
        text->object->SetVisible(visible);
        if (visible) {
            auto* box = reinterpret_cast<const UnkTextState_lb86b84*>(fn_71011cde14(display));
            f32 x = 0.0f;
            switch (text->align) {
            case 1:
                x = (box->size.x * box->scale.x - text->width) * 0.5f;
                break;
            case 2:
                x = box->size.x * box->scale.x - text->width;
                break;
            }
            text->offset_x = x;
            text->object->node->style->style_bits = text->object->node->style_bits;
            text->object->SetMode(text->mode);

            // The text's corner, scaled into its frame and then to the frame's pixels.
            UnkLabelVec2 scaled =
                fn_71011b810c(state->stage_key, Sum(UnkLabelVec2(text->offset_x, 0.0f), state->pos));
            UnkLabelVec2 pixels = ToPixels(state->stage_key, Sum(UnkLabelVec2(0.0f, text->offset_y), scaled));

            const UnkLabelVec2& root_scale = *fn_71011b7e74(g_unk_717271e8f8);
            text->object->SetScale(root_scale);
            text->object->Place(state->depth, pixels);

            const base::color::CColor4F color = Tinted(state->color);
            text->object->SetColor(color);
        }
        display->vf_0x68();
    }
    display->vf_0x90();
}
