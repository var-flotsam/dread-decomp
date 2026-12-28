// GUI::CSlotInfoComposition unit: forwards its argument to the object's virtual at slot 0x20 with a false flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "types.h"

struct UnkSlotInfoTarget_b7b4f0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(void* arg, bool flag, void* extra);
};

void fn_7100b7b4f0(UnkSlotInfoTarget_b7b4f0* self, UnkNoArg, void* arg, void* extra) {
    self->vf_0x20(arg, false, extra);
}
