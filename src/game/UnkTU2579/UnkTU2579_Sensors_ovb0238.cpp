// Unit 2579 (tools/tu_map.py): adds a sensor to the owner's array of CHearingSensor pointers (fn_7100f0305c): the
// object is cast to CHearingSensor first, so one of another class adds a null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSensorOwner_b0238 {
    void* vtable;
    base::global::CRntVector<ReflectedObject*> sensors;  // 0x8
};

static inline ReflectedObject* AsSensor(ReflectedObject* obj) {
    if (!obj)
        return nullptr;
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100f03390()) ? obj : nullptr;
}

void fn_7100f0305c(UnkSensorOwner_b0238* self, ReflectedObject* obj) {
    ReflectedObject* sensor = AsSensor(obj);
    self->sensors.PushBack(sensor);
}
