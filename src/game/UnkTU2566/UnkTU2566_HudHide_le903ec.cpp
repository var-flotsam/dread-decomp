// CMinimapManager unit (2566): sets the minimap's target fade value (0 while the HUD or minimap is hidden by
// the player's track, an action state or a game manager target, else 1) and moves the current value toward it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClassHideHUDTrack.h"
#include "types.h"


struct UnkActionState_e903ec {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};

struct UnkActionOwner_e903ec {
    u8 pad_0x0[0x50];
    UnkActionState_e903ec* field_0x50;
};

struct UnkHidePlayer_e903ec {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
    u8 pad_0x228[0x88];
    UnkActionOwner_e903ec* field_0x2b0;
};

struct UnkMinimapManager_e903ec {
    u8 pad_0x0[0xcc];
    u8 field_0xcc;
    u8 pad_0xcd[0xd641bc - 0xcd];
    f32 field_0xd641bc;
    f32 field_0xd641c0;
};

void fn_7100e903ec(UnkMinimapManager_e903ec* self, f32 dt) {
    bool hidden = false;
    if (UnkHidePlayer_e903ec* player = reinterpret_cast<UnkHidePlayer_e903ec*>(fn_7100dec788(g_unk_7101d47310))) {
        if (UnkAnimationComponent* anim = player->field_0x220) {
            UnkTrackQuery query = {CCharClassHideHUDTrack::refl_GetClass(), nullptr, -1.0f};
            if (fn_710117b08c(anim, &query)) {
                CCharClassHideHUDTrack* track = static_cast<CCharClassHideHUDTrack*>(query.result);
                hidden = track->bMiniMap ? true : track->bHUD;
            }
        }
        if (UnkActionOwner_e903ec* owner = player->field_0x2b0) {
            bool acting = false;
            if (owner->field_0x50)
                acting = owner->field_0x50->field_0x10 == 2;
            hidden = acting | hidden;
        }
    }
    if (UnkGameManagerCameraEntity* target = fn_7100decab0(g_unk_7101d47310))
        hidden |= fn_71010e5cfc(target->field_0x248);
    f32 goal = hidden ? 0.0f : 1.0f;
    self->field_0xd641bc = goal;
    if (self->field_0xcc) {
        f32 cur = self->field_0xd641c0;
        f32 step = dt * 4.0f;
        if (cur <= goal) {
            cur = step + cur;
            self->field_0xd641c0 = cur;
            if (cur > goal)
                self->field_0xd641c0 = goal;
        } else {
            cur = cur - step;
            self->field_0xd641c0 = cur;
            if (cur < goal)
                self->field_0xd641c0 = goal;
        }
    }
}
