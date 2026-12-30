// CCentralUnitAIComponent's unit: after the base step, sends the owner's animation component two actions
// (one unless an animation already plays), switches the game manager's music id and fades music, then stops
// channel 7.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMask.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726c40e8 __attribute__((visibility("hidden")));

static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

struct UnkSelf_l403c5c {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

void fn_7100403c5c(UnkSelf_l403c5c* self) {
    fn_71003696d4(self);
    if (self->owner->field_0x220) {
        base::reflection::UnkReflTypeIdArg first_mode;
        base::reflection::UnkReflTypeIdArg first_mask;
        base::reflection::UnkReflTypeIdArg second_mode;
        base::reflection::UnkReflTypeIdArg second_mask;
        if (!fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                           GameManagerIdTable().field_0x1d78.data->Key(), false)) {
            UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
            u64 hash = GameManagerIdTable().field_0x1d78.data->Key();
            first_mode.id = 2;
            first_mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &first_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &first_mask);
        }
        UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        second_mode.id = 0;
        second_mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xf3925904d50f96b3, 0xcf7107181622cb23, &second_mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &second_mask);
    }
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x2238.data != g_unk_71726c40e8.data) {
        fn_7100df5cec(manager, &g_unk_71726c40e8);
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(MusicManager()), UnkMask(4),
                      UnkMaskOf<UnkMusicMaskTag>::All(), 0.2f);
    }
    fn_7100fdb9e0(static_cast<UnkMgr_0xf18*>(MusicManager()), 7, false, -1.0f, 0.0f);
}
