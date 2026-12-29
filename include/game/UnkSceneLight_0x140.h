#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkLightNode.h"
#include "types.h"

struct UnkSceneLightSource {
    u8 pad_0x0[0x30];
    base::math::Vector3 field_0x30;
    base::math::CVector4D field_0x3c;
    base::math::CVector4D field_0x4c;
    base::math::CVector4D field_0x5c;
    base::math::CVector4D field_0x6c;
    f32 field_0x7c;
    u8 pad_0x80[0x4];
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    f32 field_0x90;
    u8 pad_0x94[0x7c];
    f32 field_0x110;
    u8 pad_0x114[0xa4];
    bool field_0x1b8;
};
static_assert(__builtin_offsetof(UnkSceneLightSource, field_0x110) == 0x110, "UnkSceneLightSource layout");
static_assert(__builtin_offsetof(UnkSceneLightSource, field_0x1b8) == 0x1b8, "UnkSceneLightSource layout");

struct UnkSceneLightHolder {
    u8 pad_0x0[0x78];
    UnkSceneLightSource* field_0x78;
};

struct UnkSceneLight_0x140 {
    u8 pad_0x0[0x20];
    UnkLightNode field_0x20;
    u8 pad_0x28[0x110];
    UnkSceneLightHolder* field_0x138;
};
static_assert(sizeof(UnkSceneLight_0x140) == 0x140, "UnkSceneLight_0x140 layout");
