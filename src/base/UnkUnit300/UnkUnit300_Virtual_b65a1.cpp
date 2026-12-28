// Unit 300 of tools/tu_map.py (no reflected class): returns what the receiver's own virtual at slot
// 0x48 returns, a three-float vector returned through x8 (its callers fn_7100212794, fn_71002128f4 and
// fn_7100213380 read it as one). The tail call passes x8 through, so this function's own code does not
// show the type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkUnit300Object_b65a1 {
    void** vtable;
};

base::math::Vector3 fn_7100211a84(UnkUnit300Object_b65a1* self) {
    typedef base::math::Vector3 (*Fn)(UnkUnit300Object_b65a1*);
    return reinterpret_cast<Fn>(self->vtable[0x48 / 8])(self);
}
