#include "types.h"
#include "base/UnkCallbackSet.h"
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChangeStateDoorsLogicAction.h"
#include "game/UnkCameraCallbackBase_ovb0070.h"
#include "game/UnkCallbackSetVector.h"

// Pushes a copy of `value` onto the callback-set array (this array type's out-of-line PushBack).
void fn_7100a3ba90(UnkCallbackSetVector* v, const UnkCallbackSetElem* value) {
    u32 n = v->count;
    u32 new_capacity = v->capacity;
    if (new_capacity <= n && v->step != 0)
        new_capacity = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
        for (;;) {
        }
    fn_7100a3b8e0(v, new_capacity);
    new (&v->data[v->count]) UnkCallbackSetElem(*value);
    ++v->count;
}
