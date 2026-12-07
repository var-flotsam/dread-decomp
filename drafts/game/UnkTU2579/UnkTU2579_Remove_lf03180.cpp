// Unit 2579 (tools/tu_map.py): removes a sensor from the sensor owner's array (the object, when it is a
// hearing sensor). Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSensorOwner_lf03180 {
    void* vtable;
    base::global::CRntVector<ReflectedObject*> sensors;  // 0x8
};

void fn_7100f03180(UnkSensorOwner_lf03180* self, ReflectedObject* obj) {
    ReflectedObject* sensor = obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100f03390()) ? obj : nullptr;
    ReflectedObject** begin = self->sensors.data;
    ReflectedObject** end = begin + self->sensors.count;
    ReflectedObject** it = begin;
    while (it != end && *it != sensor)
        ++it;
    if (it != end)
        self->sensors.EraseAt(it - begin);
}
