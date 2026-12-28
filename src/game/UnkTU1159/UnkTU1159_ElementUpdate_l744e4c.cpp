// Unit 1159 (no name hint): an element's per-frame update. It runs while the element is enabled (+0x25)
// and either its own name is a given one or it inherits visibility (+0x24) from its parent (always, with
// no parent); otherwise its render record's two counters are cleared. Then the base step, a timed colour
// blend towards the target colour, the render colour scaled by the element's alpha, the position step,
// and the render record's layer from the element's and the parent's offsets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "game/UnkBBElement_b218.h"
#include "types.h"

using base::color::CColor4F;

void fn_7100744fb0(UnkBBElement_b218* self, f32 dt);
void fn_71007451d0(UnkBBElement_b218* self, f32 dt);

void fn_7100744e4c(UnkBBElement_b218* self, f32 dt) {
    bool special = false;
    if (self->named)
        special = self->named->name->hash == 0x7531238cb72381d8ULL;
    bool run = false;
    if (self->enabled) {
        bool inherited = false;
        if (self->visible) {
            if (UnkBBElementParent_b218* parent = self->parent)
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
