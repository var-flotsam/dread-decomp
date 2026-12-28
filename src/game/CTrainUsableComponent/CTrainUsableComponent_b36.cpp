// In the CTrainUsableComponent unit: six getters (the first is fn_7100a99878) that pick one of two
// string ids of the CCharClassTrainUsableComponent (the object at +0x10, cast to that class) by the
// side at +0x548. The class is not checked for null, as in the original.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkTrainUsableClass {
    u8 pad_0x0[0x1b8];
    CStrId ids[12];  // 0x1b8
};

struct UnkTrainUsable {
    u8 pad_0x0[0x10];
    ReflectedObject* object;  // 0x10
    u8 pad_0x18[0x530];
    s32 side;  // 0x548
};

static inline UnkTrainUsableClass* GetTrainClass(UnkTrainUsable* self) {
    ReflectedObject* object = self->object;
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100a97794())
               ? reinterpret_cast<UnkTrainUsableClass*>(object)
               : nullptr;
}

// The id at index `First` (side 0) or `Second` (any other side).
#define TRAIN_SIDE_ID(name, First, Second)                \
    const CStrId& name(UnkTrainUsable* self) {            \
        s32 side = self->side;                            \
        UnkTrainUsableClass* cls = GetTrainClass(self);   \
        if (side == 0)                                    \
            return cls->ids[First];                       \
        return cls->ids[Second];                          \
    }

TRAIN_SIDE_ID(CTrainUsableComponent_GetUsableAction, 0, 1)
TRAIN_SIDE_ID(CTrainUsableComponent_GetUsableLevelChangeAction, 2, 3)
TRAIN_SIDE_ID(CTrainUsableComponent_GetUseInitAction, 5, 4)
TRAIN_SIDE_ID(CTrainUsableComponent_GetUseAction, 6, 7)
TRAIN_SIDE_ID(CTrainUsableComponent_GetUseLevelChangeAction, 9, 8)
TRAIN_SIDE_ID(CTrainUsableComponent_GetUseEndAction, 11, 10)
