// Unit 2579 (tools/tu_map.py): removes a sensor from the sensor owner's array (the object, when it is a
// hearing sensor). Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::ReflectedObject;
using UnkSensorList_lf03180 = base::global::CRntVector<ReflectedObject*>;

struct UnkSensorOwner_lf03180 {
    void* vtable;
    UnkSensorList_lf03180 sensors;  // 0x8
};

static inline void Erase(UnkSensorList_lf03180& list, ReflectedObject** it) {
    if (it != list.data + list.count)
        list.EraseAt(it - list.data);
}

void fn_7100f03180(UnkSensorOwner_lf03180* self, ReflectedObject* obj) {
    ReflectedObject* sensor = obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100f03390()) ? obj : nullptr;
    UnkSensorList_lf03180& sensors = self->sensors;
    for (u64 i = 0; i != sensors.count; ++i) {
        if (sensors.data[i] == sensor) {
            Erase(sensors, sensors.data + i);
            break;
        }
    }
}
