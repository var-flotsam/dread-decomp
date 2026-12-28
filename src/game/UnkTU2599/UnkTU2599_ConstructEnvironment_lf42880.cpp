// Unit 2599 (hint 'CEnvironmentData::SFogTransition'): CEnvironmentData's constructor: every settings block and
// transition vector default-constructed, an empty id, then the depth tint's last four floats. Names and layouts are
// placeholders (the field list as UnkTU2599_CopyEnvironment_lf42c44.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU2599.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

namespace env_construct {

// A colour, zero by default.
struct UnkColor : base::math::CVector4D {
    UnkColor() : base::math::CVector4D{} {}
    explicit UnkColor(f32 v) : base::math::CVector4D{v, v, v, v} {}
};

// The cube map's texture path: the pool's empty string by default.
struct UnkTexturePath : base::global::FilePathStrIdBase {
    UnkTexturePath() {
        data = nullptr;
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
};

struct SFog {  // 0x3c (the vector after it is 8-aligned)
    f32 field_0x0;
    UnkColor tColor;  // 0x4
    f32 field_0x14, field_0x18, field_0x1c;
    f32 field_0x20 = 0.0f, field_0x24 = 0.0f;
    UnkColor field_0x28;
    f32 field_0x38;
};
static_assert(sizeof(SFog) == 0x3c, "SFog layout");

struct SAmbient {  // 0x18
    f32 fColorInterp;
    UnkColor tColor;  // 0x4
};

struct SDepthTint {  // 0x28
    f32 field_0x0[5];
    f32 field_0x14, field_0x18, field_0x1c, field_0x20;
};

struct SMaterialTint {  // 0x20
    f32 fColorInterp;
    UnkColor tColor;  // 0x4
    f32 fBlend, fBlendInterp;
};

struct SPlayerLight {  // 0x40
    f32 fColorInterp;
    UnkColor tDiffuse, tSpecular0, tSpecular1;  // 0x4, 0x14, 0x24
    f32 field_0x34;
    f32 field_0x38 = 0.0f, field_0x3c = 0.0f;
};

struct SHemisphericalLight {  // 0x20
    f32 fColorUpInterp;
    base::math::CVector3D tColorUp = {};  // 0x4
    f32 fColorDownInterp;
    base::math::CVector3D tColorDown = {};  // 0x14
};

struct SBloom {  // 0x10
    f32 fBloomInterp;
    base::math::CVector3D tBloom = {};  // 0x4
};

struct SVerticalFog {  // 0x50
    bool bEnabled;
    UnkColor tColor;  // 0x4
    f32 field_0x14, field_0x18, field_0x1c;
    f32 field_0x20, field_0x24, field_0x28;
    UnkColor tAttenuation;  // 0x2c
    f32 field_0x3c;
    f32 field_0x40, field_0x44, field_0x48, field_0x4c;
};

struct SCubeMap {  // 0x10
    f32 fInterp;
    bool bEnabled;
    UnkTexturePath sTexturePath;  // 0x8
};

struct SSSAO {  // 0xc (the vector after it is 8-aligned)
    f32 fFallOff = 1.0f, fIntensity = 0.5f, fBias = 0.5f;
};

struct SToneMapping {  // 0x30
    f32 fInterp = 1.0f;
    UnkColor field_0x4;
    f32 field_0x14 = 0.0f;
    UnkColor field_0x18 = UnkColor(1.0f);
    f32 field_0x28 = 0.0f;
    bool field_0x2c = false;
    u8 pad_0x2d[3];  // copied with the rest
};

struct SIBLAttenuation {  // 0x10
    f32 fInterp = 1.0f, fCubeAttFactor = 1.0f, fZDistance = 0.0f, fGradientSize = 0.0f;
};

struct UnkTransition;

// A transition vector: the engine's array with allocation flags 0x53.
struct UnkTransitions : CRntVector<UnkTransition> {
    UnkTransitions() : CRntVector<UnkTransition>(0x53) {}
};

struct CEnvironmentData {  // 0x3a8
    SFog tFog;
    UnkTransitions tFogTransitions;  // 0x40
    SAmbient tAmbient;                               // 0x68
    UnkTransitions tAmbientTransitions;
    SDepthTint tDepthTint;  // 0xa8
    UnkTransitions tDepthTintTransitions;
    SMaterialTint tMaterialTint;  // 0xf8
    UnkTransitions tMaterialTintTransitions;
    SPlayerLight tPlayerLight;  // 0x140
    UnkTransitions tPlayerLightTransitions;
    SHemisphericalLight tHemisphericalLight;  // 0x1a8
    UnkTransitions tHemisphericalLightTransitions;
    SBloom tBloom;  // 0x1f0
    UnkTransitions tBloomTransitions;
    SVerticalFog tVerticalFog;  // 0x228
    UnkTransitions tVerticalFogTransitions;
    SCubeMap tCubeMap;  // 0x2a0
    UnkTransitions tCubeMapTransitions;
    SSSAO tSSAO;  // 0x2d8
    UnkTransitions tSSAOTransitions;
    SToneMapping tToneMapping;  // 0x310
    UnkTransitions tToneMappingTransitions;
    SIBLAttenuation tIBLAttenuation;  // 0x368
    UnkTransitions tIBLAttenuationTransitions;
    CStrId sID;  // 0x3a0
};
static_assert(__builtin_offsetof(CEnvironmentData, tFogTransitions) == 0x40, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tAmbient) == 0x68, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tDepthTint) == 0xa8, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tMaterialTint) == 0xf8, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tPlayerLight) == 0x140, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tHemisphericalLight) == 0x1a8, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tBloom) == 0x1f0, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tVerticalFog) == 0x228, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tCubeMap) == 0x2a0, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tSSAO) == 0x2d8, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tToneMapping) == 0x310, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, tIBLAttenuation) == 0x368, "CEnvironmentData layout");
static_assert(__builtin_offsetof(CEnvironmentData, sID) == 0x3a0, "CEnvironmentData layout");
static_assert(sizeof(CEnvironmentData) == 0x3a8, "CEnvironmentData layout");

// The vertical fog's defaults, set through the owner: as a constructor call of its own the stores
// would go through the block's address instead of the owner's.
static void ConstructVerticalFog(CEnvironmentData* self) {
    new (&self->tVerticalFog.tColor) UnkColor;
    self->tVerticalFog.field_0x20 = 0.0f;
    self->tVerticalFog.field_0x24 = 0.0f;
    new (&self->tVerticalFog.tAttenuation) UnkColor;
    self->tVerticalFog.field_0x40 = 0.0f;
    self->tVerticalFog.field_0x44 = 1.0f;
    self->tVerticalFog.field_0x48 = 0.0f;
    self->tVerticalFog.field_0x4c = 1.0f;
}

}  // namespace env_construct

void fn_7100f42880(env_move::CEnvironmentData* environment) {
    using namespace env_construct;
    auto* self = reinterpret_cast<env_construct::CEnvironmentData*>(environment);
    new (&self->tFog) SFog;
    new (&self->tFogTransitions) UnkTransitions;
    new (&self->tAmbient) SAmbient;
    new (&self->tAmbientTransitions) UnkTransitions;
    new (&self->tDepthTintTransitions) UnkTransitions;
    new (&self->tMaterialTint) SMaterialTint;
    new (&self->tMaterialTintTransitions) UnkTransitions;
    new (&self->tPlayerLight) SPlayerLight;
    new (&self->tPlayerLightTransitions) UnkTransitions;
    new (&self->tHemisphericalLight) SHemisphericalLight;
    new (&self->tHemisphericalLightTransitions) UnkTransitions;
    new (&self->tBloom) SBloom;
    new (&self->tBloomTransitions) UnkTransitions;
    ConstructVerticalFog(self);
    new (&self->tVerticalFogTransitions) UnkTransitions;
    new (&self->tCubeMap) SCubeMap;
    new (&self->tCubeMapTransitions) UnkTransitions;
    new (&self->tSSAO) SSSAO;
    new (&self->tSSAOTransitions) UnkTransitions;
    new (&self->tToneMapping) SToneMapping;
    new (&self->tToneMappingTransitions) UnkTransitions;
    new (&self->tIBLAttenuation) SIBLAttenuation;
    new (&self->tIBLAttenuationTransitions) UnkTransitions;
    new (&self->sID) CStrId;

    self->tDepthTint.field_0x14 = 1.0f;
    self->tDepthTint.field_0x18 = 1.0f;
    self->tDepthTint.field_0x1c = 1000.0f;
    self->tDepthTint.field_0x20 = 1000.0f;
}
