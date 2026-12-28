// Unit 2599 (hint 'CEnvironmentData::SFogTransition'): CEnvironmentData's copy constructor: every member
// default-constructed, then the id assigned, the settings blocks copied whole and the twelve transition vectors
// copy-assigned element by element. Names and layouts are placeholders (the field list as
// src/game/CEnvironmentData/CEnvironmentData_Move.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/UnkStrIdValueVec.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU2599.h"
#include "types.h"

using base::UnkStrIdValueElem;
using base::global::CRntVector;
using base::global::CStrId;

namespace env_copy {

// A colour, zero by default.
struct UnkColor : base::math::CVector4D {
    UnkColor() : base::math::CVector4D{} {}
    explicit UnkColor(f32 v) : base::math::CVector4D{v, v, v, v} {}
};

// The cube map's texture path: the pool's empty string by default; the settings block it is in is copied whole.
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

struct SDepthTint {  // 0x28: nine floats, no defaults
    f32 field_0x0[9];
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

// The transitions' values after their base (vtable, preset id).
struct UnkInterp1 {
    f32 a;
};
struct UnkInterp2 {
    f32 a, b;
};
struct UnkInterp4 {
    f32 a, b, c, d;
};
struct UnkInterp6 {
    f32 a, b, c, d, e, f;
};

template <int Id, class T>
struct UnkTransitionTag {};

template <int Id, class T>
using UnkTransitionElem = UnkStrIdValueElem<UnkTransitionTag<Id, T>, T>;

// A transition vector: the engine's array with allocation flags 0x53.
template <int Id, class T>
struct UnkTransitions : CRntVector<UnkTransitionElem<Id, T>> {
    UnkTransitions() : CRntVector<UnkTransitionElem<Id, T>>(0x53) {}
};

// Moves the elements to a new block of `n` (copy, then destroy the old one).
template <class Tag, class T>
static void Reallocate(CRntVector<UnkStrIdValueElem<Tag, T>>* v, u32 n) {
    using E = UnkStrIdValueElem<Tag, T>;
    E* p = static_cast<E*>(v->allocator->Allocate((u64)n * sizeof(E), 8, v->flags));
    if (E* s = v->data) {
        E* o = p;
        for (u32 i = 0; i < v->count; ++i, ++s, ++o) {
            new (o) E(*s);
            s->~E();
        }
        v->allocator->Free(v->data);
    }
    v->data = p;
    v->capacity = n;
}

// The element at `index`, growing the array to hold it when it is growable.
template <class Tag, class T>
static UnkStrIdValueElem<Tag, T>& GrowAt(CRntVector<UnkStrIdValueElem<Tag, T>>* v, u32 index) {
    if (v->grow_on_access && v->count <= index) {
        u32 cap = v->capacity;
        if (cap <= index && v->step != 0) {
            u32 grown = (index / v->step + 1) * v->step;
            if (cap < grown)
                Reallocate(v, grown);
        }
        base::UnkStrIdValueTraits<Tag>::resize(v, index + 1);
    }
    return v->data[index];
}

// The element at `index` for the element types whose grow-at is inline; the others' out-of-line
// grow-at overloads follow.
template <int Id, class T>
static UnkStrIdValueElem<UnkTransitionTag<Id, T>, T>& ElementAt(UnkTransitions<Id, T>* v, u32 index) {
    return GrowAt(v, index);
}

}  // namespace env_copy

// An element type whose grow-at is inline (the fog and vertical fog transitions).
#define DREAD_INLINE_TRANSITION(ID, T, VTABLE, RESIZE)                                                       \
    template <>                                                                                              \
    struct base::UnkStrIdValueTraits<env_copy::UnkTransitionTag<ID, env_copy::T>> {            \
        using Vec = CRntVector<env_copy::UnkTransitionElem<ID, env_copy::T>>;                                 \
        static char* base_vtable() { return g_unk_7101cab1f8; }                                              \
        static char* vtable() { return VTABLE; }                                                             \
        static void resize(Vec* v, u32 n) { RESIZE(v, n); }                                                  \
    };

// One whose grow-at is called.
#define DREAD_CALLED_TRANSITION(ID, T, RESIZE, GROW_AT)                                                      \
    template <>                                                                                              \
    struct base::UnkStrIdValueTraits<env_copy::UnkTransitionTag<ID, env_copy::T>> {            \
        using Vec = CRntVector<env_copy::UnkTransitionElem<ID, env_copy::T>>;                                 \
        static void resize(Vec* v, u32 n) { RESIZE(v, n); }                                                  \
    };                                                                                                       \
    namespace env_copy {                                                                              \
    static UnkStrIdValueElem<UnkTransitionTag<ID, T>, T>& ElementAt(UnkTransitions<ID, T>* v, u32 i) {       \
        return *reinterpret_cast<UnkStrIdValueElem<UnkTransitionTag<ID, T>, T>*>(GROW_AT(v, i));             \
    }                                                                                                        \
    }

DREAD_INLINE_TRANSITION(0, UnkInterp4, g_unk_7101cab220, fn_7100f799b0)
DREAD_CALLED_TRANSITION(1, UnkInterp1, fn_7100f79bb0, fn_7100f44150)
DREAD_CALLED_TRANSITION(2, UnkInterp1, fn_7100f79db4, fn_7100f442c4)
DREAD_CALLED_TRANSITION(3, UnkInterp2, fn_7100f79fb8, fn_7100f44438)
DREAD_CALLED_TRANSITION(4, UnkInterp2, fn_7100f7a1bc, fn_7100f445ac)
DREAD_CALLED_TRANSITION(5, UnkInterp2, fn_7100f7a3c0, fn_7100f44720)
DREAD_CALLED_TRANSITION(6, UnkInterp1, fn_7100f7a5c4, fn_7100f44894)
DREAD_INLINE_TRANSITION(7, UnkInterp6, g_unk_7101cab338, fn_7100f7a7c8)
DREAD_CALLED_TRANSITION(8, UnkInterp1, fn_7100f7a9d8, fn_7100f44a08)
DREAD_CALLED_TRANSITION(9, UnkInterp1, fn_7100f7abdc, fn_7100f44b7c)
DREAD_CALLED_TRANSITION(10, UnkInterp1, fn_7100f7ade4, fn_7100f44cf0)
DREAD_CALLED_TRANSITION(11, UnkInterp1, fn_7100f7afec, fn_7100f44e64)

namespace env_copy {

// A transition vector's copy assignment, element by element: the count first (growing out of line or destroying
// the extra elements), then each element through the grow-at accessor.
template <int Id, class T>
static void AssignTransitions(UnkTransitions<Id, T>* self, const UnkTransitions<Id, T>* other) {
    using Traits = base::UnkStrIdValueTraits<UnkTransitionTag<Id, T>>;
    using Elem = UnkTransitionElem<Id, T>;
    u32 n = other->count;
    if (self->count < n) {
        Traits::resize(self, n);
    } else if (self->count > n) {
        for (u32 i = n; i < self->count; ++i)
            self->data[i].~Elem();
        self->count = n;
    }
    for (u32 i = 0; i < other->count; ++i)
        ElementAt(self, i) = other->data[i];
}

struct CEnvironmentData {  // 0x3a8
    SFog tFog;
    UnkTransitions<0, UnkInterp4> tFogTransitions;  // 0x40
    SAmbient tAmbient;                               // 0x68
    UnkTransitions<1, UnkInterp1> tAmbientTransitions;
    SDepthTint tDepthTint;  // 0xa8
    UnkTransitions<2, UnkInterp1> tDepthTintTransitions;
    SMaterialTint tMaterialTint;  // 0xf8
    UnkTransitions<3, UnkInterp2> tMaterialTintTransitions;
    SPlayerLight tPlayerLight;  // 0x140
    UnkTransitions<4, UnkInterp2> tPlayerLightTransitions;
    SHemisphericalLight tHemisphericalLight;  // 0x1a8
    UnkTransitions<5, UnkInterp2> tHemisphericalLightTransitions;
    SBloom tBloom;  // 0x1f0
    UnkTransitions<6, UnkInterp1> tBloomTransitions;
    SVerticalFog tVerticalFog;  // 0x228
    UnkTransitions<7, UnkInterp6> tVerticalFogTransitions;
    SCubeMap tCubeMap;  // 0x2a0
    UnkTransitions<8, UnkInterp1> tCubeMapTransitions;
    SSSAO tSSAO;  // 0x2d8
    UnkTransitions<9, UnkInterp1> tSSAOTransitions;
    SToneMapping tToneMapping;  // 0x310
    UnkTransitions<10, UnkInterp1> tToneMappingTransitions;
    SIBLAttenuation tIBLAttenuation;  // 0x368
    UnkTransitions<11, UnkInterp1> tIBLAttenuationTransitions;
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

// The vertical fog's defaults, set through the owner: as a constructor call of its own the later copy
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

}  // namespace env_copy

void fn_7100f42c44(env_copy::CEnvironmentData* self, const env_copy::CEnvironmentData* other) {
    using namespace env_copy;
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
    ConstructVerticalFog(self);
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

    self->sID = other->sID;
    self->tFog = other->tFog;
    self->tAmbient = other->tAmbient;
    self->tDepthTint = other->tDepthTint;
    self->tMaterialTint = other->tMaterialTint;
    self->tPlayerLight = other->tPlayerLight;
    self->tHemisphericalLight = other->tHemisphericalLight;
    self->tBloom = other->tBloom;
    self->tVerticalFog = other->tVerticalFog;
    self->tCubeMap = other->tCubeMap;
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
