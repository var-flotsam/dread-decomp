// CCharacterMovement unit: drops the ref-counted handle at +0x398 when it points at the given target.
// Names and layouts are placeholders.
#include "types.h"

struct UnkMovementHandle_97a610 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 refcount;
    void* target;
};

struct UnkMovement_97a610 {
    u8 pad_0x0[0x398];
    UnkMovementHandle_97a610* field_0x398;
};

void fn_710097a610(UnkMovement_97a610* self, void* target) {
    UnkMovementHandle_97a610* h = self->field_0x398;
    if (h && h->target == target) {
        if (h) {
            if (--h->refcount == 0)
                h->vf_0x10();
            self->field_0x398 = nullptr;
        }
    }
}
