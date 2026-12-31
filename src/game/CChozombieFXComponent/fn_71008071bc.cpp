// CChozombieFXComponent's unit (tools/tu_map.py, unit 1270): creates the model of the component's path
// (+0x48) for each of its ten trails (+0x50), puts it on layer 0 and switches it off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU127.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkModel;

// The model's scene node, at +8.
struct UnkModelParts_l8071bc {
    u8 pad_0x0[0x8];
    UnkSceneNode node;
};

// One of the component's ten trails.
struct UnkChozombieTrail_l8071bc {
    UnkModel* model;
    base::math::CVector3D field_0x8;
    base::math::CVector3D field_0x14;
    base::math::CVector2D direction;  // 0x20
    f32 timer;                        // 0x28
    u8 pad_0x2c[4];
    u64 field_0x30;
    bool idle;  // 0x38
    u8 pad_0x39[7];

    UnkChozombieTrail_l8071bc()
        : model(nullptr),
          field_0x8{g_unk_710164779c.x, g_unk_710164779c.y, g_unk_710164779c.z},
          field_0x14{g_unk_710164779c.x, g_unk_710164779c.y, g_unk_710164779c.z},
          direction{g_unk_7101647780.x, g_unk_7101647780.y},
          timer(0.0f), field_0x30(0), idle(true) {}
};
static_assert(sizeof(UnkChozombieTrail_l8071bc) == 0x40, "layout");

struct UnkChozombieFX_l8071bc {
    u8 pad_0x0[0x48];
    CFilePathStrId path;  // 0x48
    base::FixedVector<UnkChozombieTrail_l8071bc, 10> trails;  // 0x50
};
static_assert(__builtin_offsetof(UnkChozombieFX_l8071bc, trails) == 0x50, "UnkChozombieFX_l8071bc layout");

static inline UnkSceneNode* Node_l8071bc(UnkModel* model) {
    return model ? &reinterpret_cast<UnkModelParts_l8071bc*>(model)->node : nullptr;
}

void fn_71008071bc(UnkChozombieFX_l8071bc* self) {
    const CFilePathStrId& path = self->path;
    for (u32 i = 0; i < 10; ++i) {
        UnkRenderManager* render = g_unk_7101d47300;
        UnkModel*& model = self->trails.At(i).model;
        UnkModel* created = nullptr;
        fn_71006cae2c(render->field_0x218, path, &created, &g_empty_str_id);
        fn_7100219ae0(render, Node_l8071bc(created), 0);
        model = created;
        fn_71001436a0(self->trails.At(i).model, 0);
        fn_710014364c(self->trails.At(i).model, 0);
    }
}
