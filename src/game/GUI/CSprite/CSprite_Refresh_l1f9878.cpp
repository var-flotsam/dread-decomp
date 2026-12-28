// GUI::CSprite's unit (tools/tu_map.py): the sprite's refresh (vtable slot 0x60): pushes what changed of its
// derived display state (visibility, place, size, angle, colour) and of its texture rectangle to its scene
// sprite, or to its entry of a sprite batch.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkMinimapView.h"
#include "game/UnkSlotTable_b0238.h"
#include "game/UnkTU1722.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU287.h"
#include "game/UnkXformNode.h"
#include "game/UnkXformStaticZero32.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector2D;
using base::math::Vector3;

struct UnkFadeLayer;
struct UnkSprite_ovb0076;
struct UnkXformNodeNegZ;

UnkGuiPos fn_71011f6344(const UnkGuiAnchor* self);
void fn_71011f9338(UnkSprite_ovb0076* self);
void fn_7100196784(UnkSlotTable_b0238* self, u32 index, bool enable);
void fn_710019684c(UnkSlotTable_b0238* self, u32 index, const UnkSlot_b0238* params);
char* fn_710019693c(char* p0, u32 p1, char* p2);
char* fn_710019697c(char* p0, u32 p1, char* p2);
char* fn_71001969a8(char* p0, u32 p1, char* p2);
void fn_710019c4fc(UnkFadeLayer* layer, const base::color::CColor4F* color);
void fn_710020a6e8(UnkXformNodeNegZ* self, const Vector3* v);

extern const f32 g_unk_710164d1c8;

inline const UnkXformStaticZero32& UnkXformStaticZero() {
    static UnkXformStaticZero32 s_value asm("g_unk_7101d4ec40");
    return s_value;
}

// The complement of that zero's low four bits.
inline u32 UnkXformDefaultFlags() {
    static u32 s_mask asm("g_unk_7101d4ec30") = ~UnkXformStaticZero().value & 0xf;
    return s_mask;
}

// A transform that starts as the identity.
struct UnkIdentityXform_l1f9878 : Transform {
    UnkIdentityXform_l1f9878() {
        for (int i = 0; i < 16; i++)
            m[i / 4][i % 4] = 0.0f;
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
        angle.x = 0.0f;
        angle.y = 0.0f;
        angle.z = 0.0f;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        flags = UnkXformDefaultFlags();
    }
};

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

// The original loads a third argument (zero) that the two-parameter declaration lacks.
using UnkFramePixelsFn = UnkLabelVec2 (*)(s32 key, const UnkLabelVec2* v, bool flag);

struct UnkSpriteLayer_l1f9878 {
    u8 pad_0x0[0x150];
    base::global::CStrId field_0x150;
    u8 pad_0x158[0x2c];
    bool repeat;  // 0x184
};
static_assert(__builtin_offsetof(UnkSpriteLayer_l1f9878, repeat) == 0x184, "UnkSpriteLayer_l1f9878 layout");

struct UnkSpriteView_l1f9878 {
    u8 pad_0x0[0x78];
    UnkSpriteLayer_l1f9878* layer;
    u32 width;   // 0x80: the image's size in pixels
    u32 height;  // 0x84
    u8 pad_0x88[0x8];
    UnkLabelVec2 pos;   // 0x90: the texture rectangle
    UnkLabelVec2 size;  // 0x98

    void Apply() {
        fn_71001c36c0(reinterpret_cast<UnkMinimapView*>(this), reinterpret_cast<CVector2D*>(&pos),
                      reinterpret_cast<CVector2D*>(&size));
    }
    void SetPos(const UnkLabelVec2& v) {
        pos.x = v.x;
        pos.y = v.y;
        Apply();
    }
    void SetSize(const UnkLabelVec2& v) {
        size.x = v.x;
        size.y = v.y;
        Apply();
    }
};
static_assert(__builtin_offsetof(UnkSpriteView_l1f9878, size) == 0x98, "UnkSpriteView_l1f9878 layout");

// The scene object that shows the image: a transform node at +0x18, its view at +0x178.
struct UnkSceneSprite_l1f9878 {
    u8 pad_0x0[0x18];
    u8 node[0xfb];
    bool dirty;  // 0x113
    u8 pad_0x114[0x64];
    UnkSpriteView_l1f9878* view;  // 0x178

    void SetVisible(bool on) { fn_710020ac34(reinterpret_cast<UnkToggle*>(node), on); }
    void Place(f32 depth, const UnkLabelVec2& pos) { fn_710020a4c4(node, UnkMinimapVec3(pos.x, pos.y, depth)); }
    void SetScale(const CVector2D& v) { fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(node), &v); }
    void SetAngle(const Vector3& v) { fn_710020a6e8(reinterpret_cast<UnkXformNodeNegZ*>(node), &v); }
    void SetColor(const CColor4F& color) { fn_710019c4fc(reinterpret_cast<UnkFadeLayer*>(view->layer), &color); }
    void SetTextureRepeat(bool on) { view->layer->repeat = on; }
    void SetTexturePos(const UnkLabelVec2& v) {
        view->SetPos(v);
        dirty = true;
    }
    void SetTextureSize(const UnkLabelVec2& v) {
        view->SetSize(v);
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkSceneSprite_l1f9878, view) == 0x178, "UnkSceneSprite_l1f9878 layout");

struct UnkSpriteBatchInner_l1f9878 {
    u8 pad_0x0[0x80];
    UnkSlotTable_b0238* table;
};

// The scene object that draws sprites together, an entry each.
struct UnkSpriteBatch_l1f9878 {
    u8 pad_0x0[0x128];
    UnkSpriteBatchInner_l1f9878* inner;

    void SetVisible(s32 entry, bool on) { fn_7100196784(inner->table, entry, on); }
    void SetTransform(s32 entry, const Transform& xform) {
        fn_710019684c(inner->table, entry, reinterpret_cast<const UnkSlot_b0238*>(&xform));
    }
    void SetColor(s32 entry, const base::math::UnkVector4D& color) {
        fn_710019693c(reinterpret_cast<char*>(inner->table), entry,
                      reinterpret_cast<char*>(const_cast<base::math::UnkVector4D*>(&color)));
    }
    void SetTexturePos(s32 entry, UnkLabelVec2& v) {
        fn_710019697c(reinterpret_cast<char*>(inner->table), entry, reinterpret_cast<char*>(&v));
    }
    void SetTextureSize(s32 entry, UnkLabelVec2& v) {
        fn_71001969a8(reinterpret_cast<char*>(inner->table), entry, reinterpret_cast<char*>(&v));
    }
};

// An image of a sheet: its rectangle in the sheet's texture.
struct UnkSpriteSheetItem_l1f9878 {
    base::global::CStrId name;
    UnkLabelVec2 pos;   // 0x8
    UnkLabelVec2 size;  // 0x10
};

// The display state (fn_71011cde14) as the sprite reads it.
struct UnkSpriteState_l1f9878 {
    UnkGuiAnchor anchor;
    f32 angle;           // 0x10
    UnkLabelVec2 size;   // 0x14
    UnkLabelVec2 scale;  // 0x1c
    f32 depth;           // 0x24
    CColor4F color;      // 0x28
    s32 stage_key;           // 0x38
    bool active;
    bool visible;
    bool shown;
};
static_assert(__builtin_offsetof(UnkSpriteState_l1f9878, stage_key) == 0x38, "UnkSpriteState_l1f9878 layout");

enum UnkTextureFit_l1f9878 {
    TextureFit_Scale,
    TextureFit_Ini,
    TextureFit_Center,
    TextureFit_End,
};

struct UnkSprite_l1f9878 {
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
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8(s32 frame);

    u8 pad_0x8[0x8c];
    UnkLabelVec2 scale;  // 0x94
    u8 pad_0x9c[0xa8];
    u32 change_flags;  // 0x144
    u8 pad_0x148[0x3d];
    bool autosize;  // 0x185
    u8 pad_0x186[0xa];
    UnkSceneSprite_l1f9878* scene_sprite;  // 0x190
    UnkSpriteBatch_l1f9878* batch;         // 0x198
    s32 batch_entry;                       // 0x1a0
    bool repeat_texture;
    u8 pad_0x1a5[0x3];
    UnkLabelVec2 texture_scale;   // 0x1a8
    UnkLabelVec2 texture_offset;  // 0x1b0
    u8 pad_0x1b8[0x8];
    s32 u_sel_mode;  // 0x1c0
    s32 v_sel_mode;  // 0x1c4
    u8 pad_0x1c8[0x10];
    UnkSpriteSheetItem_l1f9878* item;  // 0x1d8
    u32 sprite_change_flags;           // 0x1e0
    bool scale_tiles_texture;          // 0x1e4
    bool flip_x;
    bool flip_y;
    bool filter_enabled;
    bool use_color_mode_default;

    bool HasBatchEntry() const { return batch && batch_entry != -1; }
    bool LacksBatchEntry() const { return batch && batch_entry == -1; }
};
static_assert(__builtin_offsetof(UnkSprite_l1f9878, change_flags) == 0x144, "UnkSprite_l1f9878 layout");
static_assert(__builtin_offsetof(UnkSprite_l1f9878, scene_sprite) == 0x190, "UnkSprite_l1f9878 layout");
static_assert(__builtin_offsetof(UnkSprite_l1f9878, use_color_mode_default) == 0x1e8, "UnkSprite_l1f9878 layout");

struct UnkPixelScale_ovb0076 {
    u8 pad_0x0[0x10];
    base::math::CVector2D scale;
};

// Where an image's pixel scale is kept (never set in this unit).
static UnkPixelScale_ovb0076* s_pixel_scale_ovb0076 = nullptr;

// The size of the sprite's image in the frame, or zero.
static inline void ImageSize_l1f9878(UnkSprite_l1f9878* self, s32 frame, CVector2D& size) {
    if (frame != 0x7fffffff) {
        if (self->item) {
            UnkLabelVec2 v = fn_7100b82b18(reinterpret_cast<const UnkLabelSource*>(self->item), frame);
            size.x = v.x;
            size.y = v.y;
        } else if (self->scene_sprite) {
            UnkSpriteView_l1f9878* view = self->scene_sprite->view;
            u32 w = view->width;
            u32 h = view->height;
            if (w != 0 && h != 0) {
                f32 fh = (f32)h;
                f32 fw = (f32)w;
                f32 x = s_pixel_scale_ovb0076->scale.x * fw;
                f32 y = s_pixel_scale_ovb0076->scale.y * fh;
                CVector2D pixels = {x, y};
                UnkLabelVec2 v = fn_71011b7fc8(g_unk_717271e8f8, frame, &pixels);
                size.x = v.x;
                size.y = v.y;
            }
        }
    }
}

static inline f32 NonNegative(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

// The colour with each component at least zero.
static inline CColor4F NonNegative(const CColor4F& color) {
    f32 r = color.r;
    f32 g = color.g;
    f32 b = color.b;
    f32 a = color.a;
    CColor4F result;
    result.r = NonNegative(r);
    result.g = NonNegative(g);
    result.b = NonNegative(b);
    result.a = NonNegative(a);
    return result;
}

// The colour times `scale`, with each component at least zero.
static inline CColor4F Scaled(const CColor4F& color, const f32& scale) {
    f32 r = color.r * scale;
    f32 g = color.g * scale;
    f32 b = color.b * scale;
    f32 a = color.a * scale;
    CColor4F result;
    result.r = NonNegative(r);
    result.g = NonNegative(g);
    result.b = NonNegative(b);
    result.a = NonNegative(a);
    return result;
}

static inline UnkLabelVec2 operator+(const UnkLabelVec2& a, const UnkLabelVec2& b) {
    return UnkLabelVec2(a.x + b.x, a.y + b.y);
}
static inline UnkLabelVec2 operator*(const UnkLabelVec2& a, const UnkLabelVec2& b) {
    return UnkLabelVec2(a.x * b.x, a.y * b.y);
}

static inline void SetPoint(UnkLabelVec2& point, const UnkLabelVec2& value) {
    point.x = value.x;
    point.y = value.y;
}

// CLEANUP(steering): barrier: keeps the turned centre's operand order and the size's products in their registers
void fn_71011f9878(UnkGuiDisplayObject* sprite) {
    UnkSprite_l1f9878* self = reinterpret_cast<UnkSprite_l1f9878*>(sprite);
    UnkSpriteState_l1f9878* state = reinterpret_cast<UnkSpriteState_l1f9878*>(fn_71011cde14(sprite));
    if (state->active && state->shown) {
        bool lacks_target = !self->scene_sprite || self->LacksBatchEntry();
        bool image_changed = (self->sprite_change_flags & 1) != 0;
        bool stale = lacks_target || image_changed;
        if (stale)
            fn_71011f9338(reinterpret_cast<UnkSprite_ovb0076*>(self));

        bool has_scene = self->scene_sprite != nullptr;
        bool has_entry = self->HasBatchEntry();
        if (has_scene || has_entry) {
            bool visible = state->active && state->visible && state->color.a > 0.0f;
            if (has_scene)
                self->scene_sprite->SetVisible(visible);
            else
                self->batch->SetVisible(self->batch_entry, visible);

            if (self->autosize && ((self->change_flags & 4) || (self->sprite_change_flags & 2))) {
                self->vf_0xa8(state->stage_key);
                fn_71011cee40(sprite);
            }

            UnkIdentityXform_l1f9878 xform;
            if (self->change_flags & 0x1d) {
                UnkLabelVec2 size = state->size * state->scale;
                f32 half_width = size.x * 0.5f;
                f32 half_height = size.y * 0.5f;
                UnkLabelVec2 point = fn_71011f6344(&state->anchor);
                SetPoint(size, fn_71011b8160(state->stage_key, size));
                UnkLabelVec2 pixel_size = fn_71011b7f48(state->stage_key, size);
                if (state->angle != 0.0f) {
                    // The centre turns with the object, in the frame's proportions.
                    UnkGuiFrame* frame = fn_71011b7a4c(g_unk_717271e8f8, state->stage_key);
                    UnkVec2Result center(half_width, half_height * frame->field_0x38);
                    UnkVec2Result turned = RotateVec2ByAngle(center, state->angle);
                    f32 x = turned.x;
                    f32 y = turned.y;
                    f32 proportion = frame->field_0x34;
#if defined(__aarch64__)
                    // Keeps the turned centre the second operand here and below, though it is read first.
                    asm("" : "+w"(y));
#endif
                    y = proportion * y;
                    f32 left = point.x;
#if defined(__aarch64__)
                    // The same for x.
                    asm("" : "+w"(x));
#endif
                    point.x = left + x;
                    point.y = y + point.y;
                } else {
                    point.x = half_width + point.x;
                    point.y = half_height + point.y;
                }
                SetPoint(point, fn_71011b810c(state->stage_key, point));
                UnkLabelVec2 pixels =
                    reinterpret_cast<UnkFramePixelsFn>(fn_71011b7ec0)(state->stage_key, &point, false);
                if (has_scene)
                    self->scene_sprite->Place(state->depth, pixels);
                else
                    xform.SetTranslation(Vector3(pixels.x, pixels.y, state->depth));
                if (self->change_flags & 0x14) {
                    if (has_scene)
                        self->scene_sprite->SetScale(CVector2D{pixel_size.x, pixel_size.y});
                    else
                        xform.SetScale(Vector3(pixel_size.x, pixel_size.y, 1.0f));
                }
            }
            if (self->change_flags & 2) {
                f32 angle = state->angle;
                if (has_scene)
                    self->scene_sprite->SetAngle(Vector3(0.0f, 0.0f, -angle));
                else
                    xform.SetAngle(Vector3(0.0f, 0.0f, angle));
            }
            UnkSpriteBatch_l1f9878* batch = self->batch;
            s32 entry = self->batch_entry;
            if (batch && entry != -1)
                batch->SetTransform(entry, xform);

            if (self->change_flags & 0x20) {
                if (self->use_color_mode_default) {
                    CColor4F color = Scaled(state->color, g_unk_710164d1c8);
                    if (has_scene)
                        self->scene_sprite->SetColor(color);
                    else
                        self->batch->SetColor(self->batch_entry, fn_7100030878(&color));
                } else {
                    CColor4F color = NonNegative(state->color);
                    if (has_scene)
                        self->scene_sprite->SetColor(color);
                    else
                        self->batch->SetColor(self->batch_entry, fn_7100030878(&color));
                }
            }

            if (!has_scene || self->scene_sprite->view->layer->field_0x150.data == &g_string_pool->empty) {
                if ((self->change_flags & 0x14) || (self->sprite_change_flags & 2)) {
                    UnkLabelVec2 texture_pos(self->item->pos);
                    UnkLabelVec2 texture_size(self->item->size);
                    if (self->u_sel_mode != TextureFit_Scale || self->v_sel_mode != TextureFit_Scale) {
                        CVector2D image_size = {0.0f, 0.0f};
                        ImageSize_l1f9878(self, state->stage_key, image_size);
                        UnkLabelVec2 size(state->size.x * state->scale.x, state->size.y * state->scale.y);
#if defined(__aarch64__)
                        // Keeps the two products in the registers they are given (the width's is recoloured otherwise).
                        asm("" : "+w"(size.x), "+w"(size.y));
#endif
                        f32 ratio_x = size.x / image_size.x;
                        switch (self->u_sel_mode) {
                        case TextureFit_Ini:
                            texture_size.x = ratio_x * texture_size.x;
                            break;
                        case TextureFit_Center:
                            texture_size.x = ratio_x * texture_size.x;
                            texture_pos.x += (self->item->size.x - texture_size.x) * 0.5f;
                            break;
                        case TextureFit_End:
                            texture_size.x = ratio_x * texture_size.x;
                            texture_pos.x += self->item->size.x - texture_size.x;
                            break;
                        }
                        f32 ratio_y = size.y / image_size.y;
                        switch (self->v_sel_mode) {
                        case TextureFit_Ini:
                            texture_size.y = ratio_y * texture_size.y;
                            break;
                        case TextureFit_Center:
                            texture_size.y = ratio_y * texture_size.y;
                            texture_pos.y += (self->item->size.y - texture_size.y) * 0.5f;
                            break;
                        case TextureFit_End:
                            texture_size.y = ratio_y * texture_size.y;
                            texture_pos.y += self->item->size.y - texture_size.y;
                            break;
                        }
                    }
                    if (self->scale_tiles_texture) {
                        texture_size.x = self->scale.x * texture_size.x;
                        texture_size.y = self->scale.y * texture_size.y;
                    }
                    if (self->flip_x) {
                        texture_pos.x = self->item->pos.x + self->item->size.x;
                        texture_size.x = -self->item->size.x;
                    }
                    if (self->flip_y) {
                        texture_pos.y = self->item->pos.y + self->item->size.y;
                        texture_size.y = -self->item->size.y;
                    }
                    texture_size.x = self->texture_scale.x * texture_size.x;
                    texture_size.y = self->texture_scale.y * texture_size.y;
                    texture_pos.x = self->texture_offset.x + texture_pos.x;
                    texture_pos.y = self->texture_offset.y + texture_pos.y;
                    if (has_scene) {
                        self->scene_sprite->SetTexturePos(texture_pos);
                        self->scene_sprite->SetTextureSize(texture_size);
                        self->scene_sprite->SetTextureRepeat(self->repeat_texture);
                    } else {
                        self->batch->SetTexturePos(self->batch_entry, texture_pos);
                        self->batch->SetTextureSize(self->batch_entry, texture_size);
                    }
                }
            }
        }
        self->vf_0x68();
    } else if (self->scene_sprite) {
        self->scene_sprite->SetVisible(false);
    }
    self->vf_0x90();
}
