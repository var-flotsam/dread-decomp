// CEnvironmentData's move constructor (fn_7100f44fd8): the copy and move hooks of the
// CRntDictionary<CStrId, CEnvironmentData> entry (src/clones/clones_05.cpp, refl_IterValueMove)
// construct an entry's value with it. Every member is default-constructed first; then the id is
// moved, the settings blocks are copied, and the twelve transition vectors are copy-assigned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEnvironmentMove.h"
#include "game/UnkTU2599.h"

void fn_7100f44fd8(env_move::CEnvironmentData* self, env_move::CEnvironmentData* other) {
    using namespace env_move;
    new (&self->tFog) SFog;
    new (&self->tFogTransitions) UnkTransitions<0, UnkInterp4>;
    new (&self->tAmbient) SAmbient;
    new (&self->tAmbientTransitions) UnkTransitions<1, UnkInterp1>;
    new (&self->tDepthTintTransitions) UnkTransitions<2, UnkInterp1>;
    new (&self->tMaterialTint) SMaterialTint;
    new (&self->tMaterialTintTransitions) UnkTransitions<3, UnkInterp2>;
    new (&self->tPlayerLight) SPlayerLight;
    new (&self->tPlayerLightTransitions) UnkTransitions<4, UnkInterp2>;
    new (&self->tHemisphericalLight) SHemisphericalLight;
    new (&self->tHemisphericalLightTransitions) UnkTransitions<5, UnkInterp2>;
    new (&self->tBloom) SBloom;
    new (&self->tBloomTransitions) UnkTransitions<6, UnkInterp1>;
    new (&self->tVerticalFog) SVerticalFog;
    new (&self->tVerticalFogTransitions) UnkTransitions<7, UnkInterp6>;
    new (&self->tCubeMap) SCubeMap;
    new (&self->tCubeMapTransitions) UnkTransitions<8, UnkInterp1>;
    new (&self->tSSAO) SSSAO;
    new (&self->tSSAOTransitions) UnkTransitions<9, UnkInterp1>;
    new (&self->tToneMapping) SToneMapping;
    new (&self->tToneMappingTransitions) UnkTransitions<10, UnkInterp1>;
    new (&self->tIBLAttenuation) SIBLAttenuation;
    new (&self->tIBLAttenuationTransitions) UnkTransitions<11, UnkInterp1>;
    new (&self->sID) CStrId;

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
}
