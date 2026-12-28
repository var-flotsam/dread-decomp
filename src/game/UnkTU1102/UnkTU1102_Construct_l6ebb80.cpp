// UnkTU1102 unit: constructor of the parasite AI component. Runs the behaviour-tree base constructor,
// sets the vtable and the members from +0x146d0, then calls vtable slot 3 on itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/UnkTU1102.h"
#include "types.h"

struct UnkArray_l6ebb80 {
    void* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u64 field_0x10 = 0;
    u32 step = 10;
    u32 flags = 0xe;
    base::IAllocator* allocator = GetDefaultAllocator();
};

struct UnkParasiteAI_l6ebb80 {
    void** vtable;
    u8 pad_0x8[0x146d0 - 0x8];
    u64 field_0x146d0;
    u64 field_0x146d8;
    u8 pad_0x146e0[8];
    bool field_0x146e8;
    u8 field_0x146e9[4];
    u8 pad_0x146ed[3];
    u64 field_0x146f0;
    u64 field_0x146f8;
    u64 field_0x14700;
    f32 field_0x14708;
    f32 field_0x1470c;
    u64 field_0x14710;
    u64 field_0x14718;
    u8 field_0x14720;
    u8 pad_0x14721[7];
    u64 field_0x14728;
    u64 field_0x14730;
    u32 field_0x14738;
    u8 pad_0x1473c[4];
    base::global::CRntVector<void*> field_0x14740;
    UnkArray_l6ebb80 field_0x14768;
    u64 field_0x14790;
    u64 field_0x14798;
    u64 field_0x147a0;
    u32 field_0x147a8;
    u8 pad_0x147ac[4];
    u64 field_0x147b0;
    u16 field_0x147b8;
};
static_assert(__builtin_offsetof(UnkParasiteAI_l6ebb80, field_0x14740) == 0x14740, "layout");
static_assert(__builtin_offsetof(UnkParasiteAI_l6ebb80, field_0x14768) == 0x14768, "layout");

void fn_71006ebb80(UnkParasiteAI_l6ebb80* self) {
    fn_710036932c(reinterpret_cast<UnkComponent_71004076e4*>(self));
    self->vtable = &g_unk_7101a6a1c8[2];
    self->field_0x146d0 = 0;
    self->field_0x146d8 = 0;
    self->field_0x146e8 = true;
    self->field_0x146e9[0] = 0;
    self->field_0x146e9[1] = 0;
    self->field_0x146e9[2] = 0;
    self->field_0x146e9[3] = 0;
    self->field_0x146f0 = 0;
    self->field_0x146f8 = 0;
    self->field_0x14700 = 0;
    self->field_0x14708 = 0.0f;
    self->field_0x1470c = -1.0f;
    self->field_0x14710 = 0;
    self->field_0x14718 = 0;
    self->field_0x14720 = 0;
    self->field_0x14728 = 0;
    self->field_0x14730 = 0;
    self->field_0x14738 = 0;
    new (&self->field_0x14740) base::global::CRntVector<void*>(0xf);
    new (&self->field_0x14768) UnkArray_l6ebb80;
    self->field_0x14790 = 0;
    self->field_0x14798 = 0;
    self->field_0x147a0 = 0;
    self->field_0x147a8 = 0;
    self->field_0x147b0 = 0;
    self->field_0x147b8 = 0;
    reinterpret_cast<void (*)(UnkParasiteAI_l6ebb80*)>(self->vtable[3])(self);
}
