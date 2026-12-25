// The CFXPool::CDefinition unit: takes the first free object of a pool of up to 32 (a bit per object
// in the mask at +0x38), resets it (vf_0x118) and marks it used; null when all are in use. The
// objects are in a growable array at +0x10 read through its out-of-line accessor fn_7100852548.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CPlasmaBeamGun.h"

struct UnkFxPooledObject {
    void** vtable;

    void vf_0x118() { reinterpret_cast<void (*)(UnkFxPooledObject*)>(vtable[0x118 / 8])(this); }
};

struct UnkFxObjectPool {
    u8 pad_0x0[0x10];
    base::global::CRntVector<UnkFxPooledObject*> objects;  // 0x10
    u32 used;                                     // 0x38
};

UnkFxPooledObject* CFXPool_AcquireFreeObject(UnkFxObjectPool* self) {
    if (self->used != 0xffffffff && self->objects.count != 0) {
        u32 i = 0;
        do {
            u32 bit = 1u << i;
            if (!(bit & self->used)) {
                UnkFxPooledObject* object = *fn_7100852548(&self->objects, i);
                object->vf_0x118();
                self->used |= bit;
                return object;
            }
            ++i;
        } while (i < self->objects.count);
    }
    return nullptr;
}
