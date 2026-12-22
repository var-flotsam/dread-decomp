// GUI::CSpriteGrid (unit 2757): pushes the grid's display state (visibility, position, tint) to
// its sprite node, then refreshes it. Names and layouts are placeholders.

#include "base/color/CColor4F.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "types.h"

struct UnkUnit214Owner;
struct UnkBlendLayer_710019639c;

// The renderer of the node: a flag at +0x136 cleared before its blend refresh.
struct UnkSpriteGridRenderer {
    u8 pad_0x0[0x136];
    bool field_0x136;
};

struct UnkSpriteGridModel {
    u8 pad_0x0[0x78];
    UnkSpriteGridRenderer* field_0x78;
};

struct UnkSpriteGridNode {
    u8 pad_0x0[0x18];
    UnkToggle field_0x18;
    u8 pad_after_toggle[0x128 - 0x18 - sizeof(UnkToggle)];
    UnkSpriteGridModel* field_0x128;
};
static_assert(__builtin_offsetof(UnkSpriteGridNode, field_0x128) == 0x128, "UnkSpriteGridNode placeholder layout");

// The display state (fn_71011cde14) as the grid reads it.
struct UnkSpriteGridState {
    UnkGuiAnchor field_0x0;
    u8 pad_0x10[0x14];
    f32 field_0x24;
    base::color::CColor4F color;
    s32 frame;
    bool field_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkSpriteGridState, color) == 0x28, "UnkSpriteGridState placeholder layout");
static_assert(__builtin_offsetof(UnkSpriteGridState, frame) == 0x38, "UnkSpriteGridState placeholder layout");

// Where the node is placed: the point in the frame's pixels and the value at the state's +0x24.
struct UnkSpriteGridPlacement {
    UnkLabelVec2 pos;
    f32 field_0x8;
};

struct UnkSpriteGrid {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();

    u8 pad_0x8[0x188];
    UnkSpriteGridNode* field_0x190;
    u8 pad_0x198[0x4a];
    bool field_0x1e2;
};
static_assert(__builtin_offsetof(UnkSpriteGrid, field_0x1e2) == 0x1e2, "UnkSpriteGrid placeholder layout");

extern f32 g_unk_710164d1c8;

UnkGuiPos fn_71011f6344(const UnkGuiAnchor* self);
void fn_710020b654(UnkToggle* self, bool on);
f32 fn_710020b148(char* p0, char* p1);
void fn_7100196338(UnkUnit214Owner* self, const base::color::CColor4F* color);
void fn_710019639c(UnkBlendLayer_710019639c* self);
void fn_71011fd39c(UnkSpriteGrid* self);

// The original loads a third argument (zero) that the two-parameter declaration lacks.
using UnkFramePixelsFn = UnkLabelVec2 (*)(s32 key, const UnkLabelVec2* v, bool flag);

// The state's anchor point, scaled into its frame.
inline UnkLabelVec2 FramePosition(const UnkSpriteGridState* state) {
    UnkGuiPos anchor = fn_71011f6344(&state->field_0x0);
    return fn_71011b810c(state->frame, anchor);
}

// A point in the frame's -1..1 space to its pixels.
inline UnkLabelVec2 FramePixels(const UnkSpriteGridState* state, const UnkLabelVec2& v) {
    UnkLabelVec2 point = v;
    return reinterpret_cast<UnkFramePixelsFn>(fn_71011b7ec0)(state->frame, &point, false);
}

void fn_71011fd234(UnkSpriteGrid* self) {
    if (self->field_0x190) {
        UnkSpriteGridState* state = reinterpret_cast<UnkSpriteGridState*>(
            fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self)));
        UnkSpriteGridNode* node = self->field_0x190;
        fn_710020b654(&node->field_0x18,
                      state->field_0x3c && state->field_0x3d && state->color.a > 0.0f);

        UnkLabelVec2 scaled = FramePosition(state);
        UnkLabelVec2 pixels = FramePixels(state, scaled);

        f32 scale = g_unk_710164d1c8;
        f32 r = scale * state->color.r, g = scale * state->color.g, b = scale * state->color.b,
            a = scale * state->color.a;
        base::color::CColor4F color;
        color.r = r <= 0.0f ? 0.0f : r;
        color.g = g <= 0.0f ? 0.0f : g;
        color.b = b <= 0.0f ? 0.0f : b;
        color.a = a <= 0.0f ? 0.0f : a;
        fn_7100196338(reinterpret_cast<UnkUnit214Owner*>(self->field_0x190->field_0x128->field_0x78), &color);

        UnkSpriteGridPlacement placement = {pixels, state->field_0x24};
        fn_710020b148(reinterpret_cast<char*>(&self->field_0x190->field_0x18), reinterpret_cast<char*>(&placement));

        if (self->field_0x1e2)
            fn_71011fd39c(self);

        UnkSpriteGridRenderer* renderer = self->field_0x190->field_0x128->field_0x78;
        renderer->field_0x136 = false;
        fn_710019639c(reinterpret_cast<UnkBlendLayer_710019639c*>(renderer));
        self->vf_0x68();
    }
    self->vf_0x90();
}
