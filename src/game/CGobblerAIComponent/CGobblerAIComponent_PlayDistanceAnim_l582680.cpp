// CGobblerAIComponent (tools/tu_map.py): after the base AI handler, sends the owner's animation (+0x220 of the
// owner at +0x30) a mode-2 request whose descriptor depends on how far apart along x the owner and the other
// actor are (600 or more, 500 to 600, 400 to 500, closer).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

extern char g_unk_71726e5158[] __attribute__((visibility("hidden")));
extern char g_unk_71726e5168[] __attribute__((visibility("hidden")));
extern char g_unk_71726e5178[] __attribute__((visibility("hidden")));
extern char g_unk_71726e5188[] __attribute__((visibility("hidden")));

struct UnkGobblerAI_l582680 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

// The request's id: the game's id table's slot at +0xc80.
inline u64 RequestHash_l582680() {
    return static_cast<const StringPoolEntry*>(GameManagerIdTable().field_0xc80.data)->Key();
}

static inline void Send_l582680(void* animation, u64 hash, const void* desc, base::reflection::UnkReflTypeIdArg* mode,
                                base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 2;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, desc, mask);
}

void fn_7100582680(UnkGobblerAI_l582680* self, UnkActor* other) {
    fn_7100369d80(reinterpret_cast<UnkWarriorSend_b58*>(self), other);
    void* animation = self->owner->field_0x220;
    if (!animation)
        return;
    f32 distance = fabsf(self->owner->field_0x44 - other->field_0x44);
    // goto: the jumps skip the argument slots' declarations below, so they get no lifetime markers and each
    // send keeps slots of its own (frame 0x70), as in the original; an if/else chain or early returns with
    // the slots at function scope let the compiler share them (frame 0x40).
    if (distance >= 600.0f)
        goto far;
    // goto: as above.
    if (distance < 600.0f && distance >= 500.0f)
        goto mid;
    // goto: as above.
    goto rest;
    base::reflection::UnkReflTypeIdArg far_mode, far_mask;
    base::reflection::UnkReflTypeIdArg mid_mode, mid_mask;
    base::reflection::UnkReflTypeIdArg near_mode, near_mask;
    base::reflection::UnkReflTypeIdArg close_mode, close_mask;
far:
    Send_l582680(animation, RequestHash_l582680(), g_unk_71726e5158, &far_mode, &far_mask);
    return;
mid:
    Send_l582680(animation, RequestHash_l582680(), g_unk_71726e5168, &mid_mode, &mid_mask);
    return;
rest : {
    bool near = (distance < 500.0f) & (distance >= 400.0f);
    u64 hash = RequestHash_l582680();
    if (near)
        Send_l582680(animation, hash, g_unk_71726e5178, &near_mode, &near_mask);
    else
        Send_l582680(animation, hash, g_unk_71726e5188, &close_mode, &close_mask);
}
}
