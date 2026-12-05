#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/UnkTU0.h"
#include "base/UnkPooledStrId.h"

struct UnkWaterPoolComponent_b53;
void fn_71009000bc(UnkWaterPoolComponent_b53* object);
extern void* g_unk_7101a80778[];

// The 8-byte member at the end of the component, built by fn_71008fd1e0.
struct Unk2_71008fbb64 {
    void* field_0x0;  // 0x0
};
void fn_71008fd1e0(Unk2_71008fbb64* self);

struct Unk0_71008fbb64 {
    bool field_0x0;  // 0x0
    bool field_0x1;  // 0x1
};

struct UnkLavaPoolComponent_71008fbb64 {
    void** field_0x0;                    // 0x0 (the vtable)
    u8 pad_0x8[0xad4];
    u32 field_0xadc;                     // 0xadc
    u8 pad_0xae0[1];
    bool field_0xae1;                    // 0xae1
    u8 pad_0xae2[7];
    bool field_0xae9;                    // 0xae9
    u8 pad_0xaea[0x8a];
    u32 field_0xb74;                     // 0xb74
    base::global::CStrId field_0xb78;  // 0xb78
    u8 pad_0xb80[0x60];
    bool field_0xbe0;                    // 0xbe0
    u8 pad_0xbe1[0xaf];
    u32 field_0xc90[5];                  // 0xc90
    u8 pad_0xca4[4];
    void* field_0xca8;                   // 0xca8
    bool field_0xcb0;                    // 0xcb0
    Unk0_71008fbb64 field_0xcb1;  // 0xcb1
    u8 pad_0xcb3[1];
    u32 field_0xcb4;                     // 0xcb4
    u8 pad_0xcb8[4];
    float field_0xcbc;                   // 0xcbc
    u8 pad_0xcc0[8];
    Unk2_71008fbb64 field_0xcc8;       // 0xcc8
};

void fn_71008fbb64(UnkLavaPoolComponent_71008fbb64* self) {
    fn_71009000bc(reinterpret_cast<UnkWaterPoolComponent_b53*>(self));
    self->field_0x0 = &g_unk_7101a80778[2];
    self->field_0xc90[0] = 0;
    self->field_0xc90[1] = 0;
    self->field_0xc90[2] = 0;
    self->field_0xc90[3] = 0;
    self->field_0xc90[4] = 0;
    self->field_0xca8 = nullptr;
    fn_71008fd1e0(&self->field_0xcc8);
    self->field_0xb78.ReleaseAndTake(base::global::CStrId("Lava Pool", true));
    self->field_0xb74 = 0x100000;
    self->field_0xae1 = true;
    self->field_0xbe0 = true;
    self->field_0xae9 = true;
    self->field_0xcbc = 2.0f;
    self->field_0xadc = 2;
    self->field_0xcb0 = false;
    self->field_0xcb1 = Unk0_71008fbb64();
    self->field_0xcb4 = 0;
}
