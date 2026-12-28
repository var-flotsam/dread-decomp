// GUI::CSpriteGrid (unit 2757): pushes the grid's display state (visibility, position, tint) to
// its sprite node, then refreshes it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/color/CColor4F.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "types.h"

struct UnkUnit214Owner;
struct UnkBlendLayer_710019639c;

UnkGuiPos fn_71011f6344(const UnkGuiAnchor* self);
void fn_710020b654(UnkToggle* self, bool on);
f32 fn_710020b148(char* p0, char* p1);
void fn_7100196338(UnkUnit214Owner* self, const base::color::CColor4F* color);
void fn_710019639c(UnkBlendLayer_710019639c* self);

// The renderer of the node: a flag at +0x136 cleared before its blend refresh.
struct UnkSpriteGridRenderer {
    u8 pad_0x0[0x136];
    bool field_0x136;
};

struct UnkSpriteGridModel {
    u8 pad_0x0[0x78];
    UnkSpriteGridRenderer* field_0x78;
};

// Where the node is placed: the point in the frame's pixels and the value at the state's +0x24.
struct UnkSpriteGridPlacement {
    UnkLabelVec2 pos;
    f32 field_0x8;
};

struct UnkSpriteGridNode {
    u8 pad_0x0[0x18];
    UnkToggle field_0x18;
    u8 pad_after_toggle[0x128 - 0x18 - sizeof(UnkToggle)];
    UnkSpriteGridModel* field_0x128;

    void SetVisible(bool on) { fn_710020b654(&field_0x18, on); }
    void Place(f32 depth, const UnkLabelVec2& pos) {
        UnkSpriteGridPlacement placement = {pos, depth};
        fn_710020b148(reinterpret_cast<char*>(&field_0x18), reinterpret_cast<char*>(&placement));
    }
};
static_assert(__builtin_offsetof(UnkSpriteGridNode, field_0x128) == 0x128, "UnkSpriteGridNode placeholder layout");

// The display state (fn_71011cde14) as the grid reads it.
struct UnkSpriteGridState {
    UnkGuiAnchor field_0x0;
    u8 pad_0x10[0x14];
    f32 field_0x24;
    base::color::CColor4F color;
    s32 stage_key;
    bool field_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkSpriteGridState, color) == 0x28, "UnkSpriteGridState placeholder layout");
static_assert(__builtin_offsetof(UnkSpriteGridState, stage_key) == 0x38,
              "UnkSpriteGridState placeholder layout");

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

extern const f32 g_unk_710164d1c8;

void fn_71011fd39c(UnkSpriteGrid* self);

// The original loads a third argument (zero) that the two-parameter declaration lacks.
using UnkFramePixelsFn = UnkLabelVec2 (*)(s32 key, const UnkLabelVec2* v, bool flag);

static inline void SetPoint(UnkLabelVec2& point, const UnkLabelVec2& value) {
    point.x = value.x;
    point.y = value.y;
}

void fn_71011fd234(UnkSpriteGrid* self) {
    if (self->field_0x190) {
        UnkSpriteGridState* state = reinterpret_cast<UnkSpriteGridState*>(
            fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self)));
        self->field_0x190->SetVisible(state->field_0x3c && state->field_0x3d && state->color.a > 0.0f);

        // The state's anchor point, scaled into its frame and then to the frame's pixels.
        UnkLabelVec2 point = fn_71011f6344(&state->field_0x0);
        SetPoint(point, fn_71011b810c(state->stage_key, point));
        UnkLabelVec2 pixels =
        reinterpret_cast<UnkFramePixelsFn>(fn_71011b7ec0)(state->stage_key, &point, false);

        f32 r = state->color.r * g_unk_710164d1c8;
        f32 g = state->color.g * g_unk_710164d1c8;
        f32 b = state->color.b * g_unk_710164d1c8;
        f32 a = state->color.a * g_unk_710164d1c8;
        base::color::CColor4F color;
        color.r = r <= 0.0f ? 0.0f : r;
        color.g = g <= 0.0f ? 0.0f : g;
        color.b = b <= 0.0f ? 0.0f : b;
        color.a = a <= 0.0f ? 0.0f : a;
        fn_7100196338(reinterpret_cast<UnkUnit214Owner*>(self->field_0x190->field_0x128->field_0x78), &color);

        self->field_0x190->Place(state->field_0x24, pixels);

        if (self->field_0x1e2)
            fn_71011fd39c(self);

        UnkSpriteGridRenderer* renderer = self->field_0x190->field_0x128->field_0x78;
        renderer->field_0x136 = false;
        fn_710019639c(reinterpret_cast<UnkBlendLayer_710019639c*>(renderer));
        self->vf_0x68();
    }
    self->vf_0x90();
}
