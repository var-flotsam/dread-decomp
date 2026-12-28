// UnkTU1376 (the door unit; CDoorLifeComponent is a hint): when an armed door is idle and the player is at
// least the configured distance away (in x and y), sends the door's animation the id table's slot 0xb08 and
// moves the door's state machine to state 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../game_s2/UnkSpitSend.h"
#include "../CSensorDoorComponent/UnkDoorStateMachine_b58.h"
#include "base/math/CVector.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkDoorOwner_l8d2d1c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkDoorConfig_l8d2d1c {
    u8 pad_0x0[0x11c];
    bool field_0x11c;
    u8 pad_0x11d[0x124 - 0x11d];
    f32 distance;  // 0x124
    bool field_0x128;
};

// The player as read here: the translation column of its world matrix.
struct UnkDoorPlayer_l8d2d1c {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38

    CVector3D Position() const {
        CVector3D result = {transform[0][3], transform[1][3], transform[2][3]};
        return result;
    }
};

struct UnkDoor_l8d2d1c {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d2d1c* owner;  // 0x30
    u8 pad_0x38[0x418 - 0x38];
    bool field_0x418;
    u8 pad_0x419[0x41c - 0x419];
    bool field_0x41c;
    u8 pad_0x41d[0x420 - 0x41d];
    UnkDoorStateMachine_b58 state_machine;  // 0x420
    u8 pad_0x4d0[0x698 - 0x4d0];
    CVector3D position;  // 0x698
    u8 pad_0x6a4[0x9f8 - 0x6a4];
    UnkDoorConfig_l8d2d1c* config;  // 0x9f8
    u8 pad_0xa00[0xaf8 - 0xa00];
    u8 timer[0x8];  // 0xaf8
};

void fn_71008d2d1c(UnkDoor_l8d2d1c* self) {
    if (!self->field_0x41c)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation || self->field_0x418)
        return;
    if (fn_710117ae38(animation, GameManagerIdTable().field_0xb10.data->Key(), false))
        return;
    if (fn_710117ae38(animation, GameManagerIdTable().field_0xb08.data->Key(), false))
        return;
    UnkDoorConfig_l8d2d1c* config = self->config;
    if (!config->field_0x11c || config->field_0x128)
        return;
    if (fn_710002fb70(self->timer))
        return;
    UnkDoorPlayer_l8d2d1c* player = reinterpret_cast<UnkDoorPlayer_l8d2d1c*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;

    CVector2D door;
    fn_710007b430(&door, &self->position);
    CVector2D other;
    CVector3D at = player->Position();
    fn_710007b430(&other, &at);
    f32 dx = door.x - other.x;
    f32 dy = door.y - other.y;
    if (!(sqrtf(dx * dx + dy * dy) >= self->config->distance))
        return;

    u64 hash = GameManagerIdTable().field_0xb08.data->Key();
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);
    RequestState_b58(&self->state_machine, 2);
}
