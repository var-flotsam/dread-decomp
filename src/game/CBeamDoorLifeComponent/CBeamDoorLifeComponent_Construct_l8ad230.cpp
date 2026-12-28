// CBeamDoorLifeComponent unit: constructor. Runs the door shield base constructor, sets the vtable and
// the initial state, then builds the listener at +0x5a8 and calls virtual slot 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CPullOffGrapplePointComponent.h"
#include "game/UnkTU1370.h"
#include "types.h"

struct UnkDoorShieldLifeObj_ovb0001;
void CDoorShieldLifeComponent_Construct(UnkDoorShieldLifeObj_ovb0001* self);

extern void* g_unk_7101a7d738[];

struct __attribute__((packed)) UnkBeamDoorLife_l8ad230 {
    void** vtable;
    u8 pad_0x8[0x48c];
    u32 state;       // 0x494
    f32 time;        // 0x498
    f32 duration;    // 0x49c
    bool field_0x4a0;
    u8 pad_0x4a1[7];
    u8 field_0x4a8[0x100];
    void** field_0x5a8;
    u64 field_0x5b0;
    u64 field_0x5b8;
    u64 field_0x5c0;
    u8 pad_0x5c8[0x0];
};

void fn_71008ad230(UnkBeamDoorLife_l8ad230* self) {
    CDoorShieldLifeComponent_Construct(reinterpret_cast<UnkDoorShieldLifeObj_ovb0001*>(self));
    self->state = 0;
    self->field_0x4a0 = false;
    self->vtable = g_unk_7101a7d738 + 2;
    self->time = 0.0f;
    self->duration = 0.2f;
    fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(self->field_0x4a8));
    self->field_0x5a8 = g_unk_7101a77000 + 2;
    self->field_0x5c0 = 0;
    self->field_0x5b0 = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&self->field_0x5b0) + 0x17) = 0;
    self->field_0x5b8 = 0;
    reinterpret_cast<void (*)(UnkBeamDoorLife_l8ad230*)>(self->vtable[3])(self);
}
