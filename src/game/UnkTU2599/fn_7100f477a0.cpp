// Unit 2599 (hint 'CEnvironmentData::SFogTransition'): CEnvironmentData's move assignment: the id and
// the cube map's texture path moved, the settings blocks copied, the twelve transition vectors
// copy-assigned element by element. Names and layouts are placeholders (the types are in
// include/game/UnkEnvironmentMove.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEnvironmentMove.h"

struct UnkAssignedRecord_f78e68;

// The original returns `self`; src/game_d63c74/fn_7100f78e68.cpp declares it void, with `other` const
// (it is moved from).
UnkAssignedRecord_f78e68* fn_7100f477a0(UnkAssignedRecord_f78e68* dst, const UnkAssignedRecord_f78e68* src) {
    using namespace env_move;
    CEnvironmentData* self = reinterpret_cast<CEnvironmentData*>(dst);
    CEnvironmentData* other = reinterpret_cast<CEnvironmentData*>(const_cast<UnkAssignedRecord_f78e68*>(src));
    MoveId(self->sID, other->sID);
    self->tFog = other->tFog;
    self->tAmbient = other->tAmbient;
    self->tDepthTint = other->tDepthTint;
    self->tMaterialTint = other->tMaterialTint;
    self->tPlayerLight = other->tPlayerLight;
    self->tHemisphericalLight = other->tHemisphericalLight;
    self->tBloom = other->tBloom;
    self->tVerticalFog = other->tVerticalFog;
    self->tCubeMap = static_cast<SCubeMap&&>(other->tCubeMap);
    self->tSSAO = other->tSSAO;
    self->tToneMapping = other->tToneMapping;
    self->tIBLAttenuation = other->tIBLAttenuation;
    AssignTransitions(&self->tFogTransitions, &other->tFogTransitions);
    AssignTransitions(&self->tAmbientTransitions, &other->tAmbientTransitions);
    AssignTransitions(&self->tDepthTintTransitions, &other->tDepthTintTransitions);
    AssignTransitions(&self->tMaterialTintTransitions, &other->tMaterialTintTransitions);
    AssignTransitions(&self->tPlayerLightTransitions, &other->tPlayerLightTransitions);
    AssignTransitions(&self->tHemisphericalLightTransitions, &other->tHemisphericalLightTransitions);
    AssignTransitions(&self->tBloomTransitions, &other->tBloomTransitions);
    AssignTransitions(&self->tVerticalFogTransitions, &other->tVerticalFogTransitions);
    AssignTransitions(&self->tCubeMapTransitions, &other->tCubeMapTransitions);
    AssignTransitions(&self->tSSAOTransitions, &other->tSSAOTransitions);
    AssignTransitions(&self->tToneMappingTransitions, &other->tToneMappingTransitions);
    AssignTransitions(&self->tIBLAttenuationTransitions, &other->tIBLAttenuationTransitions);
    return dst;
}
