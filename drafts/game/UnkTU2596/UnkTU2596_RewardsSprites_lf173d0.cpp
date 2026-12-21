// Unit 2596: the rewards screen's set-up of its four "RewardsSprite_%i" sprites: each is created, named,
// textured, coloured, sized and placed from a table, and added to the root's container. Names and layouts
// are placeholders.
#include <stdio.h>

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

void fn_7100f15530(u32 mode);
void fn_7100f15e30(u32 mode);

struct UnkRewardsSpriteInfo_lf173d0 {
    const char* image;  // 0x0
    u8 pad_0x8[0x4];
    base::math::CVector2D size;       // 0xc
    f32 color[4];                     // 0x14
    base::math::CVector2D position;   // 0x24
    u8 pad_0x2c[0x4];
};
static_assert(sizeof(UnkRewardsSpriteInfo_lf173d0) == 0x30, "layout");
__attribute__((visibility("hidden"))) extern UnkRewardsSpriteInfo_lf173d0 g_unk_7101cab098[4];

struct UnkRewardsSpriteView_lf173d0 {
    u8 pad_0x0[0x8c];
    f32 width;   // 0x8c
    f32 height;  // 0x90
    u8 pad_0x94[0x130 - 0x94];
    CStrId name;  // 0x130
    u8 pad_0x138[0x4c];
    bool field_0x184;
    u8 pad_0x185[2];
    bool field_0x187;
    bool field_0x188;
};
static_assert(__builtin_offsetof(UnkRewardsSpriteView_lf173d0, field_0x188) == 0x188, "layout");

struct UnkRewardsScreen_lf173d0 {
    u8 pad_0x0[0x50];
    u32 mode;  // 0x50
    u8 pad_0x54[0x2c];
    UnkGuiDisplayObject* sprites[4];  // 0x80
};

void fn_7100f173d0(UnkRewardsScreen_lf173d0* self) {
    fn_71002191a4(g_unk_7101d47300, 4);
    UnkGuiRoot* root = g_unk_717271e8f8;
    UnkGuiDisplayObject* container = reinterpret_cast<UnkGuiDisplayObject*>(root->menu);
    for (u32 i = 0; i < 4; i++) {
        char name[0x80];
        sprintf(name, "RewardsSprite_%i", i);
        {
            CStrId id(name, true);
            auto* sprite = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
            fn_71011f890c(sprite);
            if (sprite) {
                sprite->vf_0x18();
                auto* v = reinterpret_cast<UnkRewardsSpriteView_lf173d0*>(sprite);
                v->name = id;
                if (!v->field_0x187 &&
                    (v->field_0x188 || v->field_0x184 ||
                     (fn_71011cde14(sprite)->field_0x3c && (fn_71011ceac0(sprite) || fn_71011ceb34(sprite)))))
                    fn_71011b5598(root, sprite);
            }
            self->sprites[i] = sprite;
        }
        UnkGuiDisplayObject** slot = &self->sprites[i];
        fn_71011d968c(container, *slot);
        const UnkRewardsSpriteInfo_lf173d0* info = &g_unk_7101cab098[i];
        {
            UnkGuiDisplayObject* sprite = *slot;
            CStrId image(info->image, true);
            fn_71011f8bdc(sprite, image);
        }
        fn_71011cde44(*slot, 2);
        unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(*slot), reinterpret_cast<const unk_gui::UnkColor&>(info->color), 1);
        fn_71011cdc30(*slot, i > 1);
        fn_71011cde64(*slot, &info->position, 0, 0);
        fn_71011d0088(*slot, false);
        fn_71011cf8d0(reinterpret_cast<UnkSprite_spr*>(*slot), &info->size);
        fn_71011cd5a0(*slot);
        if (i == 2) {
            fn_71011cec68(*slot, 0.6f);
            fn_71011ce208(*slot, 2.0f);
        } else if (i == 1) {
            auto* v = reinterpret_cast<UnkRewardsSpriteView_lf173d0*>(*slot);
            base::math::CVector2D pos;
            pos.x = info->position.x - v->width * 0.5f;
            pos.y = info->position.y - v->height * 0.5f;
            fn_71011cde64(*slot, &pos, 0, 0);
            fn_71011cd5a0(*slot);
        }
    }
    fn_7100f15530(self->mode);
    fn_7100f15e30(self->mode);
}
