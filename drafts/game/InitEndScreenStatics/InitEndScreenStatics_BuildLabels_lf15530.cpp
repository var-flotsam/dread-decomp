// Unit 2596 (InitEndScreenStatics): builds the clear-time screen's seven reward labels from a table (font,
// text, colour, position), the first one showing the game mode's name. Names and layouts are placeholders.
#include <stdio.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2596.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_71011ebdb4;

// The label as this screen reads it.
struct UnkClearTimeLabelView_lf15530 {
    u8 pad_0x0[0x8c];
    f32 width;  // 0x8c
    u8 pad_0x90[0xa0];
    CStrId name;  // 0x130
    u8 pad_0x138[0x4c];
    bool field_0x184;
    u8 pad_0x185[2];
    bool field_0x187;
    bool field_0x188;
    u8 pad_0x189[0x16f];
    u32 field_0x2f8;
};
static_assert(__builtin_offsetof(UnkClearTimeLabelView_lf15530, name) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkClearTimeLabelView_lf15530, field_0x2f8) == 0x2f8, "layout");

// One label's description.
struct UnkClearTimeLabelDef_lf15530 {
    f32 x;                                       // 0x0
    f32 y;                                       // 0x4
    const char* font;                            // 0x8
    const void* text_arg;                        // 0x10
    unk_gui::UnkText (*make_text)(const void*);  // 0x18
    u32 align;                                   // 0x20
    u8 pad_0x24[4];
    unk_gui::UnkColor color;  // 0x28
};
static_assert(sizeof(UnkClearTimeLabelDef_lf15530) == 0x38, "layout");

__attribute__((visibility("hidden"))) extern const UnkClearTimeLabelDef_lf15530 g_unk_7101caa880[7];

static inline UnkClearTimeLabelView_lf15530* View(void* label) {
    return static_cast<UnkClearTimeLabelView_lf15530*>(label);
}

static inline UnkGuiDisplayObject* Label(int index) {
    return static_cast<UnkGuiDisplayObject*>(g_unk_71729dc270[index]);
}

void fn_7100f15530(u32 mode) {
    UnkGuiDisplayObject* menu = g_unk_717271e8f8->menu;
    for (int i = 0; i < 7; i++) {
        char name[128];
        sprintf(name, "Rewards_ClearTimeScreen_Label_%i", i);
        UnkGuiDisplayObject*& slot = reinterpret_cast<UnkGuiDisplayObject*&>(g_unk_71729dc270[i]);
        {
            UnkGuiRoot* root = g_unk_717271e8f8;
            CStrId id(name, true);
            auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label) {
                label->vf_0x18();
                auto* v = View(label);
                v->name = id;
                if (!v->field_0x187 &&
                    (v->field_0x188 || v->field_0x184 ||
                     (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
                    fn_71011b5598(root, label);
            }
            slot = label;
        }
        fn_71011d968c(menu, slot);
        fn_71011cde44(Label(i), 2);
        fn_71011ed018(slot, 1);
        const UnkClearTimeLabelDef_lf15530& def = g_unk_7101caa880[i];
        {
            UnkGuiDisplayObject* label = slot;
            CStrId font(def.font, true);
            CLabel_SetFont(label, font);
        }
        if (i == 0) {
            fn_71011cdce8(slot, true);
            switch (mode) {
            case 0: {
                UnkGuiDisplayObject* label = slot;
                CStrId text("#APP_GAMEMODE_NORMAL", true);
                fn_71011ecfbc(label, reinterpret_cast<const char32_t*>(&text));
                break;
            }
            case 1: {
                UnkGuiDisplayObject* label = slot;
                CStrId text("#APP_GAMEMODE_HARD", true);
                fn_71011ecfbc(label, reinterpret_cast<const char32_t*>(&text));
                break;
            }
            case 2: {
                UnkGuiDisplayObject* label = slot;
                CStrId text("#APP_GAMEMODE_EXPERT", true);
                fn_71011ecfbc(label, reinterpret_cast<const char32_t*>(&text));
                break;
            }
            case 3: {
                UnkGuiDisplayObject* label = slot;
                CStrId text("#APP_GAMEMODE_EASY", true);
                fn_71011ecfbc(label, reinterpret_cast<const char32_t*>(&text));
                break;
            }
            }
        } else {
            UnkGuiDisplayObject* label = slot;
            unk_gui::UnkText text = def.make_text(def.text_arg);
            fn_71011ec468(label, text, false);
        }
        fn_71011cdc30(Label(i), false);
        unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(Label(i)), def.color, 1);
        fn_71011d0088(Label(i), true);
        View(slot)->field_0x2f8 = 3;
        fn_71011cd5a0(Label(i));
        if (def.align == 1) {
            base::math::CVector2D pos;
            pos.y = def.y;
            pos.x = def.x + View(Label(i))->width * -0.5f;
            fn_71011cde64(Label(i), &pos, 3, 0);
        } else if (def.align == 2) {
            base::math::CVector2D pos;
            pos.y = def.y;
            pos.x = def.x + View(Label(i))->width * -0.5f;
            fn_71011cde64(Label(i), &pos, 2, 0);
        } else {
            base::math::CVector2D pos;
            pos.y = def.y;
            pos.x = def.x - View(Label(i))->width * 0.5f;
            fn_71011cde64(Label(i), &pos, 2, 0);
        }
        fn_71011cd5a0(Label(i));
    }
}
