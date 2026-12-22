// UnkTU2596: builds the stats screen's 25 labels from a table of positions, fonts, texts, anchors and
// colours; the third one shows the game mode. Names and layouts are placeholders.
#include <cstdio>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2596.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_71011ebdb4;

// The label's text, with its destructor.
struct UnkStatsText_lf15e30 : UnkGuiText {
    ~UnkStatsText_lf15e30() { fn_7100066e44(this); }
};

// One label's row.
struct UnkStatsLabelRow_lf15e30 {
    base::math::CVector2D position;                     // 0x0
    const char* font;                                   // 0x8
    const char* key;                                    // 0x10
    UnkStatsText_lf15e30 (*make_text)(const char* key);  // 0x18
    s32 anchor;                                         // 0x20
    u8 pad_0x24[4];
    unk_gui::UnkColor color;                            // 0x28
};
static_assert(sizeof(UnkStatsLabelRow_lf15e30) == 0x38, "layout");

struct UnkStatsLabelView_lf15e30 {
    u8 pad_0x0[0x8c];
    f32 width;  // 0x8c
    u8 pad_0x90[0x2f8 - 0x90];
    u32 field_0x2f8;
};
static_assert(__builtin_offsetof(UnkStatsLabelView_lf15e30, field_0x2f8) == 0x2f8, "layout");

extern UnkStatsLabelRow_lf15e30 g_unk_7101caaa08[25];

static inline UnkGuiDisplayObject*& Label(u64 i) {
    return reinterpret_cast<UnkGuiDisplayObject*&>(g_unk_71729dc2a8[i]);
}

static inline void ShowMode(UnkGuiDisplayObject* label, const char* name) {
    CStrId text(name, true);
    fn_71011ecfbc(label, reinterpret_cast<const char32_t*>(&text));
}

void fn_7100f15e30(u32 mode) {
    UnkGuiDisplayObject* menu = reinterpret_cast<UnkGuiDisplayObject*>(g_unk_717271e8f8->menu);
    u64 i = 0;
    for (const UnkStatsLabelRow_lf15e30& row : g_unk_7101caaa08) {
        char name[0x88];
        sprintf(name, "Rewards_StatsScreen_Label_%i", static_cast<s32>(i));
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id(name, true);
            auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label) {
                label->vf_0x18();
                auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(label);
                v->name = id;
                if (!v->field_0x187 &&
                    (v->field_0x188 || v->field_0x184 ||
                     (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
                    fn_71011b5598(root, label);
            }
            Label(i) = label;
        }
        UnkGuiDisplayObject*& label = Label(i);
        fn_71011d968c(menu, Label(i));
        fn_71011cde44(label, 2);
        fn_71011ed018(Label(i), 1);
        CLabel_SetFont(Label(i), CStrId(row.font, true));
        if (i == 2) {
            fn_71011cdce8(Label(i), true);
            switch (mode) {
            case 0: ShowMode(Label(i), "#APP_GAMEMODE_NORMAL"); break;
            case 1: ShowMode(Label(i), "#APP_GAMEMODE_HARD"); break;
            case 2: ShowMode(Label(i), "#APP_GAMEMODE_EXPERT"); break;
            case 3: ShowMode(Label(i), "#APP_GAMEMODE_EASY"); break;
            default: break;
            }
        } else {
            fn_71011ec468(Label(i), row.make_text(row.key), false);
        }
        fn_71011cdc30(label, false);
        unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(label), row.color, 1);
        fn_71011d0088(label, true);
        reinterpret_cast<UnkStatsLabelView_lf15e30*>(Label(i))->field_0x2f8 = 3;
        fn_71011cd5a0(label);
        base::math::CVector2D position = row.position;
        if (row.anchor == 1) {
            fn_71011cde64(label, &position, 3, 0);
        } else if (row.anchor == 2) {
            position = base::math::CVector2D{
                position.x + reinterpret_cast<UnkStatsLabelView_lf15e30*>(label)->width * -0.5f, position.y};
            fn_71011cde64(label, &position, 2, 0);
        } else {
            fn_71011cde64(label, &position, 2, 0);
        }
        fn_71011cd5a0(label);
        ++i;
    }
}
