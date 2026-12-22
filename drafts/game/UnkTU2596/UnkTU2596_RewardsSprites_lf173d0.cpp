// Unit 2596: the rewards screen's set-up of its four "RewardsSprite_%i" sprites: each is created, named,
// textured, coloured, sized and placed from a table, and added to the menu. Names and layouts are
// placeholders.
#include <stdio.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU315.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

void fn_7100f15530(u32 kind);
void fn_7100f15e30(u32 kind);

struct UnkRewardEntry_b0242 {
    s32 field_0x0;
    s32 kind;  // 0x4
    u8 pad_0x8[0xc];
};

struct UnkRewardsMode_b0242 {
    u8 pad_0x0[0x50];
    s32 field_0x50;
    s32 field_0x54;
    s32 field_0x58;
    u32 state;  // 0x5c
    u32 field_0x60;
    u8 pad_0x64[4];
    const char* field_0x68[3];
    UnkGuiDisplayObject* field_0x80[4];
    u8 pad_0xa0[0x38];
    UnkRewardEntry_b0242 entries[120];  // 0xd8
    u32 count;  // 0xa38
    u8 pad_0xa3c[4];
    u32 field_0xa40;
    f32 timer;
    s32 field_0xa48;
    s32 field_0xa4c;
};

struct UnkRewardsSpriteInfo_lf173d0 {
    const char* image;  // 0x0
    u8 pad_0x8[0x4];
    base::math::CVector2D size;      // 0xc
    unk_gui::UnkColor color;         // 0x14
    base::math::CVector2D position;  // 0x24
    u8 pad_0x2c[0x4];
};
static_assert(sizeof(UnkRewardsSpriteInfo_lf173d0) == 0x30, "layout");
__attribute__((visibility("hidden"))) extern const UnkRewardsSpriteInfo_lf173d0 g_unk_7101cab098[4];

struct UnkRewardsSpriteView_lf173d0 {
    u8 pad_0x0[0x8c];
    f32 width;   // 0x8c
    f32 height;  // 0x90
    u8 pad_0x94[0x187 - 0x94];
    bool field_0x187;
    bool field_0x188;
};
static_assert(__builtin_offsetof(UnkRewardsSpriteView_lf173d0, field_0x188) == 0x188, "layout");

void fn_7100f173d0(UnkRewardsMode_b0242* self) {
    fn_71002191a4(g_unk_7101d47300, 4);
    UnkGuiRoot* root = g_unk_717271e8f8;
    UnkGuiDisplayObject* menu = root->menu;
    for (u64 i = 0; i < 4; i++) {
        char name[0x80];
        sprintf(name, "RewardsSprite_%i", static_cast<u32>(i));
        {
            CStrId id(name, true);
            auto* sprite = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
            fn_71011f890c(sprite);
            if (sprite) {
                sprite->vf_0x18();
                sprite->field_0x130 = id;
                auto* v = reinterpret_cast<UnkRewardsSpriteView_lf173d0*>(sprite);
                if (!v->field_0x187 &&
                    (v->field_0x188 || sprite->field_0x184 ||
                     (fn_71011cde14(sprite)->field_0x3c && (fn_71011ceac0(sprite) || fn_71011ceb34(sprite)))))
                    fn_71011b5598(root, sprite);
            }
            self->field_0x80[i] = sprite;
        }
        UnkGuiDisplayObject*& slot = self->field_0x80[i];
        fn_71011d968c(menu, slot);
        {
            UnkGuiDisplayObject* sprite = slot;
            CStrId image(g_unk_7101cab098[i].image, true);
            fn_71011f8bdc(sprite, image);
        }
        const UnkRewardsSpriteInfo_lf173d0& info = g_unk_7101cab098[i];
        fn_71011cde44(slot, 2);
        unk_gui::fn_71011cfc24(slot, info.color, 1);
        fn_71011cdc30(slot, i > 1);
        fn_71011cde64(slot, &info.position, 0, 0);
        fn_71011d0088(slot, false);
        fn_71011cf8d0(reinterpret_cast<UnkSprite_spr*>(slot), &info.size);
        fn_71011cd5a0(slot);
        switch (static_cast<u32>(i)) {
        case 1: {
            auto* v = reinterpret_cast<UnkRewardsSpriteView_lf173d0*>(slot);
            base::math::CVector2D position;
            position.x = info.position.x - v->width * 0.5f;
            position.y = info.position.y - v->height * 0.5f;
            fn_71011cde64(slot, &position, 0, 0);
            fn_71011cd5a0(slot);
            break;
        }
        case 2:
            fn_71011cec68(slot, 0.6f);
            fn_71011ce208(slot, 2.0f);
            break;
        }
    }
    fn_7100f15530(self->field_0x50);
    fn_7100f15e30(self->field_0x50);
}
