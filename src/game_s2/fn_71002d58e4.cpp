// Forwards `dt` to virtual slot 0x70 of the object behind +0x38, then of each child in the array at +0xa0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkTarget.h"
#include "types.h"

struct UnkParent_71002d58e4;

struct UnkTargetRef {
    UnkTarget* target;
};

// A child: slot 0x70 takes the time step.
class UnkChild_l2d58e4 {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70(float dt);
};

struct UnkParent_71002d58e4 {
    u8 pad_0x0[0x38];
    UnkTargetRef* field_0x38;
    u8 pad_0x40[0x60];
    UnkChild_l2d58e4** children;
    u32 count;
};

void fn_71002d58e4(UnkParent_71002d58e4* self, const float* dt) {
    UnkTarget* target = self->field_0x38->target;
    reinterpret_cast<void (*)(UnkTarget*, UnkParent_71002d58e4*, u32, const float*)>(target->vtable[0x70 / 8])(target, self, 0, dt);
    UnkChild_l2d58e4** end = self->children + self->count;
    for (UnkChild_l2d58e4** p = self->children; p != end; ++p)
        (*p)->vf_0x70(*dt);
}
