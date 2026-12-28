// Unit 1734 of tools/tu_map.py: a menu's reveal, one step per call. Step 0 brings in the title, steps 1 to 12 each
// light one button of the two button lists (six in each) and show its highlight, step 13 brings in the panel and
// step 14 the last two objects and the text.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AddButtonFromTemplateToList.h"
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
struct UnkGuiObjView_lb93f54 {
    u8 pad_0x0[0xa0];
    unk_gui::UnkColor color;  // 0xa0
};

struct UnkTextBlock_lb93f54 {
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
static_assert(__builtin_offsetof(UnkTextBlock_lb93f54, field_0xc8) == 0xc8, "UnkTextBlock_lb93f54 layout");
static_assert(__builtin_offsetof(UnkTextBlock_lb93f54, in_use) == 0xd5, "UnkTextBlock_lb93f54 layout");

UnkGuiDisplayObject* fn_71011d99ac(UnkGuiDisplayObject* container, u64 id);

// The id of a button's highlight child.
constexpr u64 kHighlightId = 0xd58e155e79ea2a89;

struct UnkGuiListNode_lb93f54 {
    UnkGuiDisplayObject* object;
    UnkGuiListNode_lb93f54* next;
};

struct UnkButtonList_lb93f54 {
    u8 pad_0x0[0x1d0];
    UnkGuiListNode_lb93f54* first;  // 0x1d0

    UnkGuiDisplayObject* At(u32 index) const {
        UnkGuiListNode_lb93f54* node = first;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node->object;
    }
};

struct UnkReveal_lb93f54 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30: what the sounds play for
    u8 pad_0x38[0x8];
    UnkGuiDisplayObject* frame;             // 0x40
    UnkGuiDisplayObject* title;             // 0x48
    UnkGuiDisplayObject* footer;            // 0x50
    UnkGuiObj* label;                       // 0x58
    UnkGuiDisplayObject* panel;             // 0x60
    UnkButtonList_lb93f54* second_buttons;  // 0x68
    UnkButtonList_lb93f54* first_buttons;   // 0x70
    u8 pad_0x78[0x8];
    bool alternate;  // 0x80
    u8 pad_0x81[0x3];
    s32 step;   // 0x84
    f32 timer;  // 0x88
    u8 pad_0x8c[0x4];
    UnkTextBlock_lb93f54 text;  // 0x90
};
static_assert(__builtin_offsetof(UnkReveal_lb93f54, text) == 0x90, "UnkReveal_lb93f54 layout");

// Copies a style into a text block; returns whether it changed the block's second number or font name.
static inline bool ApplyStyle(UnkTextBlock_lb93f54* block, const UnkTextStyle_lb94bec* style) {
    bool changed = style->params.field_0x4 != block->params.field_0x4 || CRntString_KeysDiffer(&style->font, &block->font);
    block->params = style->params;
    CRntString_Assign(&block->font, &style->font);
    block->field_0xc8 = style->field_0x78;
    return changed;
}

// Brings an object in: back to its own colour, fully shown, fading in.
static inline void BringIn(UnkGuiDisplayObject*& object) {
    fn_71011ce488(object, &reinterpret_cast<UnkGuiObjView_lb93f54*>(object)->color);
    fn_71011cec68(object, 1.0f);
    fn_71011ce208(object, 0.2f);
}

// Plays the step's sound and moves on to the next one.
static inline void FinishStep(UnkReveal_lb93f54* self) {
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0228), self->owner);
    self->step++;
}

static inline UnkGuiDisplayObject* AsButton(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), fn_71011be400()) ? object : nullptr;
}

void fn_7100b93f54(UnkReveal_lb93f54* self, f32 dt) {
    if (self->step == 0) {
        self->timer += dt;
        if (self->timer > 0.5f) {
            self->timer = -0.2f;
            BringIn(self->title);
            FinishStep(self);
        }
    } else if (self->step >= 1 && self->step <= 12) {
        self->timer += dt;
        if (self->timer > 0.2f) {
            self->timer -= 0.2f;
            UnkButtonList_lb93f54* first = self->first_buttons;
            UnkButtonList_lb93f54* second = self->second_buttons;
            UnkButtonList_lb93f54* list = self->step < 7 ? first : second;
            const u32 index = self->step < 7 ? self->step - 1 : self->step - 7;
            UnkGuiDisplayObject* button = AsButton(list->At(index));
            fn_71011cdce8(button, true);
            UnkGuiDisplayObject* highlight = fn_71011d99ac(button, kHighlightId);
            fn_71011cdc30(highlight, true);
            fn_71011ce208(highlight, 0.3f);
            FinishStep(self);
        }
    } else if (self->step == 13) {
        self->timer += dt;
        if (self->timer > 0.5f) {
            self->timer = 0.0f;
            BringIn(self->panel);
            FinishStep(self);
        }
    } else if (self->step == 14) {
        self->timer += dt;
        if (self->timer > 0.5f) {
            BringIn(self->frame);
            BringIn(self->footer);
            // The block is refreshed whether or not the style changed it.
            ApplyStyle(&self->text, &g_unk_7172769c08);
            if (self->text.in_use)
                unk_gui::fn_7100eb7358(&self->text, 0, 1);
            unk_gui::fn_7100eb7358(&self->text, 1, 0);
            fn_71011cfba8(self->label, self->text.alpha);
            const bool alternate = self->alternate;
            fn_7100fc9d78(g_unk_717275c380,
                          reinterpret_cast<UnkStateKey*>(alternate ? &g_unk_71729f0278 : &g_unk_71729f0228),
                          self->owner);
            self->step = -1;
        }
    } else if (self->text.in_use) {
        fn_7100eb7470(&self->text, dt);
        fn_71011cfba8(self->label, self->text.alpha);
    }
}
