// CChozombieFXComponent's unit (tools/tu_map.py, unit 1270): for each of the ten trails that is not
// idle, sets the alpha of its model's first material colour to the trail's time over the definition's duration (+0x70) and writes
// the colour to the material's two colour parameters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/UnkZeroVector3.h"
#include "types.h"

using base::math::CVector4D;

// A material constant: where its value is uploaded.
struct UnkFXConstant_l807998 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkFXMaterial_l807998 {
    u8 pad_0x0[0x14c];
    CVector4D color;  // 0x14c
    u8 pad_0x15c[0x94];
    UnkFXConstant_l807998* color_constant;  // 0x1f0
    u8 pad_0x1f8[0x48];
    CVector4D color2;  // 0x240
    u8 pad_0x250[0x90];
    UnkFXConstant_l807998* color2_constant;  // 0x2e0

    void SetColor2(const CVector4D& c) {
        fn_710007b518(&color2, &c);
        if (color2_constant)
            *color2_constant->value = c;
    }
    void SetColor(const CVector4D& c) {
        fn_710007b518(&color, &c);
        if (color_constant)
            *color_constant->value = c;
    }
};
static_assert(__builtin_offsetof(UnkFXMaterial_l807998, color2_constant) == 0x2e0, "UnkFXMaterial_l807998 layout");

struct UnkFXMesh_l807998 {
    u8 pad_0x0[0x48];
    UnkFXMaterial_l807998** materials;  // 0x48
};

struct UnkFXModelData_l807998 {
    u8 pad_0x0[0x78];
    UnkFXMesh_l807998* mesh;  // 0x78
};

struct UnkFXModel_l807998 {
    u8 pad_0x0[0x138];
    UnkFXModelData_l807998* data;  // 0x138

    UnkFXMaterial_l807998* Material() { return data->mesh->materials[0]; }
};

// One of the component's ten trails.
struct UnkChozombieTrail_l807998 {
    UnkFXModel_l807998* model;
    base::math::CVector3D field_0x8;
    base::math::CVector3D field_0x14;
    base::math::CVector2D direction;  // 0x20
    f32 timer;                        // 0x28
    u8 pad_0x2c[4];
    u64 field_0x30;
    bool idle;  // 0x38
    u8 pad_0x39[7];

    UnkChozombieTrail_l807998()
        : model(nullptr),
          field_0x8{g_unk_710164779c.x, g_unk_710164779c.y, g_unk_710164779c.z},
          field_0x14{g_unk_710164779c.x, g_unk_710164779c.y, g_unk_710164779c.z},
          direction{g_unk_7101647780.x, g_unk_7101647780.y},
          timer(0.0f), field_0x30(0), idle(true) {}
};
static_assert(sizeof(UnkChozombieTrail_l807998) == 0x40, "layout");

struct UnkChozombieFXDef_l807998 {
    u8 pad_0x0[0x70];
    f32 duration;  // 0x70
};

struct UnkChozombieFX_l807998 {
    u8 pad_0x0[0x10];
    UnkChozombieFXDef_l807998* def;  // 0x10
    u8 pad_0x18[0x38];
    base::FixedVector<UnkChozombieTrail_l807998, 10> trails;  // 0x50
};
static_assert(__builtin_offsetof(UnkChozombieFX_l807998, trails) == 0x50, "UnkChozombieFX_l807998 layout");

void fn_7100807998(UnkChozombieFX_l807998* self) {
    UnkChozombieFXDef_l807998* def = self->def;
    for (u32 i = 0; i < 10; ++i) {
        if (self->trails.At(i).idle)
            continue;
        f32 alpha = self->trails.At(i).timer / def->duration;
        UnkFXMaterial_l807998* material = self->trails.At(i).model->Material();
        CVector4D color = {material->color.x, material->color.y, material->color.z, alpha};
        self->trails.At(i).model->Material()->SetColor2(color);
        self->trails.At(i).model->Material()->SetColor(color);
    }
}
