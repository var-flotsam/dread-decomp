// CHecathonPlanktonFXComponent (tools/tu_map.py unit 1271): initialisation. Keeps the object at +0x10
// when it is a CCharClassHecathonPlanktonFXComponent, takes its path, loads the component's own model
// once and creates the ten emitters' models, each shown with a white colour. Returns the base
// method's result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/FixedVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkPlanktonEmitter_l808234.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSlots.h"
#include "game/UnkTU127.h"
#include "game/UnkTU140.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::CVector4D;
using base::reflection::ReflectedObject;

struct UnkModel;

// The component's own model's path (a static of this unit).
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_7172722260;

struct UnkCharClassPlanktonFX_l80ca2c {
    u8 pad_0x0[0x58];
    CFilePathStrId path;  // 0x58
};

// The members of a model this unit reads.
struct UnkPlanktonModelView_l80ca2c {
    u8 pad_0x0[8];
    u8 node[0x130];      // 0x8, a UnkSceneNode
    UnkModelData* data;  // 0x138
};

struct UnkPlanktonFX_l80ca2c {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x30];
    CFilePathStrId path_0x48;
    base::FixedVector<UnkPlanktonEmitter_l808234, 10> emitters;  // 0x50
    u8 pad_0x1274[0x4c];
    UnkModel* model;  // 0x12c0
};
static_assert(__builtin_offsetof(UnkPlanktonFX_l80ca2c, model) == 0x12c0, "layout");

static inline UnkSceneNode* Node_710080ca2c(UnkModel* model) {
    return model ? reinterpret_cast<UnkSceneNode*>(reinterpret_cast<UnkPlanktonModelView_l80ca2c*>(model)->node) : nullptr;
}

static inline UnkModelData* Data_710080ca2c(UnkModel* model) {
    return reinterpret_cast<UnkPlanktonModelView_l80ca2c*>(model)->data;
}

// Loads the model at `path` into the slot.
static inline void LoadModel_710080ca2c(UnkModel** slot, CFilePathStrId path) {
    fn_71001494f8(slot, 0xc8, 1, &path, 4);
}

bool fn_710080ca2c(UnkPlanktonFX_l80ca2c* self, void* arg) {
    bool result = fn_71010c41bc(reinterpret_cast<UnkBaseComponent*>(self), arg);
    ReflectedObject* object = self->char_class;
    ReflectedObject* cast = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100805e14()) ? object : nullptr;
    self->char_class = cast;
    self->path_0x48 = CFilePathStrId(reinterpret_cast<UnkCharClassPlanktonFX_l80ca2c*>(cast)->path);
    if (!self->model)
        LoadModel_710080ca2c(&self->model, g_unk_7172722260);
    for (u32 i = 0; i < 10; ++i) {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkModel*& slot = self->emitters.At(i).model;
        {
            UnkModel* model = nullptr;
            fn_71006cae2c(manager->field_0x218, self->path_0x48, &model, &g_empty_str_id);
            fn_7100219ae0(manager, Node_710080ca2c(model), 0);
            slot = model;
        }
        fn_71001436a0(self->emitters.At(i).model, 0);
        fn_71001c0968(Data_710080ca2c(self->emitters.At(i).model), true);
        CVector4D colour;
        colour.x = 1.0f;
        colour.y = 1.0f;
        colour.z = 1.0f;
        colour.w = 1.0f;
        fn_71001c287c(Data_710080ca2c(self->emitters.At(i).model), 0, 0, &colour, 1);
        colour.w = 0.0f;
        fn_71001c2764(reinterpret_cast<UnkSlots*>(Data_710080ca2c(self->emitters.At(i).model)), 0, 0, &colour, 1,
                      true);
    }
    return result;
}
