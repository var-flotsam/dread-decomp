// CPowerBombMovement's unit: the constructor over the bomb movement base: the vtable, an empty array, cleared
// flags, times and ring points, then its own vf_0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkBombMovement;
void CBombMovement_Construct(UnkBombMovement* self);  // the base constructor

extern void* g_unk_7101a95000[];

struct UnkPowerBombMovement_laaf8c4 {
    void** vtable;
    u8 pad_0x8[0x4b0];
    u64 field_0x4b8;
    u64 field_0x4c0;
    u32 field_0x4c8;
    bool field_0x4cc;
    u32 field_0x4d0;
    base::IAllocator* field_0x4d8;
    bool field_0x4e0;
    f32 field_0x4e4;
    f32 field_0x4e8;
    bool field_0x4ec;
    u8 pad_0x4ed;
    bool field_0x4ee[4];
    // The twelve points' radii and whether each has hit yet.
    f32 radius[12];  // 0x4f4
    bool hit[12];    // 0x524
};
static_assert(__builtin_offsetof(UnkPowerBombMovement_laaf8c4, field_0x4e4) == 0x4e4, "layout");
static_assert(__builtin_offsetof(UnkPowerBombMovement_laaf8c4, radius) == 0x4f4, "layout");

void fn_7100aaf8c4(UnkPowerBombMovement_laaf8c4* self) {
    CBombMovement_Construct(reinterpret_cast<UnkBombMovement*>(self));
    self->vtable = g_unk_7101a95000 + 2;
    self->field_0x4b8 = 0;
    self->field_0x4c0 = 0;
    self->field_0x4c8 = 10;
    self->field_0x4cc = true;
    self->field_0x4d0 = 15;
    self->field_0x4d8 = GetDefaultAllocator();
    self->field_0x4e0 = false;
    self->field_0x4e4 = 0.0f;
    self->field_0x4e8 = 0.0f;
    self->field_0x4ec = false;
    for (bool& flag : self->field_0x4ee)
        flag = false;
    for (int i = 0; i < 12; i++) {
        self->radius[i] = 0.0f;
        self->hit[i] = false;
    }
    reinterpret_cast<void (*)(UnkPowerBombMovement_laaf8c4*)>(self->vtable[3])(self);
}
