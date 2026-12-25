// Caches a newly added component in the slot for its class (one slot per component class, from
// CLifeComponent at +0x1b8 to CEmmyValveComponent at +0x300), when the component's owner id is
// that class's kind id. Class names come from the getters' reflection names; layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ComponentKinds.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkComponentOwner_d78a30 {
    u64 field_0x0;
    CStrId id;
};

struct UnkComponent_d78a30 : ReflectedObject {
    u64 field_0x8;
    UnkComponentOwner_d78a30* owner;
};

// Compares by data pointer (both ids are read after both are found).
inline bool SameId(const CStrId& a, const CStrId& b) {
    return a.data == b.data;
}

template <const CStrId& (*Kind)(), const CClass* (*GetClass)()>
inline void CacheAs(UnkComponent_d78a30*& slot, UnkComponent_d78a30* comp) {
    if (SameId(Kind(), comp->owner->id))
        slot = fn_710009d50c(comp->refl_GetDynamicClass(), GetClass()) ? comp : nullptr;
}

struct UnkComponentCache {
    u8 unk_0x0[0x1b8];
    UnkComponent_d78a30* lifeComponent;
    UnkComponent_d78a30* playerLifeComponent;
    UnkComponent_d78a30* characterLifeComponent;
    UnkComponent_d78a30* enemyLifeComponent;
    UnkComponent_d78a30* inputComponent;
    UnkComponent_d78a30* scriptComponent;
    UnkComponent_d78a30* triggerComponent;
    UnkComponent_d78a30* movementComponent;
    UnkComponent_d78a30* characterMovement;
    UnkComponent_d78a30* playerMovement;
    UnkComponent_d78a30* samusMovement;
    UnkComponent_d78a30* morphBallMovement;
    UnkComponent_d78a30* enemyMovement;
    UnkComponent_d78a30* animationComponent;
    UnkComponent_d78a30* modelUpdaterComponent;
    UnkComponent_d78a30* billboardComponent;
    UnkComponent_d78a30* interpolationComponent;
    UnkComponent_d78a30* aIComponent;
    UnkComponent_d78a30* cameraComponent;
    UnkComponent_d78a30* positionalSoundComponent;
    UnkComponent_d78a30* attackComponent;
    UnkComponent_d78a30* grabComponent;
    UnkComponent_d78a30* factionComponent;
    UnkComponent_d78a30* inventoryComponent;
    UnkComponent_d78a30* aIAttackComponent;
    UnkComponent_d78a30* fXComponent;
    UnkComponent_d78a30* materialFXComponent;
    UnkComponent_d78a30* targetComponent;
    UnkComponent_d78a30* aINavigationComponent;
    UnkComponent_d78a30* collisionComponent;
    UnkComponent_d78a30* gunComponent;
    UnkComponent_d78a30* aimComponent;
    UnkComponent_d78a30* audioComponent;
    UnkComponent_d78a30* rumbleComponent;
    UnkComponent_d78a30* frozenComponent;
    UnkComponent_d78a30* shotComponent;
    UnkComponent_d78a30* sceneModelAnimationComponent;
    UnkComponent_d78a30* abilityComponent;
    UnkComponent_d78a30* timelineComponent;
    UnkComponent_d78a30* movablePlatformComponent;
    UnkComponent_d78a30* meleeComponent;
    UnkComponent_d78a30* emmyValveComponent;
};

void fn_7100d78a30(UnkComponentCache* self, UnkComponent_d78a30* comp) {
    if (!comp)
        return;
    CacheAs<Kind_LIFE, fn_710115ddb8>(self->lifeComponent, comp);
    CacheAs<Kind_LIFE, fn_7101161bb4>(self->playerLifeComponent, comp);
    CacheAs<Kind_LIFE, fn_7101158414>(self->characterLifeComponent, comp);
    CacheAs<Kind_LIFE, fn_71011593e4>(self->enemyLifeComponent, comp);
    CacheAs<Kind_INPUT, fn_7100870440>(self->inputComponent, comp);
    CacheAs<Kind_SCRIPT, fn_7101139a60>(self->scriptComponent, comp);
    CacheAs<Kind_TRIGGER, fn_7100a5bab0>(self->triggerComponent, comp);
    CacheAs<Kind_MOVEMENT, fn_71010d02f4>(self->movementComponent, comp);
    CacheAs<Kind_MOVEMENT, fn_7100975b3c>(self->characterMovement, comp);
    CacheAs<Kind_MOVEMENT, fn_71010d68bc>(self->playerMovement, comp);
    CacheAs<Kind_MOVEMENT, fn_71009dda1c>(self->samusMovement, comp);
    CacheAs<Kind_MOVEMENT, fn_710093b204>(self->morphBallMovement, comp);
    CacheAs<Kind_MOVEMENT, fn_71010c74e0>(self->enemyMovement, comp);
    CacheAs<Kind_ANIMATION, fn_7101174bd4>(self->animationComponent, comp);
    CacheAs<Kind_MODELUPDATER, fn_710116f89c>(self->modelUpdaterComponent, comp);
    CacheAs<Kind_BILLBOARD, fn_7100726a04>(self->billboardComponent, comp);
    CacheAs<Kind_INTERPOLATION, fn_710116d338>(self->interpolationComponent, comp);
    CacheAs<Kind_AI, fn_71010f6b50>(self->aIComponent, comp);
    CacheAs<Kind_CAMERA, fn_71010df7a0>(self->cameraComponent, comp);
    CacheAs<Kind_POSITIONALSOUND, fn_7101149ee0>(self->positionalSoundComponent, comp);
    CacheAs<Kind_ATTACK, fn_7101135a64>(self->attackComponent, comp);
    CacheAs<Kind_GRAB, fn_710113a334>(self->grabComponent, comp);
    CacheAs<Kind_FACTION, fn_7101138934>(self->factionComponent, comp);
    CacheAs<Kind_INVENTORY, fn_71011408c4>(self->inventoryComponent, comp);
    CacheAs<Kind_ATTACK, fn_71011336b4>(self->aIAttackComponent, comp);
    CacheAs<Kind_FX, fn_710114d608>(self->fXComponent, comp);
    CacheAs<Kind_MATERIALFX, fn_7100925fc0>(self->materialFXComponent, comp);
    CacheAs<Kind_TARGETCOMP, fn_7101181994>(self->targetComponent, comp);
    CacheAs<Kind_AINAVIGATION, fn_71006f3ea0>(self->aINavigationComponent, comp);
    CacheAs<Kind_COLLISION, fn_710085fc44>(self->collisionComponent, comp);
    CacheAs<Kind_GUN, fn_7100838154>(self->gunComponent, comp);
    CacheAs<Kind_AIM, fn_710033ff68>(self->aimComponent, comp);
    CacheAs<Kind_AUDIO, fn_7100718718>(self->audioComponent, comp);
    CacheAs<Kind_RUMBLE, fn_71009d9dc4>(self->rumbleComponent, comp);
    CacheAs<Kind_FROZEN, fn_71007f8314>(self->frozenComponent, comp);
    CacheAs<Kind_SHOT, fn_71009f8e94>(self->shotComponent, comp);
    CacheAs<Kind_SCENEANIM, fn_71009f2a24>(self->sceneModelAnimationComponent, comp);
    CacheAs<Kind_ABILITY, fn_71002fbaf8>(self->abilityComponent, comp);
    CacheAs<Kind_TIMELINECOMPONENT, fn_7100a2a190>(self->timelineComponent, comp);
    CacheAs<Kind_MOVEMENT, fn_7100951424>(self->movablePlatformComponent, comp);
    CacheAs<Kind_MELEE, fn_71009288b0>(self->meleeComponent, comp);
    CacheAs<Kind_EMMYVALVE, fn_71007b1ea8>(self->emmyValveComponent, comp);
}
