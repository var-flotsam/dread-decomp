// CMissileMovement's unit (tools/tu_map.py): CProjectileMovement's brake vector (fn_7100ac419c,
// src/game/CProjectileMovement/CProjectileMovement_Brake_b46.cpp) with its z cleared while the sound
// player (g_unk_71726af0b0) has an object from fn_7100ed77a0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityEnergyWave.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkProjectileMovement4_b46a3;

base::math::Vector3 CProjectileMovement_ComputeFrictionVelocityDelta(UnkProjectileMovement4_b46a3* self, f32 t);

base::math::Vector3 fn_7100abac88(UnkProjectileMovement4_b46a3* self, f32 t) {
    base::math::Vector3 v = CProjectileMovement_ComputeFrictionVelocityDelta(self, t);
    if (fn_7100ed77a0(g_unk_71726af0b0))
        v.z = 0.0f;
    return v;
}
