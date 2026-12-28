// Unit 2596: creates the rewards screen's four "RewardsSprite_%i" sprites from a table of images, sizes,
// colours and positions, adds them to the menu and then builds the screen's labels.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
#include "game/UnkTunableLabelView_b0266.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

extern "C" int sprintf(char* buf, const char* fmt, ...);
void fn_7100f15530(u32 mode);
void fn_7100f15e30(u32 mode);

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

struct UnkRewardSpriteInfo_lf173d0 {
    const char* image;  // 0x0
    u8 pad_0x8[0x4];
    base::math::CVector2D size;      // 0xc
    unk_gui::UnkColor color;         // 0x14
    base::math::CVector2D position;  // 0x24
    u8 pad_0x2c[0x4];
};
static_assert(sizeof(UnkRewardSpriteInfo_lf173d0) == 0x30, "layout");
__attribute__((visibility("hidden"))) extern const UnkRewardSpriteInfo_lf173d0 g_unk_7101cab098[4];

// The screen as this function fills it.
struct UnkRewardSprites_lf173d0 {
    u8 pad_0x0[0x80];
    UnkGuiSprite* sprites[4];  // 0x80

    UnkGuiSprite*& Sprite(int index) { return sprites[index]; }
};

void fn_7100f173d0(UnkRewardsMode_b0242* self) {
    auto* screen = reinterpret_cast<UnkRewardSprites_lf173d0*>(self);
    fn_71002191a4(g_unk_7101d47300, 4);
    UnkGuiRoot* root = g_unk_717271e8f8;
    UnkGuiDisplayObject* root_object = root->root_object;
    for (int i = 0; i < 4; i++) {
        char name[0x80];
        sprintf(name, "RewardsSprite_%i", i);
        {
            CStrId id(name, true);
            auto* sprite = static_cast<UnkGuiSprite*>(AllocateObject(0x1f0, 0xc));
            fn_71011f890c(sprite);
            if (sprite) {
                sprite->vf_0x18();
                auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(sprite);
                v->name = id;
                if (!v->field_0x187 &&
                    (v->field_0x188 || v->field_0x184 ||
                     (fn_71011cde14(sprite)->field_0x3c && (fn_71011ceac0(sprite) || fn_71011ceb34(sprite)))))
                    fn_71011b5598(root, sprite);
            }
            screen->Sprite(i) = sprite;
        }
        fn_71011d968c(root_object, screen->Sprite(i));
        const UnkRewardSpriteInfo_lf173d0& info = g_unk_7101cab098[i];
        fn_71011f8bdc(screen->Sprite(i), CStrId(info.image, true));
        fn_71011cde44(screen->Sprite(i), 2);
        unk_gui::fn_71011cfc24(screen->Sprite(i), info.color, 1);
        fn_71011cdc30(screen->Sprite(i), i > 1);
        fn_71011cde64(screen->Sprite(i), &info.position, 0, 0);
        fn_71011d0088(screen->Sprite(i), false);
        fn_71011cf8d0(screen->Sprite(i), &info.size);
        fn_71011cd5a0(screen->Sprite(i));
        switch (i) {
        case 1: {
            UnkGuiDisplayObject* sprite = screen->Sprite(i);
            const f32 x = info.position.x;
            const f32 y = info.position.y;
            const f32 half_width = sprite->field_0x78.width * 0.5f;
            const f32 half_height = sprite->field_0x78.height * 0.5f;
            const base::math::CVector2D position{x - half_width, y - half_height};
            fn_71011cde64(sprite, &position, 0, 0);
            fn_71011cd5a0(screen->Sprite(i));
            break;
        }
        case 2:
            fn_71011cec68(screen->Sprite(i), 0.6f);
            fn_71011ce208(screen->Sprite(i), 2.0f);
            break;
        }
    }
    fn_7100f15530(self->field_0x50);
    fn_7100f15e30(self->field_0x50);
}
