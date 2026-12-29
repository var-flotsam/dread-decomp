// CMorphBallMovement unit (tools/tu_map.py, the name from reflection): a reflected setter that reads a
// float from its argument, keeps it within [0.1, 1] and stores it at +0x5c of the object at 8; it returns
// an empty reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CMorphBallMovement/CTunableMorphBallMovement.h"
#include "types.h"

using base::reflection::UnkReflValue;

UnkReflValue fn_710094ffe4(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    auto* target = static_cast<CMorphBallMovement::CTunableMorphBallMovement*>(
        reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    const f32* in;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        in = reinterpret_cast<const f32*>(arg->data);
    else
        in = reinterpret_cast<const f32*>(arg);
    f32 v = *in;
    f32 lo = 1.0f < v ? 1.0f : v;
    f32 out = 0.1f;
    if (!(v <= 0.1f))
        out = lo;
    target->field_0x5c = out;
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
