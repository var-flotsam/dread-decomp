// CSegmentLightComponent's unit: points the light's direction along a given vector, scaled by the
// light's current direction length (at least 1), marks it dirty and updates it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkSceneLight_0x140.h"
#include "game/UnkTU251.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;

struct UnkSegLightData_l8f4aa0 {
    u8 pad_0x0[0x18];
    u64 size;  // 0x18
};

struct UnkSegLightArg_l8f4aa0 {
    CVector3D* heap;  // 0x0
    UnkSegLightData_l8f4aa0* data;  // 0x8
    u32 pad_0x10;
    u32 kind;  // 0x14
};

struct UnkSegLightOwner_l8f4aa0 {
    u8 pad_0x0[0x58];
    UnkSceneLight_0x140* node;  // 0x58
};

struct UnkSegLightSelf_l8f4aa0 {
    u8 pad_0x0[8];
    UnkSegLightOwner_l8f4aa0* owner;  // 0x8
};

struct UnkSegLightResult_l8f4aa0 {
    u64 a;
    u64 b;
    u64 status;
};

UnkSegLightResult_l8f4aa0 fn_71008f4aa0(UnkSegLightSelf_l8f4aa0* self, UnkSegLightArg_l8f4aa0** args) {
    UnkSegLightArg_l8f4aa0* arg = *args;
    UnkSegLightOwner_l8f4aa0* owner = self->owner;
    CVector3D* vec;
    if (!arg->data)
        vec = nullptr;
    else if (arg->kind == 1 || arg->data->size >= 9)
        vec = arg->heap;
    else
        vec = reinterpret_cast<CVector3D*>(arg);
    UnkSceneLight_0x140* node = owner->node;
    CVector3D unit = base::math::Normalized(*vec);
    f32 scale = 1.0f;
    if (!(Length(owner->node->field_0x138->field_0x78->field_0x30) < 1.0f))
        scale = Length(owner->node->field_0x138->field_0x78->field_0x30);
    CVector3D scaled = unit * scale;
    UnkSceneLightHolder* holder = node->field_0x138;
    UnkSceneLightSource* light = holder->field_0x78;
    light->field_0x30.x = scaled.x;
    light->field_0x30.y = scaled.y;
    light->field_0x30.z = scaled.z;
    light->field_0x1b8 = true;
    fn_71001bdc3c(holder);
    return UnkSegLightResult_l8f4aa0{0, 0, 0x100000002ull};
}
