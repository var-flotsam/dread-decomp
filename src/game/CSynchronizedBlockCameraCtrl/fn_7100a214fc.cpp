// CSynchronizedBlockCameraCtrl's unit (tools/tu_map.py unit 1536): yes when the controller is off (+0x10
// clear) or held (+0x2e8); otherwise, with a player, yes when the player faces against the direction at
// +0x31c and stands on the far side of the line at +0x314.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkXformNode.h"
#include "types.h"

// The parameter type CMeleeCameraCtrl's caller declares (src/game/CMeleeCameraCtrl).
struct UnkMeleeCameraCtrl_ovb0088;

struct UnkSyncBlockCameraCtrl_la214fc {
    u8 pad_0x0[0x10];
    bool active;  // 0x10
    u8 pad_0x11[0x2d7];
    bool held;  // 0x2e8
    u8 pad_0x2e9[0x2b];
    f32 line_x;  // 0x314
    u8 pad_0x318[0x4];
    f32 direction;  // 0x31c
};
static_assert(__builtin_offsetof(UnkSyncBlockCameraCtrl_la214fc, held) == 0x2e8, "layout");
static_assert(__builtin_offsetof(UnkSyncBlockCameraCtrl_la214fc, direction) == 0x31c, "layout");

struct UnkSyncBlockPlayer_la214fc {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

bool fn_7100a214fc(UnkMeleeCameraCtrl_ovb0088* ctrl) {
    auto* self = reinterpret_cast<UnkSyncBlockCameraCtrl_la214fc*>(ctrl);
    if (!self->active || self->held)
        return true;
    auto* player = reinterpret_cast<UnkSyncBlockPlayer_la214fc*>(fn_7100dec788(g_unk_7101d47310));
    bool behind = false;
    if (player) {
        // The player faces against the controller's direction from the far side of its line.
        if (self->direction > 0.0f && 0.0f > player->xform.GetAngle().y &&
            self->line_x > player->xform.GetTranslation().x)
            behind = true;
        else if (self->direction < 0.0f && player->xform.GetAngle().y > 0.0f &&
                 self->line_x < player->xform.GetTranslation().x)
            behind = true;
    }
    return behind;
}
