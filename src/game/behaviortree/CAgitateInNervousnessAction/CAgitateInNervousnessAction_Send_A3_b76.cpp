// behaviortree::CAgitateInNervousnessAction (tools/tu_map.py unit 995), fn_7100674bf0: sends the owner's (+0x18)
// character class (+0x220), when there is one, a fixed hash with mode 1 (written out as src/game_s2/UnkSpitSend.h
// sends mode 0) and returns 7.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkAgitateSendAction_A3_b76 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
};

u32 fn_7100674bf0(UnkAgitateSendAction_A3_b76* self) {
    void* cls = self->owner->field_0x220;
    if (cls) {
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 1;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(cls, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &g_anim_time_ref_start,
                      &mask);
    }
    return 7;
}
