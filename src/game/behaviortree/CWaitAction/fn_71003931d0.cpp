// Constructor of a node: runs its base constructor, sets the vtable and a float, names three string
// ids with the empty string and clears 11 bytes at +0x48.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CWaitAction.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_3931d0 : UnkBehaviorTreeNodeBase {
    f32 fTime;
    CStrId field_0x30;
    CStrId field_0x38;
    CStrId field_0x40;
    f32 wait_time;
    f32 elapsed_time;
    bool bWaitTick;
    bool wait_tick_pending;
    bool bShouldHaveLOS;
};

void fn_71003931d0(UnkNode_3931d0* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a26cb0 + 2;
    self->fTime = 1.0f;
    new (&self->field_0x30) CStrId("", true);
    new (&self->field_0x38) CStrId("", true);
    new (&self->field_0x40) CStrId("", true);
    self->wait_time = 0.0f;
    self->elapsed_time = 0.0f;
    self->bWaitTick = false;
    self->wait_tick_pending = false;
    self->bShouldHaveLOS = false;
}
