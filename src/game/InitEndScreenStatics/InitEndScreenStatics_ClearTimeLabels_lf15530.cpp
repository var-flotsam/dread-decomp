// Unit 2596: creates the clear time screen's seven labels from a table of positions, fonts, texts, anchors
// and colours; the first one shows the game mode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRewardsLabel.h"
#include "game/UnkTU2596.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

extern "C" int sprintf(char* buf, const char* fmt, ...);

struct UnkStruct_71011ebdb4;

struct UnkClearTimeLabelInfo_lf15530 {
    base::math::CVector2D position;              // 0x0
    const char* font;                            // 0x8
    const void* text_arg;                        // 0x10
    unk_gui::UnkText (*make_text)(const void*);  // 0x18
    s32 anchor;                                  // 0x20
    u8 pad_0x24[4];
    unk_gui::UnkColor color;  // 0x28
};
static_assert(sizeof(UnkClearTimeLabelInfo_lf15530) == 0x38, "layout");
__attribute__((visibility("hidden"))) extern const UnkClearTimeLabelInfo_lf15530 g_unk_7101caa880[7];

static inline UnkGuiLabel*& Label(int index) {
    return reinterpret_cast<UnkGuiLabel*&>(g_unk_71729dc270[index]);
}

void fn_7100f15530(u32 mode) {
    UnkGuiDisplayObject* root_object = g_unk_717271e8f8->root_object;
    for (int i = 0; i < 7; i++) {
        char name[0x80];
        sprintf(name, "Rewards_ClearTimeScreen_Label_%i", i);
        UnkGuiLabel*& slot = Label(i);
        {
            UnkGuiRoot* root = g_unk_717271e8f8;
            CStrId id(name, true);
            auto* label = static_cast<UnkGuiLabel*>(AllocateObject(0x340, 0xc));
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
            slot = label;
        }
        fn_71011d968c(root_object, slot);
        fn_71011cde44(slot, 2);
        fn_71011ed018(slot, 1);
        const UnkClearTimeLabelInfo_lf15530& info = g_unk_7101caa880[i];
        CLabel_SetFont(slot, CStrId(info.font, true));
        UnkGuiLabel* label = slot;
        if (i == 0) {
            fn_71011cdce8(label, true);
            switch (mode) {
            case 0: ShowText(slot, "#APP_GAMEMODE_NORMAL"); break;
            case 1: ShowText(slot, "#APP_GAMEMODE_HARD"); break;
            case 2: ShowText(slot, "#APP_GAMEMODE_EXPERT"); break;
            case 3: ShowText(slot, "#APP_GAMEMODE_EASY"); break;
            }
        } else {
            fn_71011ec468(label, info.make_text(info.text_arg), false);
        }
        fn_71011cdc30(slot, false);
        unk_gui::fn_71011cfc24(slot, info.color, 1);
        fn_71011d0088(slot, true);
        slot->field_0x2f8 = 3;
        fn_71011cd5a0(slot);
        switch (info.anchor) {
        case 2: {
            base::math::CVector2D position{info.position.x, info.position.y};
            position.x += slot->field_0x78.width * -0.5f;
            fn_71011cde64(slot, &position, 2, 0);
            break;
        }
        case 1: {
            base::math::CVector2D position{info.position.x, info.position.y};
            position.x += slot->field_0x78.width * -0.5f;
            fn_71011cde64(slot, &position, 3, 0);
            break;
        }
        default: {
            base::math::CVector2D position{info.position.x, info.position.y};
            position.x += slot->field_0x78.width * -0.5f;
            fn_71011cde64(slot, &position, 2, 0);
            break;
        }
        }
        fn_71011cd5a0(slot);
    }
}
