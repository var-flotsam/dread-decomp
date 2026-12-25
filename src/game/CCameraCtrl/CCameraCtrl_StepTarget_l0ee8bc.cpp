// CCameraCtrl (unit 2693): applies a blend time to each object fn_71010e383c hands out for the
// controller's current source, stopping at the first that does not accept more. A negative time
// starts it with no blend.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "game/CCameraCtrl.h"
#include "types.h"

struct UnkCamObject_l0ee8bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40(void* owner);
    virtual void vf_0x48(bool flag, f32 time);
    virtual void vf_0x50();
    virtual void vf_0x58(f32 time);
    virtual bool vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0(f32 value);
};

// The counted weak link to the camera's target.
struct UnkCamSource_l0ee8bc {
    u8 pad_0x0[0x10];
    CCameraComponent* target;  // 0x10
};

struct UnkCamCtrl_l0ee8bc {
    u8 pad_0x0[0x18];
    void* field_0x18;
    u8 pad_0x20[0x90];
    UnkCamSource_l0ee8bc* source;  // 0xb0
};


// The camera object of the controller's target, if it has one.
inline UnkCamObject_l0ee8bc* CurrentObject(const UnkCamCtrl_l0ee8bc* self) {
    if (self->source)
        return reinterpret_cast<UnkCamObject_l0ee8bc*>(fn_71010e383c(self->source->target));
    return reinterpret_cast<UnkCamObject_l0ee8bc*>(fn_71010e383c(nullptr));
}

UnkCamObject_l0ee8bc* fn_71010ee8bc(UnkCamCtrl_l0ee8bc* self, f32 time) {
    f32 blend = !(time < 0.0f) ? time : 0.0f;
    UnkCamObject_l0ee8bc* object = CurrentObject(self);
    while (object) {
        if (time < 0.0f) {
            object->vf_0x40(self->field_0x18);
            object->vf_0x48(true, 0.0f);
            object->vf_0xd0(-1.0f);
        } else {
            object->vf_0x58(blend);
        }
        if (!object->vf_0x60())
            break;
        object = CurrentObject(self);
    }
    return object;
}
