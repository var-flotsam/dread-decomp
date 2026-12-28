// CShockWavePoolComponent unit: the component's constructor (base constructor, vtable, the member at
// 0x40, two node lists with the default allocator, cleared fields and float bounds), then the virtual
// at slot 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CComponent.h"
#include "game/CShockWavePoolComponent.h"
#include "game/UnkTU604.h"
#include "types.h"

struct UnkStateObject;

extern void* g_unk_7101a8a9b0[];  // the component's vtable

struct UnkShockWavePoolComponent_l9f85fc {
    void** vtable;
    u8 pad_0x8[0x38];
    u8 field_0x40[0x228];
    void** field_0x268;
    u32 field_0x270;
    void* field_0x278;
    void* field_0x280;
    base::IAllocator* field_0x288;
    u32 field_0x290;
    void* field_0x298;
    bool field_0x2a0;
    bool field_0x2a1;
    bool field_0x2a2;
    bool field_0x2a3;
    bool field_0x2a4;
    bool field_0x2a5;
    bool field_0x2a6;
    void* field_0x2a8;
    u32 field_0x2b0;
    u32 field_0x2b4;
    u32 field_0x2b8;
    bool field_0x2bc;
    u32 field_0x2c0;
    base::IAllocator* field_0x2c8;
    u32 field_0x2d0;
    bool field_0x2d4;
    bool field_0x2d5;
    f32 field_0x2d8;
    f32 field_0x2dc;
    f32 field_0x2e0;
    f32 field_0x2e4;
    u32 field_0x2e8;
    void* field_0x2f0;
    void* field_0x2f8;
    void* field_0x300;
    void* field_0x308;
    bool field_0x310;
    bool field_0x311;
    u8 pad_0x312[0xe];
    u32 field_0x320;
    bool field_0x324;
    void* field_0x328;

    void vf_0x18() { reinterpret_cast<void (*)(UnkShockWavePoolComponent_l9f85fc*)>(vtable[3])(this); }
};
static_assert(__builtin_offsetof(UnkShockWavePoolComponent_l9f85fc, field_0x2d8) == 0x2d8, "layout");
static_assert(__builtin_offsetof(UnkShockWavePoolComponent_l9f85fc, field_0x328) == 0x328, "layout");

void fn_71009f85fc(UnkShockWavePoolComponent_l9f85fc* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a8a9b0 + 2;
    fn_71009f5730(reinterpret_cast<char*>(self->field_0x40));
    self->field_0x268 = g_unk_7101a32680 + 2;
    self->field_0x270 = 0;
    self->field_0x278 = nullptr;
    self->field_0x280 = nullptr;
    self->field_0x288 = GetDefaultAllocator();
    self->field_0x290 = 0x13;
    self->field_0x298 = nullptr;
    self->field_0x2a0 = false;
    self->field_0x2a1 = false;
    self->field_0x2a2 = false;
    self->field_0x2a3 = false;
    self->field_0x2a4 = false;
    self->field_0x2a5 = false;
    self->field_0x2a6 = false;
    self->field_0x2a8 = nullptr;
    self->field_0x2b8 = 10;
    self->field_0x2b0 = 0;
    self->field_0x2b4 = 0;
    self->field_0x2bc = true;
    self->field_0x2c0 = 7;
    self->field_0x2c8 = GetDefaultAllocator();
    self->field_0x2d0 = 0;
    self->field_0x2d4 = false;
    self->field_0x2d5 = true;
    self->field_0x2d8 = __FLT_MAX__;
    self->field_0x2dc = __FLT_MAX__;
    self->field_0x2e0 = -__FLT_MAX__;
    self->field_0x2e4 = -__FLT_MAX__;
    self->field_0x2e8 = 0;
    self->field_0x2f0 = nullptr;
    self->field_0x2f8 = nullptr;
    self->field_0x300 = nullptr;
    self->field_0x308 = nullptr;
    self->field_0x310 = false;
    self->field_0x311 = false;
    self->field_0x320 = 0;
    self->field_0x324 = false;
    self->field_0x328 = nullptr;
    self->vf_0x18();
}
