// CChozombieFXComponent's unit (tools/tu_map.py, unit 1270): fn_710080706c keeps the definition cast to
// CCharClassChozombieFXComponent, copies its model path and creates the model, as
// src/game/CAreaFXComponent/CAreaFXComponent_Models_ovb0081.cpp does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkModel.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU127.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::reflection::ReflectedObject;

struct UnkModel;

struct UnkChozombieFXDef_ovb0130 : ReflectedObject {
    u8 pad_0x8[0x50];
    CFilePathStrId path;  // 0x58
};

struct UnkChozombieFX_ovb0130 {
    u8 pad_0x0[0x10];
    ReflectedObject* def;  // 0x10
    u8 pad_0x18[0x30];
    CFilePathStrId path;  // 0x48
    u8 pad_0x50[0x288];
    UnkModel* model;  // 0x2d8
};
static_assert(__builtin_offsetof(UnkChozombieFX_ovb0130, model) == 0x2d8, "layout");

static inline UnkSceneNode* Node_ovb0130(UnkModel* model) {
    return model ? &model->field_0x8 : nullptr;
}

bool CChozombieFXComponent_CreateModel(UnkChozombieFX_ovb0130* self, void* arg) {
    bool result = fn_71010c41bc(reinterpret_cast<UnkBaseComponent*>(self), arg);
    ReflectedObject* def = self->def;
    self->def = def && fn_710009d50c(def->refl_GetDynamicClass(), fn_71008054e4()) ? def : nullptr;
    self->path = CFilePathStrId(static_cast<UnkChozombieFXDef_ovb0130*>(self->def)->path);
    if (!self->model) {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkModel* model = nullptr;
        fn_71006cae2c(manager->field_0x218, self->path, &model, &base::global::CStrId::Empty());
        fn_7100219ae0(manager, Node_ovb0130(model), 0);
        self->model = model;
        if (model) {
            fn_71001436a0(model, 0);
            fn_710014364c(self->model, 0);
        }
    }
    return result;
}
