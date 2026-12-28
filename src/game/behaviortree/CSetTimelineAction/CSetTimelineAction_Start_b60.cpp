// behaviortree::CSetTimelineAction (tools/tu_map.py): the node's start. After the base routine
// (fn_7100394bd0), when the id name (+0x30) is set and the owner (+0x18) has a timeline (+0x2e8), sets the
// name's hash (+0x30 of its data) to the mask of all timeline layers when the flag at +0x38 is set, else
// removes it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;

struct UnkSelf;
struct UnkStruct_0x68;

struct UnkSetTimelineAction_b60a2 {
    u8 pad_0x0[0x18];
    UnkActor* owner;
    u8 pad_0x20[0x10];
    CStrId name;
    bool enable;
};

void CSetTimelineAction_SetOrClearTimelineOnOwner(UnkSetTimelineAction_b60a2* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    if (self->name.data == &g_string_pool->empty || !self->owner)
        return;
    auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
    if (!timeline)
        return;
    if (!self->enable)
        goto remove;
    base::reflection::UnkReflTypeIdArg mask;  // a goto jumps over it: its own slot
    {
        u64 id = self->name.data->Key();
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &id, &mask.id, false, -1.0f);
        return;
    }
remove:
    u64 id = self->name.data->Key();
    fn_7100a2b7b8(timeline, &id);
}
