// CSlidleSpawnPointComponent unit (tools/tu_map.py): toggles the owner's (+0x30) sub-object at +0x220
// between two tracks. The id it holds under the usual track kind (fn_7101177ae8 returns a pointer to it)
// picks the other hash; unless the sub-object is in a CCharClassSlidleOutSPAgitateTrack track
// (fn_710117b348), it is sent that hash with mode 2 (as UnkSpitSend, src/game_s2/UnkSpitSend.h, with the
// mode as a parameter).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkSlidleSendOwner_b56 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
};

struct UnkSlidleSend_b56 {
    u8 pad_0x0[0x30];
    UnkSlidleSendOwner_b56* owner;
};

// The hash of the track to switch to: the other one of the two.
static inline u64 OtherTrackHash_b56(u64 current) {
    return current == 0xcfae220bec701cde ? 0x880458e24797e3ea : 0xcfae220bec701cde;
}

void fn_7100a1d23c(UnkSlidleSend_b56* self) {
    UnkAnimationComponent* target = self->owner->field_0x220;
    if (target) {
        const u64 kind = 0xf4061ff25a2163d6;
        base::global::StringPoolEntry* id = fn_7101177ae8(target, kind)->data;
        u64 hash = OtherTrackHash_b56(id->Key());
        if (!fn_710117b348(target, fn_7100c4f408())) {
            base::reflection::UnkReflTypeIdArg mode;
            mode.id = 2;
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
        }
    }
}
