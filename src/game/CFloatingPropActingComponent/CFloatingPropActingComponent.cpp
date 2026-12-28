// Destructor of CFloatingPropActingComponent (the shape of fn_71006bd00c): restore the vtable, destroy
// the string member, drop the counted reference and run the component destructor fn_71010c4194.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/CFloatingPropActingComponent.h"
#include "game/UnkComponent.h"
#include "game_s2/WeakHandle.h"

struct UnkFloatingPropActingComponent : UnkBaseComponent {
    UnkRefObject* field_0x40;
    u8 pad_0x48[0x18];
    base::global::CRntString field_0x60;
};

void CFloatingPropActingComponent_Destroy(UnkFloatingPropActingComponent* self) {
    self->vtable = g_unk_7101a73768 + 2;
    CRntString_Destroy(&self->field_0x60);
    if (UnkRefObject* p = self->field_0x40) {
        if (--p->ref_count == 0)
            p->vf_0x10();
    }
    fn_71010c4194(self);
}
