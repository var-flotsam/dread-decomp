// CSegmentLightComponent's unit: points the light's direction along a given vector, scaled by the
// light's current direction length (at least 1), marks it dirty and updates it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkTU251.h"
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

struct UnkSegLightObj_l8f4aa0 {
    u8 pad_0x0[0x30];
    CVector3D direction;  // 0x30
    u8 pad_0x3c[0x17c];
    bool dirty;  // 0x1b8
};

struct UnkSegLightHolder_l8f4aa0 {
    u8 pad_0x0[0x78];
    UnkSegLightObj_l8f4aa0* light;  // 0x78
};

struct UnkSegLightNode_l8f4aa0 {
    u8 pad_0x0[0x138];
    UnkSegLightHolder_l8f4aa0* holder;  // 0x138
};

struct UnkSegLightOwner_l8f4aa0 {
    u8 pad_0x0[0x58];
    UnkSegLightNode_l8f4aa0* node;  // 0x58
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
    UnkSegLightNode_l8f4aa0* node = owner->node;
    CVector3D unit = base::math::Normalized(*vec);
    f32 scale = 1.0f;
    if (!(base::math::Length(owner->node->holder->light->direction) < 1.0f))
        scale = base::math::Length(owner->node->holder->light->direction);
    CVector3D scaled = unit * scale;
    UnkSegLightHolder_l8f4aa0* holder = node->holder;
    UnkSegLightObj_l8f4aa0* light = holder->light;
    light->direction.x = scaled.x;
    light->direction.y = scaled.y;
    light->direction.z = scaled.z;
    light->dirty = true;
    fn_71001bdc3c(holder);
    return UnkSegLightResult_l8f4aa0{0, 0, 0x100000002ull};
}
