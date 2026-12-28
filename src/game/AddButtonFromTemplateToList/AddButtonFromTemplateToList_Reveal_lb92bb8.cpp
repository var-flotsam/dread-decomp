// Unit 1734 of tools/tu_map.py: a screen's timed reveal. Steps 0 and 1 each wait out a delay and bring in one
// object with a sound; step 2 brings in three, applies the text style and plays the closing sound. After
// that the text block's transition runs while it is in use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "game/AddButtonFromTemplateToList.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2747.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;

using unk_static_init::UnkEnumType;

// A text style's three numbers, copied as one.
struct UnkTextParams_lb94bec {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
};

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

struct UnkTextBlock_lb94bec {
    u8 pad_0x0[0x50];
    UnkTextParams_lb94bec params;  // 0x50
    u8 pad_0x5c[0x4];
    CRntString font;  // 0x60
    u8 pad_0x90[0x38];
    u32 field_0xc8;
    u8 pad_0xcc[0x4];
    f32 alpha;  // 0xd0
    u8 pad_0xd4[0x1];
    bool in_use;  // 0xd5
};
static_assert(__builtin_offsetof(UnkTextBlock_lb94bec, field_0xc8) == 0xc8, "UnkTextBlock_lb94bec layout");
static_assert(__builtin_offsetof(UnkTextBlock_lb94bec, in_use) == 0xd5, "UnkTextBlock_lb94bec layout");

// The mode globals as far as this file reads them.
struct UnkModeFlagsView_lb92bb8 {
    u8 pad_0x0[0xc68];
    bool field_0xc68;
};

struct UnkReveal_lb92bb8 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30: what the sounds play for
    u8 pad_0x38[0x18];
    UnkGuiDisplayObject* first;   // 0x50
    UnkGuiDisplayObject* second;  // 0x58
    UnkGuiDisplayObject* third;   // 0x60
    UnkGuiObj* label;             // 0x68
    u8 pad_0x70[0x8];
    UnkGuiDisplayObject* logo;    // 0x78
    UnkGuiDisplayObject* footer;  // 0x80
    bool alternate;               // 0x88
    u8 pad_0x89[0x3];
    s32 step;   // 0x8c
    f32 timer;  // 0x90
    u8 pad_0x94[0x4];
    UnkTextBlock_lb94bec text;  // 0x98
};
static_assert(__builtin_offsetof(UnkReveal_lb92bb8, text) == 0x98, "UnkReveal_lb92bb8 layout");

// Copies a style into a text block; returns whether it changed the block's second number or font name.
static inline bool ApplyStyle(UnkTextBlock_lb94bec* block, const UnkTextStyle_lb94bec* style) {
    bool changed = style->params.field_0x4 != block->params.field_0x4 || CRntString_KeysDiffer(&style->font, &block->font);
    block->params = style->params;
    CRntString_Assign(&block->font, &style->font);
    block->field_0xc8 = style->field_0x78;
    return changed;
}

// Brings an object in: back to its own colour, fully shown, fading in.
static inline void BringIn(UnkGuiDisplayObject*& object) {
    fn_71011ce488(object, &reinterpret_cast<UnkGuiObjView_lb94bec*>(object)->color);
    fn_71011cec68(object, 1.0f);
    fn_71011ce208(object, 0.2f);
}

// Steps 0 and 1: once the delay has passed, the step's object comes in.
static inline void RevealItem(UnkReveal_lb92bb8* self, UnkGuiDisplayObject*& object, f32 delay, f32 dt) {
    self->timer += dt;
    if (self->timer > delay) {
        self->timer = 0.0f;
        BringIn(object);
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0228), self->owner);
        self->step++;
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b92bb8(UnkReveal_lb92bb8* self, f32 dt) {
    switch (self->step) {
    case 0:
        RevealItem(self, self->first, 1.0f, dt);
        break;
    case 1:
        RevealItem(self, self->second, 0.5f, dt);
        break;
    case 2:
        self->timer += dt;
        if (self->timer > 1.0f) {
            BringIn(self->logo);
            BringIn(self->footer);
            BringIn(self->third);
            if (reinterpret_cast<UnkModeFlagsView_lb92bb8*>(g_unk_71726bc570)->field_0xc68) {
                // The block is refreshed whether or not the style changed it.
                ApplyStyle(&self->text, &g_unk_7172769c08);
                if (self->text.in_use)
                    unk_gui::fn_7100eb7358(&self->text, 0, 1);
                unk_gui::fn_7100eb7358(&self->text, 1, 0);
                fn_71011cfba8(self->label, self->text.alpha);
            }
            fn_7100fc9d78(g_unk_717275c380,
                          reinterpret_cast<UnkStateKey*>(self->alternate ? &g_unk_71729f0278 : &g_unk_71729f0228),
                          self->owner);
            self->step = -1;
        }
        break;
    default:
        if (self->text.in_use) {
            fn_7100eb7470(&self->text, dt);
            fn_71011cfba8(self->label, self->text.alpha);
        }
        break;
    }
}
