// Unit 1159 (no name hint): an element's per-frame update. It runs while the element is enabled (+0x25)
// and either its own name is a given one or it inherits visibility (+0x24) from its parent (always, with
// no parent); otherwise its render record's two counters are cleared. Then the base step, a timed colour
// blend towards the target colour, the render colour scaled by the element's alpha, the position step,
// and the render record's layer from the element's and the parent's offsets. Names and layouts are
// placeholders.
#include "base/color/CColor4F.h"
#include "types.h"

using base::color::CColor4F;

struct UnkElementRender_l744e4c {
    f32 pos[3];
    CColor4F color;  // 0xc
    u8 pad_0x1c[4];
    u8 field_0x20;
    u8 field_0x21;
    u8 field_0x22;
    u8 field_0x23;
    u8 layer;  // 0x24
};

struct UnkElementParent_l744e4c {
    u8 pad_0x0[0x24];
    u8 visible;  // 0x24
    u8 pad_0x25[0x17];
    u8 layer;  // 0x3c
};

struct UnkElementName_l744e4c {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkElementNamed_l744e4c {
    UnkElementName_l744e4c* name;
};

struct UnkElement_l744e4c {
    u8 pad_0x0[0x10];
    UnkElementParent_l744e4c* parent;  // 0x10
    UnkElementRender_l744e4c* render;  // 0x18
    u8 pad_0x20[4];
    u8 visible;  // 0x24
    u8 enabled;  // 0x25
    u8 pad_0x26[0x26];
    u8 layer_offset;  // 0x4c
    u8 pad_0x4d[0xb];
    UnkElementNamed_l744e4c* named;  // 0x58
    u8 pad_0x60[0x5c];
    u8 layer;  // 0xbc
    u8 pad_0xbd[3];
    f32 alpha;  // 0xc0
    u8 pad_0xc4[0x54];
    CColor4F color;          // 0x118
    f32 blend_time;          // 0x128
    f32 blend_remaining;     // 0x12c
    CColor4F target_color;   // 0x130
    CColor4F start_color;    // 0x140
    u8 hide_after_blend;     // 0x150
};
static_assert(__builtin_offsetof(UnkElement_l744e4c, named) == 0x58, "layout");
static_assert(__builtin_offsetof(UnkElement_l744e4c, layer) == 0xbc, "layout");
static_assert(__builtin_offsetof(UnkElement_l744e4c, color) == 0x118, "layout");
static_assert(__builtin_offsetof(UnkElement_l744e4c, hide_after_blend) == 0x150, "layout");

void fn_7100744fb0(UnkElement_l744e4c* self, f32 dt);
void fn_71007451d0(UnkElement_l744e4c* self, f32 dt);

void fn_7100744e4c(UnkElement_l744e4c* self, f32 dt) {
    bool special = false;
    if (self->named)
        special = self->named->name->hash == 0x7531238cb72381d8ULL;
    bool run = false;
    if (self->enabled) {
        bool inherited = false;
        if (self->visible) {
            if (UnkElementParent_l744e4c* parent = self->parent)
                inherited = parent->visible != 0;
            else
                inherited = true;
        }
        run = special || inherited;
    }
    if (!run) {
        self->render->field_0x22 = 0;
        self->render->field_0x23 = 0;
        return;
    }
    fn_7100744fb0(self, dt);
    if (self->blend_remaining > 0.0f) {
        f32 remaining = self->blend_remaining - dt;
        self->blend_remaining = remaining;
        if (remaining <= 0.0f) {
            self->blend_remaining = 0.0f;
            const CColor4F* target = &self->target_color;
            self->color = *target;
            if (self->hide_after_blend)
                self->visible = 0;
        } else {
            f32 duration = self->blend_time;
            CColor4F c = LerpColor4FClampedNonNegative((duration - remaining) / duration, self->start_color,
                                                       self->target_color);
            self->color = c;
        }
    }
    const CColor4F* current = &self->color;
    self->render->color = *current;
    self->render->color.a = self->alpha * self->render->color.a;
    fn_71007451d0(self, dt);
    // The layer: the parent's (when there is one) plus the element's own two.
    u8 second = self->layer;
    u8 first;
    if (self->parent) {
        first = self->parent->layer + second;
        second = self->layer_offset;
    } else {
        first = self->layer_offset;
    }
    self->render->layer = first + second;
}
