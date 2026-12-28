// CChozoCommanderAIComponent unit: stops the owner's helpers, sends the owner's animation the id table's +0x1d78
// action (mode 2) on its own and again when the player has an animation, pokes the current camera controller and
// runs fn_7100232c68 on every sentence-sphere movement component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFXComponent.h"
#include "game/CWeaponMovement.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkPlayer.h"
#include "game/UnkSphereEntry.h"
#include "game/UnkSphereList.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkChozoStoppable_l452268 {
    void** vtable;

    void Stop() { reinterpret_cast<void (*)(UnkChozoStoppable_l452268*)>(vtable[0x178 / 8])(this); }
};

struct UnkChozoOwner_l452268 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x278 - 0x228];
    UnkChozoStoppable_l452268* field_0x278;
    void* field_0x280;
};

struct UnkChozoCommander_l452268 {
    u8 pad_0x0[0x30];
    UnkChozoOwner_l452268* owner;
};

struct UnkSphereComponent_l452268 {
    u8 pad_0x0[0x30];
    void* owner;
};

void fn_7100452268(UnkChozoCommander_l452268* self) {
    if (UnkChozoStoppable_l452268* stoppable = self->owner->field_0x278)
        stoppable->Stop();
    if (void* other = self->owner->field_0x280)
        fn_710115649c(other);

    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    if (void* animation = self->owner->animation) {
        u64 hash = GameManagerIdTable().field_0x1d78.data->Key();
        mode.id = 2;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_zero,
                                              &g_anim_time_ref_start, &mask);
    }

    base::reflection::UnkReflTypeIdArg playerMode;
    base::reflection::UnkReflTypeIdArg playerMask;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (player && player->field_0x220) {
        void* animation = self->owner->animation;
        u64 hash = GameManagerIdTable().field_0x1d78.data->Key();
        playerMode.id = 2;
        playerMask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &playerMode,
                                              &g_action_blend_time_zero, &g_anim_time_ref_start, &playerMask);
    }

    if (CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310)) {
        UnkCameraCtrl* ctrl = fn_71010e2080(holder);
        reinterpret_cast<void (*)(UnkCameraCtrl*)>(ctrl->vtable[0x88 / 8])(ctrl);
    }

    UnkSphereList* list = fn_7100ac73b0();
    for (UnkSphereEntry **it = list->data, **end = list->data + list->count; it != end; ++it) {
        UnkSphereEntry* entry = *it;
        if (!entry || !entry->object)
            continue;
        base::reflection::ReflectedObject* object = entry->object;
        if (fn_710009d50c(object->refl_GetDynamicClass(), fn_710045b404()))
            fn_7100232c68(reinterpret_cast<UnkSphereComponent_l452268*>(object)->owner);
    }
}
