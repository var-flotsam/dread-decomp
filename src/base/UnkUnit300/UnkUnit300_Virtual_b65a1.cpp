// Unit 300 of tools/tu_map.py (no reflected class): returns what the receiver's own virtual at slot
// 0x48 returns, a position (three floats, returned in s0-s2: fn_7100212794 reads it there). Names are
// placeholders.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkUnit300Object_b65a1 {
    void** vtable;
};

base::math::Vector3 fn_7100211a84(UnkUnit300Object_b65a1* self) {
    typedef base::math::Vector3 (*Fn)(UnkUnit300Object_b65a1*);
    return reinterpret_cast<Fn>(self->vtable[0x48 / 8])(self);
}
