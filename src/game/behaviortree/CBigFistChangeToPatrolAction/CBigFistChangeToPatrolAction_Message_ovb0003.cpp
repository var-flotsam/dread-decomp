// CBigFistChangeToPatrolAction's unit: a message handler that raises the flag at +0x60 when the message
// (kind 1) carries the expected id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBigFistAction.h"
#include "game/UnkBigFistMsg.h"
#include "game/UnkBigFistMsgData.h"
#include "game/UnkBigFistMsgInfo.h"
#include "game/behaviortree/CBigFistChangeToPatrolAction.h"
#include "types.h"

bool fn_71003e4834(UnkBigFistAction* self, const UnkBigFistMsg* msg) {
    if (msg->kind == 1 && msg->data->field_0x10->field_0x38 == g_unk_71726c0ca0)
        self->field_0x60 = true;
    return true;
}
