#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkActor.h"

// The translation of the actor's transform as the plain aggregate; ActorTranslation (game/UnkActorTranslation.h)
// returns it as a base::math::Vector3.
static inline base::math::CVector3D PlainActorTranslation(const UnkActor* actor) {
    return base::math::CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}
