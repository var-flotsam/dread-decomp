// Unit 2579 (tools/tu_map.py): removes a sensor from the sensor owner's array (the object, when it is a
// hearing sensor).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSensorOwner_lf03180 {
    void* vtable;
    base::global::CRntVector<ReflectedObject*> sensors;  // 0x8
};

// The iterator is checked again here, though the search below only passes one it found.
static inline void Erase(base::global::CRntVector<ReflectedObject*>& v, ReflectedObject** it) {
    if (it != v.data + v.count)
        v.EraseAt(it - v.data);
}

void fn_7100f03180(UnkSensorOwner_lf03180* self, ReflectedObject* obj) {
    ReflectedObject* sensor = obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100f03390()) ? obj : nullptr;
    for (u64 i = 0; i != self->sensors.count; ++i) {
        if (self->sensors.data[i] == sensor) {
            Erase(self->sensors, self->sensors.data + i);
            break;
        }
    }
}
