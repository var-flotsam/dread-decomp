#pragma once

// The particle emitter that the quad builders of unit 210 (tools/tu_map.py) read: per-particle attributes,
// the size flags and corners, the live particle count and their indices, and the emitter's matrix. Each
// builder writes one quad per live particle into the shared vertex buffer (g_unk_716e34c3d0,
// game/UnkTU210.h). Names and layouts are placeholders; members no builder reads yet are padding.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "types.h"

// One per-particle attribute: a value for every particle, or one per particle when `values` is set.
template <class T>
struct UnkParticleAttr {
    u8 pad_0x0[0x10];
    T value;
    T* values;

    const T& Get(u32 particle) const { return values ? values[particle] : value; }
};

// A colour as the builders copy it: three words, moved without conversion into the vertices.
struct UnkParticleColor {
    u32 rgb[3];
};

struct UnkParticleEmitter {
    u8 pad_0x0[0x68];
    UnkParticleAttr<base::math::CVector3D> position;  // 0x68
    UnkParticleAttr<base::math::CVector3D> rotation;  // 0x90
    UnkParticleAttr<base::math::CVector3D> sizeA;     // 0xb8
    UnkParticleAttr<base::math::CVector3D> sizeB;     // 0xe0
    UnkParticleAttr<base::math::CVector3D> field_0x108;
    UnkParticleAttr<UnkParticleColor> color;           // 0x130
    UnkParticleAttr<u32> alpha;                        // 0x158, copied as a word like the colour
    UnkParticleAttr<base::math::CVector2D> uvPivot;    // 0x178
    UnkParticleAttr<f32> angle;                        // 0x198
    UnkParticleAttr<base::math::CVector2D> uvScale;    // 0x1b8
    UnkParticleAttr<base::math::CVector3D> field_0x1d8;
    u8 pad_0x200[0x148];
    s32 sizeFlags;                       // 0x348: 2 adds the two sizes, 1 multiplies them
    base::math::CVector2D corners[4];    // 0x34c
    u8 pad_0x36c[8];
    base::math::CVector2D scale;         // 0x374
    u8 pad_0x37c[0x10];
    u32 field_0x38c;
    u32 count;                           // 0x390: live particles
    u8 pad_0x394[4];
    u32* indices;                        // 0x398: the live particles' indices
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 matrix;         // 0x3f0
    u8 pad_0x430[0xa];
    bool directionIsLocal;               // 0x43a: the view direction needs no transform by `matrix`
};
static_assert(__builtin_offsetof(UnkParticleEmitter, position) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, field_0x108) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, color) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, alpha) == 0x158, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, uvPivot) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, uvScale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, field_0x1d8) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, scale) == 0x374, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, field_0x38c) == 0x38c, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, matrix) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkParticleEmitter, directionIsLocal) == 0x43a, "layout");

// One vertex of the shared vertex buffer, and the four of one particle's quad.
struct UnkParticleVertex {
    f32 x, y, z;
    f32 u, v;
    u32 color[4];
};

struct UnkParticleQuad {
    UnkParticleVertex v[4];
};
