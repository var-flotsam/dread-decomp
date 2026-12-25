// behaviortree::CGoToPointAction unit: forwards to the virtual at slot 0x570 of the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/behaviortree/CGoToPointAction.h"
#include "types.h"

struct UnkGoToPoint_l380a04 {
    void** vtable;
};

// Six integer arguments: the tail call's scratch register is the one after them. The slot's base
// implementation (fn_710110f4f4) reads five, so the real parameter list is not settled.
void fn_7100380a04(UnkGoToPoint_l380a04* self, u64 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6) {
    typedef void (*Fn)(UnkGoToPoint_l380a04*, u64, u64, u64, u64, u64, u64);
    reinterpret_cast<Fn>(self->vtable[0x570 / 8])(self, a1, a2, a3, a4, a5, a6);
}
