// CFloatingPropActingComponent's deleting destructor (fn_71007e6358): the body of fn_71007e62f0
// (CFloatingPropActingComponent.cpp) followed by operator delete.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/CFloatingPropActingComponent.h"
#include "game/UnkComponent.h"
#include "game_s2/WeakHandle.h"

struct UnkFloatingPropActingComponent_b49a3 : UnkBaseComponent {
    UnkRefObject* field_0x40;
    u8 pad_0x48[0x18];
    base::global::CRntString field_0x60;
};

void CFloatingPropActingComponent_DestroyAndDelete(UnkFloatingPropActingComponent_b49a3* self) {
    self->vtable = g_unk_7101a73768 + 2;
    CRntString_Destroy(&self->field_0x60);
    if (UnkRefObject* p = self->field_0x40) {
        if (--p->ref_count == 0)
            p->vf_0x10();
    }
    fn_71010c4194(self);
    operator delete(self);
}
