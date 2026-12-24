// GUI::CLabel (tools/tu_map.py unit 2752): places the label's laid-out runs and their glyphs for the current
// frame, shows the runs of the current page and reveals their characters up to the label's limit.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiItemState.h"
#include "game/UnkGuiPos.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkTU135.h"
#include "game/UnkTU1722.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU287.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkLabelFontView_b52;
struct UnkOwner_71011b8724;
struct UnkFrameOwner;
struct UnkModeOwner257;
struct UnkTextStyle_da92b0;
struct UnkXformNodeNegZ;
struct UnkFadeLayer;

void fn_71011eec70(UnkGuiDisplayObject* object);  // Lays the label out.
s32 CLabel_GetVisibleLineCount(UnkLabelFontView_b52* self);
void* fn_71011b8724(UnkOwner_71011b8724* self, const base::global::CStrId* key);
u32 fn_7100147960(void* font, u32 c);  // The width of a character.
UnkVec2Result fn_71011cf1b4(UnkGuiDisplayObject* self, const UnkVec2Result& point);
void fn_710020c128(UnkToggle* self, bool on);
u32 fn_710021acb0(u32 color);
void fn_71001c465c(UnkModeOwner257* self, s32 mode);
UnkGuiPos fn_71011f61bc(const UnkGuiItemState* state, const UnkGuiPos* pos);
const UnkLabelVec2* fn_71011b7e74(UnkGuiRoot* root);  // The root's scale.
void fn_710020bbe4(void* position, const f32* value);
void SetColorAndCacheRGBA8Bytes(UnkTextStyle_da92b0* self, const f32* color);
UnkLabelSource* CGUIManager_FindInEntryListByKey(UnkGuiRoot* root, const void* key);
void fn_7100b1c56c(const UnkGuiItemState* parent, UnkGuiItemState* out, const UnkGuiItemState* child, u32 mode,
                   u32 changes);
void fn_710020a6e8(UnkXformNodeNegZ* self, const Vector3* v);
void fn_710019c4fc(UnkFadeLayer* layer, const base::color::CColor4F* color);

extern const f32 g_unk_710164d1c8;  // the colour scale

// The original loads a third argument that the two-parameter declaration lacks.
using UnkFramePixelsFn = UnkLabelVec2 (*)(s32 key, const UnkLabelVec2* v, bool flag);

// An item's display state in full (src/game/UnkGuiItemState.cpp): shown in the parent's frame by default.
struct UnkLabelItemState_l1ec768 {
    UnkGuiAnchor anchor;  // the offset is the position
    f32 angle;
    f32 width;
    f32 height;
    UnkLabelVec2 scale;
    f32 depth;
    f32 r, g, b, a;
    s32 frame;  // 0x7fffffff: the parent's
    bool field_0x3c;
    u8 field_0x3d;
    u8 field_0x3e;

    UnkLabelItemState_l1ec768()
        : anchor{0, 0, UnkGuiPos(0.0f, 0.0f)}, angle(0.0f), width(1.0f), height(1.0f), scale(1.0f, 1.0f), depth(0.0f),
          r(1.0f), g(1.0f), b(1.0f), a(1.0f), frame(0x7fffffff), field_0x3c(true), field_0x3d(1),
          field_0x3e(0) {}

    UnkGuiItemState* AsState() { return reinterpret_cast<UnkGuiItemState*>(this); }
    const UnkGuiItemState* AsState() const { return reinterpret_cast<const UnkGuiItemState*>(this); }
    void Scale(f32 factor) {
        scale.x = factor * scale.x;
        scale.y = factor * scale.y;
    }
};
static_assert(sizeof(UnkLabelItemState_l1ec768) == 0x40, "UnkLabelItemState_l1ec768 layout");

// A flag set in both, as a byte (src/game/UnkGuiItemState.cpp).
static inline u8 UnkBothSet(u8 a, u8 b) { return a ? b : 0; }

// Whether an item is shown and not fully transparent.
static inline bool Visible(const UnkLabelItemState_l1ec768& state) {
    return UnkBothSet(state.field_0x3c, state.field_0x3d) && state.a > 0.0f;
}

// The layer a run's text is drawn with: its colour, the characters it shows and its style.
struct UnkLabelRunLayer_l1ec768 {
    u8 pad_0x0[0x14c];
    u32 color;  // 0x14c
    u8 pad_0x150[0x10];
    s32 shown;  // 0x160: the characters drawn
    u8 pad_0x164[0x50];
    bool field_0x1b4;
    u32 field_0x1b8;
    u32 field_0x1bc;

    void SetColor(u32 value) { color = fn_710021acb0(value); }
};
static_assert(__builtin_offsetof(UnkLabelRunLayer_l1ec768, field_0x1bc) == 0x1bc, "layout");

// A run's text node: its layer, scale and length.
struct UnkLabelRunText_l1ec768 {
    u8 pad_0x0[0x78];
    UnkLabelRunLayer_l1ec768* layer;
    u8 pad_0x80[0x14];
    f32 scale_x;  // 0x94
    f32 scale_y;
    u8 pad_0x9c[0x40];
    s32 length;  // 0xdc

    void SetScale(const UnkLabelVec2& scale) {
        scale_x = scale.x;
        scale_y = scale.y;
    }
};
static_assert(__builtin_offsetof(UnkLabelRunText_l1ec768, length) == 0xdc, "layout");

// The GUI root's text object a run draws with.
struct UnkLabelRunObject_l1ec768 {
    u8 pad_0x0[0x20];
    UnkToggle node;                 // 0x20
    UnkLabelRunText_l1ec768* text;  // 0x130

    void SetColor(u32 color) { text->layer->SetColor(color); }
    void SetMode(s32 mode) { fn_71001c465c(reinterpret_cast<UnkModeOwner257*>(text), mode); }
    void SetField0x1b4(bool value) { text->layer->field_0x1b4 = value; }
    void SetField0x1b8(u32 value) { text->layer->field_0x1b8 = value; }
    void SetField0x1bc(u32 value) { text->layer->field_0x1bc = value; }
    void SetScale(const UnkLabelVec2& scale) {
        text->SetScale(scale);
        node.flag_0xfb = true;
    }
    void SetPosition(const UnkLabelVec2& place, f32 depth) {
        CVector3D position = {place.x, place.y, depth};
        fn_710020bbe4(&node, &position.x);
    }
};
static_assert(__builtin_offsetof(UnkLabelRunObject_l1ec768, text) == 0x130, "layout");

// The object a glyph is drawn with.
struct UnkLabelGlyphLayerHolder_l1ec768 {
    u8 pad_0x0[0x78];
    UnkFadeLayer* layer;
};
struct UnkLabelGlyphObject_l1ec768 {
    u8 pad_0x0[0x18];
    UnkToggle node;  // 0x18
    u8 pad_0x128[0x44];
    UnkLabelVec2 size;  // 0x16c
    u8 pad_0x174[0x4];
    UnkLabelGlyphLayerHolder_l1ec768* holder;  // 0x178

    void Show() { fn_710020ac34(&node, true); }
    void Hide() { fn_710020ac34(&node, false); }
    void SetPosition(const UnkLabelVec2& place, f32 depth) {
        fn_710020a4c4(&node, UnkMinimapVec3(place.x, place.y, depth));
    }
    void SetAngle(f32 angle) {
        Vector3 angles(0.0f, 0.0f, angle);
        fn_710020a6e8(reinterpret_cast<UnkXformNodeNegZ*>(&node), &angles);
    }
    void SetScale(UnkLabelVec2 scale) {
        fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(&node), reinterpret_cast<const CVector2D*>(&scale));
    }
};
static_assert(__builtin_offsetof(UnkLabelGlyphObject_l1ec768, holder) == 0x178, "layout");

// A glyph of a run: a font glyph (kind 1) or a sprite, found by its id.
struct UnkLabelPlacedGlyph_l1ec768 {
    u32 kind;
    u8 pad_0x4[0x4];
    u8 id[0x8];
    u8 pad_0x10[0x4];
    UnkLabelVec2 position;  // 0x14
    f32 offset_x;           // 0x1c
    f32 scale;              // 0x20: negative when the sprite keeps its own size
    s32 frame;
    UnkLabelGlyphObject_l1ec768* object;
};
static_assert(sizeof(UnkLabelPlacedGlyph_l1ec768) == 0x30, "layout");

// A run of a line.
struct UnkLabelPlacedRun_l1ec768 {
    s32 frame;
    u8 pad_0x4[0x28];
    UnkLabelVec2 position;  // 0x2c
    f32 offset_x;           // 0x34
    f32 offset_y;           // 0x38
    u8 pad_0x3c[0x4];
    UnkLabelPlacedGlyph_l1ec768* glyphs;  // 0x40
    u32 glyph_count;                      // 0x48
    u8 pad_0x4c[0x1c];
    UnkLabelRunObject_l1ec768* object;  // 0x68
};
static_assert(sizeof(UnkLabelPlacedRun_l1ec768) == 0x70, "layout");

struct UnkLabelRunNode_l1ec768 {
    UnkLabelPlacedRun_l1ec768* run;
    UnkLabelRunNode_l1ec768* next;
};
struct UnkLabelPlacedLine_l1ec768 {
    u8 pad_0x0[0x18];
    UnkLabelRunNode_l1ec768* runs;
};
struct UnkLabelLineNode_l1ec768 {
    UnkLabelPlacedLine_l1ec768* line;
    UnkLabelLineNode_l1ec768* next;
};

// The skin colour a label may take.
struct UnkLabelSkin_l1ec768 {
    u8 pad_0x0[0x38];
    u32 color;
};

// The label as it is placed here.
struct UnkLabel_l1ec768 : UnkGuiDisplayObject {
    u8 pad_0x198[0xc8];
    base::global::CStrId font_id;  // 0x260
    u8 pad_0x268[0x30];
    UnkFrameOwner* font;  // 0x298
    u8 pad_0x2a0[0x10];
    s32 line_height;  // 0x2b0: the font's when negative
    u8 pad_0x2b4[0x4];
    s32 mode;  // 0x2b8
    u8 pad_0x2bc[0xc];
    u32 line_count;  // 0x2c8
    u8 pad_0x2cc[0x4];
    UnkLabelLineNode_l1ec768* lines;  // 0x2d0
    u8 pad_0x2d8[0x18];
    u32 current_line;  // 0x2f0
    bool skin_color;   // 0x2f4
    u8 pad_0x2f5[0x3];
    u32 color;  // 0x2f8
    u8 pad_0x2fc[0x4];
    u32 first_run;  // 0x300: the first run of the page shown
    u8 pad_0x304[0x8];
    s32 shown;   // 0x30c: the characters shown
    s32 reveal;  // 0x310: the characters to show, all when negative
    u8 pad_0x314[0x1c];
    bool field_0x330;
    u8 pad_0x331[0x3];
    u32 field_0x334;
    u32 field_0x338;

    UnkFrameOwner* Font() {
        if (!font && fn_71011cde14(this)->frame != 0x7fffffff && font_id.data != &g_string_pool->empty)
            font = static_cast<UnkFrameOwner*>(CGUIManager_GetOrLoadCachedByPath(g_unk_717271e8f8, &font_id));
        return font;
    }
};
static_assert(__builtin_offsetof(UnkLabel_l1ec768, font_id) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkLabel_l1ec768, lines) == 0x2d0, "layout");
static_assert(__builtin_offsetof(UnkLabel_l1ec768, field_0x338) == 0x338, "layout");

static inline f32 NonNegative(f32 v) { return v <= 0.0f ? 0.0f : v; }

static inline UnkLabelVec2 operator+(const UnkLabelVec2& a, const UnkLabelVec2& b) {
    return UnkLabelVec2(a.x + b.x, a.y + b.y);
}
static inline UnkLabelVec2 operator*(const UnkLabelVec2& a, const UnkLabelVec2& b) {
    return UnkLabelVec2(a.x * b.x, a.y * b.y);
}
static inline UnkLabelVec2 operator*(const UnkLabelVec2& v, f32 factor) {
    return UnkLabelVec2(v.x * factor, v.y * factor);
}

static inline void SetPoint(UnkLabelVec2& point, const UnkLabelVec2& value) {
    point.x = value.x;
    point.y = value.y;
}

// A colour scaled for the text's layer, each component at least zero.
inline void SetScaledColor_l1ec768(CColor4F& color, const UnkLabelItemState_l1ec768& state, const f32& factor) {
    f32 r = state.r * factor;
    f32 g = state.g * factor;
    f32 b = state.b * factor;
    f32 a = state.a * factor;
    color.r = NonNegative(r);
    color.g = NonNegative(g);
    color.b = NonNegative(b);
    color.a = NonNegative(a);
}

// A size of the root's in the units of a frame.
static inline UnkLabelVec2 FrameSize(UnkGuiRoot* root, s32 frame, f32 width, f32 height) {
    CVector2D size = {width, height};
    return fn_71011b7e7c(root, frame, &size);
}

// Where a run starts in the label's frame: its place `at` (already turned and scaled by the label's state), offset
// by the label's position and the run's own offsets.
inline UnkLabelVec2 RunPosition_l1ec768(const UnkLabelItemState_l1ec768* state, const UnkLabelPlacedRun_l1ec768* run,
                                        const UnkGuiPos& at, f32 page_top) {
    return UnkLabelVec2(state->anchor.offset.x + at.x + run->offset_x,
                        page_top + (state->anchor.offset.y + at.y));
}

// A point of the frame on the screen.
static inline UnkLabelVec2 ToScreen(s32 frame, const UnkLabelVec2& point, bool flag) {
    return reinterpret_cast<UnkFramePixelsFn>(fn_71011b7ec0)(frame, &point, flag);
}

void fn_71011ec768(UnkLabelLayout* layout) {
    UnkLabel_l1ec768* self = reinterpret_cast<UnkLabel_l1ec768*>(layout);
    s32 reveal = self->reveal;
    auto* state = reinterpret_cast<UnkLabelItemState_l1ec768*>(fn_71011cde14(self));
    if (state->frame != 0x7fffffff && self->line_count != 0) {
        fn_71011eec70(self);
        s32 page_runs = CLabel_GetVisibleLineCount(reinterpret_cast<UnkLabelFontView_b52*>(self));
        UnkFrameOwner* font = self->Font();
        auto* skin = static_cast<UnkLabelSkin_l1ec768*>(
            fn_71011b8724(reinterpret_cast<UnkOwner_71011b8724*>(g_unk_717271e8f8), &self->font_id));
        f32 space_width = (f32)fn_7100147960(font, ' ');
        f32 line_height = self->line_height >= 0 ? (f32)self->line_height : (f32)fn_71001479dc(font, ' ');
        UnkLabelVec2 scaled = FrameSize(g_unk_717271e8f8, state->frame, space_width, line_height);
        UnkVec2Result local = fn_71011cf1b4(self, reinterpret_cast<const UnkVec2Result&>(scaled));

        self->shown = 0;
        bool placed = false;
        s32 left = self->reveal;
        u32 line_index = 0;
        for (UnkLabelLineNode_l1ec768* line = self->lines; line; line = line->next, ++line_index) {
            bool current = Visible(*state) && self->current_line == line_index;
            f32 page_top = 0.0f;
            u32 run_index = 0;
            for (UnkLabelRunNode_l1ec768* node = line->line->runs; node; node = node->next, ++run_index) {
                UnkLabelPlacedRun_l1ec768* run = node->run;
                if (run_index == self->first_run)
                    page_top = -run->position.y;
                bool visible = current && run_index >= self->first_run && run_index < self->first_run + page_runs;
                fn_710020c128(&run->object->node, visible);
                if (!visible) {
                    for (u64 i = 0; i < run->glyph_count; ++i) {
                        if (UnkLabelGlyphObject_l1ec768* object = run->glyphs[i].object)
                            object->Hide();
                    }
                    continue;
                }

                s32 length = run->object->text->length;
                self->shown += length;
                if (reveal < 0) {
                    run->object->text->layer->shown = length;
                } else if (left < length) {
                    run->object->text->layer->shown = left;
                    left = 0;
                } else {
                    run->object->text->layer->shown = length;
                    left -= length;
                }
                u32 color = self->skin_color ? skin->color : 0;
                if (self->color != 0)
                    color = self->color;
                run->object->SetColor(color);
                run->object->SetMode(self->mode);
                run->object->SetField0x1b4(self->field_0x330);
                run->object->SetField0x1bc(self->field_0x338);
                run->object->SetField0x1b8(self->field_0x334);

                UnkLabelVec2 framed = fn_71011b810c(
                    state->frame,
                    RunPosition_l1ec768(state, run, fn_71011f61bc(state->AsState(), &run->position), page_top));
                UnkLabelVec2 screen = ToScreen(state->frame, UnkLabelVec2(0.0f, run->offset_y) + framed, true);
                UnkLabelVec2 run_scale = state->scale * *fn_71011b7e74(g_unk_717271e8f8);
                run->object->SetScale(run_scale);
                run->object->SetPosition(screen, state->depth);
                CColor4F run_color;
                SetScaledColor_l1ec768(run_color, *state, g_unk_710164d1c8);
                SetColorAndCacheRGBA8Bytes(reinterpret_cast<UnkTextStyle_da92b0*>(run->object->text->layer), &run_color.r);

                const f32 color_scale = g_unk_710164d1c8;

                for (u64 i = 0; i < run->glyph_count; ++i) {
                    UnkLabelPlacedGlyph_l1ec768* glyph = &run->glyphs[i];
                    if (!glyph->object)
                        continue;
                    glyph->object->Show();
                    bool shown;
                    {
                        UnkLabelItemState_l1ec768 item;
                        UnkLabelVec2 position(glyph->position.x / state->scale.x, glyph->position.y / state->scale.y);
                        UnkLabelSource* source = CGUIManager_FindInEntryListByKey(g_unk_717271e8f8, &glyph->id);
                        UnkLabelVec2 size(0.0f, 0.0f);
                        if (source) {
                            SetPoint(size, fn_7100b82b18(source, state->frame));
                            if (glyph->scale >= 0.0f)
                                item.Scale(glyph->scale);
                        } else {
                            UnkLabelVec2 own = glyph->object->size;
                            SetPoint(size, fn_71011b7f88(state->frame, own));
                            item.angle = 0.0f;
                        }
                        UnkLabelVec2 extent(size.x * item.scale.x, item.scale.y * size.y);
                        position.y += (local.y - extent.y) * 0.5f;
                        item.field_0x3c = true;
                        position = position + UnkLabelVec2(glyph->offset_x, run->offset_y);
                        item.anchor.offset = position;
                        fn_7100b1c56c(state->AsState(), item.AsState(), item.AsState(), 0xffffffff, 0xffffffff);

                        UnkLabelVec2 center = fn_71011b810c(item.frame, item.anchor.offset);
                        UnkLabelVec2 half = extent * 0.5f;
                        center.x = half.x + center.x;
                        center.y = half.y + center.y;
                        if (glyph->kind == 1) {
                            UnkLabelVec2 drop = fn_71011b8078(state->frame, UnkLabelVec2(0.0f, -1.0f));
                            center.x = drop.x + center.x;
                            center.y = drop.y + center.y;
                        }
                        UnkLabelVec2 place = ToScreen(item.frame, center, false);
                        place.y += 0.008333f;
                        glyph->object->SetPosition(place, item.depth);
                        glyph->object->SetAngle(-item.angle);
                        if (source && glyph->scale >= 0.0f) {
                            UnkLabelVec2 sized(extent.x, extent.y);
                            SetPoint(sized, fn_71011b8160(item.frame, sized));
                            UnkLabelVec2 scale = fn_71011b7f48(item.frame, sized);
                            glyph->object->SetScale(scale);
                        }
                        item.r *= 0.925f;
                        item.g *= 0.925f;
                        item.b *= 0.925f;
                        CColor4F glyph_color;
                        SetScaledColor_l1ec768(glyph_color, item, color_scale);
                        fn_710019c4fc(glyph->object->holder->layer, &glyph_color);
                        shown = item.field_0x3c;
                    }
                    if (shown)
                        glyph->object->Show();
                    else
                        glyph->object->Hide();
                }
                placed = true;
            }
        }
        self->vf_0x68();
        if (reveal < 0 && placed)
            self->reveal = self->shown;
    }
    self->vf_0x90();
}
