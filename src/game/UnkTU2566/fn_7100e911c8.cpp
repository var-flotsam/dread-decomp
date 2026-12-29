// Unit UnkTU2566 (tunable minimap manager): while the camera controller is active, passes the square
// around the camera's centre (the owner's margin to each side) and the current map's bounds to
// fn_7100e796c4; the square is empty while the player is grabbed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CGrabComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMmOwner_b0199.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2565.h"
#include "game/UnkTU2566.h"
#include "reflected/CCameraCtrl.h"

#include "types.h"

void fn_7100e911c8(UnkMmOwner_b0199* self) {
    UnkGameManagerCameraEntity* target = fn_7100decab0(g_unk_7101d47310);
    if (!target || !target->field_0x248)
        return;
    UnkCameraCtrl* cam = fn_71010e2080(target->field_0x248);
    if (!cam || !reinterpret_cast<CCameraCtrl*>(cam)->possessed)
        return;
    if (!reinterpret_cast<bool (*)(UnkCameraCtrl*)>(cam->vtable[0x110 / 8])(cam))
        return;
    f32 x = self->cam[0];
    f32 margin = self->margin;
    f32 y = self->cam[1];
    UnkMinimapRect box(x - margin, y - margin, x + margin, y + margin);
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (player) {
        void* grab = player->field_0x260;
        if (grab && fn_710113d83c(grab))
            box = UnkMinimapRect(0.0f, 0.0f, 0.0f, 0.0f);
    }
    UnkMinimapRect bounds = fn_7100e94e10();
    fn_7100e796c4(((UnkMinimapManager_e9336c*)self)->field_0x118, (const UnkBox_e9bf60*)&box,
                  (const UnkBox_e9bf60*)&bounds);
}
