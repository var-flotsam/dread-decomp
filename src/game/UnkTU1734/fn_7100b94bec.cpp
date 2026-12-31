// Unit 1734 of tools/tu_map.py (no class hint): a screen's reveal, one step per call: steps 0 to 3 each wait
// out a delay and then bring in one more object (with a sound); step 4 brings in the last two, applies the
// text style and plays the closing sound. The text block's transition runs while it is in use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "game/AddButtonFromTemplateToList.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkCurveSettings.h"
#include "game/UnkCurve_7100eb7358.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2747.h"
#include "game/UnkTextParams_lb94bec.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;

struct UnkTextStyle_lb94bec {
    UnkTextParams_lb94bec params;
    u8 pad_0xc[0x4];
    CRntString font;  // 0x10
    u8 pad_0x40[0x38];
    u32 field_0x78;
};
static_assert(__builtin_offsetof(UnkTextStyle_lb94bec, field_0x78) == 0x78, "UnkTextStyle_lb94bec layout");

// A display object as far as this file uses it: its colour at +0xa0.
struct UnkGuiObjView_lb94bec {
    u8 pad_0x0[0xa0];
    unk_gui::UnkColor color;  // 0xa0
};

struct UnkReveal_lb94bec {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30: what the sounds play for
    u8 pad_0x38[0x10];
    UnkGuiDisplayObject* logo;  // 0x48
    UnkGuiDisplayObject* items[4];  // 0x50
    u8 pad_0x70[0x8];
    UnkGuiObj* label;  // 0x78
    u8 pad_0x80[0x8];
    UnkGuiDisplayObject* footer;  // 0x88
    bool alternate;  // 0x90
    u8 pad_0x91[0x3];
    s32 step;  // 0x94
    f32 timer;  // 0x98
    u8 pad_0x9c[0x4];
    UnkCurve_7100eb7358 text;  // 0xa0
};
static_assert(__builtin_offsetof(UnkReveal_lb94bec, text) == 0xa0, "UnkReveal_lb94bec layout");

// Copies a style into a curve; returns whether it changed the curve's on value or its string.
static inline bool ApplyStyle(UnkCurve_7100eb7358* block, const UnkTextStyle_lb94bec* style) {
    bool changed = style->params.field_0x4 != block->range.on_value ||
                   CRntString_KeysDiffer(&style->font, block->modifiers.Str());
    block->range = reinterpret_cast<const UnkCurveRange&>(style->params);
    CRntString_Assign(block->modifiers.Str(), &style->font);
    block->mode = style->field_0x78;
    return changed;
}

// Brings an object in: back to its own colour, fully shown, fading in.
static inline void BringIn(UnkGuiDisplayObject*& object) {
    fn_71011ce488(object, &reinterpret_cast<UnkGuiObjView_lb94bec*>(object)->color);
    fn_71011cec68(object, 1.0f);
    fn_71011ce208(object, 0.2f);
}

// Plays the step's sound and moves on to the next one.
static inline void FinishStep(UnkReveal_lb94bec* self) {
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0228), self->owner);
    self->step++;
}

// Steps 0 to 3: once the delay has passed, the step's object comes in.
static inline void RevealItem(UnkReveal_lb94bec* self, u32 index, f32 delay, f32 dt) {
    self->timer += dt;
    if (self->timer > delay) {
        self->timer = 0.0f;
        BringIn(self->items[index]);
        FinishStep(self);
    }
}

void fn_7100b94bec(UnkReveal_lb94bec* self, f32 dt) {
    switch (self->step) {
    case 0:
        RevealItem(self, 0, 1.0f, dt);
        break;
    case 1:
        RevealItem(self, 1, 0.5f, dt);
        break;
    case 2:
        RevealItem(self, 2, 1.0f, dt);
        break;
    case 3:
        RevealItem(self, 3, 0.5f, dt);
        break;
    case 4:
        self->timer += dt;
        if (self->timer > 1.0f) {
            BringIn(self->logo);
            BringIn(self->footer);
            // The curve is refreshed whether or not the style changed it.
            ApplyStyle(&self->text, &g_unk_7172769c08);
            if (self->text.on)
                unk_gui::fn_7100eb7358(&self->text, 0, 1);
            unk_gui::fn_7100eb7358(&self->text, 1, 0);
            fn_71011cfba8(self->label, self->text.value);
            const bool alternate = self->alternate;
            fn_7100fc9d78(g_unk_717275c380,
                          reinterpret_cast<UnkStateKey*>(alternate ? &g_unk_71729f0278 : &g_unk_71729f0228),
                          self->owner);
            self->step = -1;
        }
        break;
    }
    if (self->text.on) {
        fn_7100eb7470(&self->text, dt);
        fn_71011cfba8(self->label, self->text.value);
    }
}
