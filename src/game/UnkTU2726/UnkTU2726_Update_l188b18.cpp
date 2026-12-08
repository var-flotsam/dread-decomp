// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's per-frame update, which keeps the
// game ticking while the menu opens and sets the player's highlight parameter for the renderer.
// Names and layouts are placeholders.
#include "game/CAbilityEnergyWave.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "types.h"

struct UnkIngameMenu_l188b18;

bool fn_71011b3838(UnkGuiRoot* root);
void fn_7100dec69c(UnkGameManager* self, f32 value, bool flag);
void fn_7100dad940(char* self, float delta);
void fn_7101188c2c(UnkIngameMenu_l188b18* self, f32 dt);

struct UnkDropCameraVec3 {
    u32 x;
    u32 y;
    u32 z;
};

struct UnkIngameMenu_l188b18 {
    u8 pad_0x0[0x50];
    bool field_0x50;
    u8 pad_0x51[0x20f];
    s32 field_0x260;
};

struct UnkPlayer_l188b18 {
    u8 pad_0x0[0x210];
    void* field_0x210;
};

// A position and a size, as the render parameter takes them.
struct UnkRenderParam_l188b18 {
    UnkDropCameraVec3 pos;
    f32 size;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7101188b18(UnkIngameMenu_l188b18* self, f32 dt) {
    if (!self->field_0x50 && !fn_71011b3838(g_unk_717271e8f8)) {
        if (self->field_0x260 <= 1) {
            if (!fn_7101196fd8(g_unk_7101d47330)) {
                fn_7100dec69c(g_unk_7101d47310, dt, true);
                fn_7100dad940(reinterpret_cast<char*>(g_unk_71726af0a8), dt);
            }
        }
        if (self->field_0x260 != 0)
            fn_7101188c2c(self, dt);
    }
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (player) {
        void* sub = reinterpret_cast<UnkPlayer_l188b18*>(player)->field_0x210;
        UnkRenderParam_l188b18 param;
        param.pos = *fn_7100d7c9f4(player);
        param.size = sub ? 50.0f : 70.0f;
        fn_7100219294(g_unk_7101d47300, 0x3341e9b921761ed5, reinterpret_cast<const f32*>(&param), 0);
    }
}
