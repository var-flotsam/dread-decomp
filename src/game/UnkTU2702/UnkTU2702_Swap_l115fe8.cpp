// Unit 2702: the swap of two std::function objects (an out-of-line instance of std::function::swap): objects
// held in the local buffer are cloned across, others only exchange their pointers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoundFunction.h"
#include "types.h"

struct UnkFunction_l115fe8 {
    alignas(16) u8 buffer[0x20];
    UnkBoundCallableBase* callable;  // 0x20

    UnkBoundCallableBase* Local() { return reinterpret_cast<UnkBoundCallableBase*>(this); }
};

void fn_7101115fe8(UnkFunction_l115fe8* self, UnkFunction_l115fe8* other) {
    if (other == self)
        return;
    if ((void*)self->callable == self->buffer && (void*)other->callable == other->buffer) {
        alignas(16) u8 temp[0x20];
        UnkBoundCallableBase* t = reinterpret_cast<UnkBoundCallableBase*>(temp);
        self->callable->vf_0x18(t);
        self->callable->Destroy();
        self->callable = nullptr;
        other->callable->vf_0x18(self->Local());
        other->callable->Destroy();
        other->callable = nullptr;
        self->callable = self->Local();
        t->vf_0x18(other->Local());
        t->Destroy();
        other->callable = other->Local();
    } else if ((void*)self->callable == self->buffer) {
        self->callable->vf_0x18(other->Local());
        self->callable->Destroy();
        self->callable = other->callable;
        other->callable = other->Local();
    } else if ((void*)other->callable == other->buffer) {
        other->callable->vf_0x18(self->Local());
        other->callable->Destroy();
        other->callable = self->callable;
        self->callable = self->Local();
    } else {
        UnkBoundCallableBase* tmp = self->callable;
        self->callable = other->callable;
        other->callable = tmp;
    }
}
