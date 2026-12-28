// Constructor of a component: runs the base constructor, then builds three empty arrays (flags 0xf),
// four vectors and two words, and two embedded objects (each sets its own vtable, then the final one's) before
// finishing with the vtable's slot at +0x18 on itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkRenderItemPair_b64a2.h"
#include "game/UnkTU341.h"
#include "game/UnkTU441.h"
#include "types.h"

struct UnkComponent_71004076e4 {
    void** vtable;
    u8 pad_0x8[0x146c8];
    void* field_0x146d0;
    u32 field_0x146d8;
    u32 field_0x146dc;
    u32 field_0x146e0;
    bool field_0x146e4;
    u32 field_0x146e8;
    void* field_0x146f0;
    bool field_0x146f8;
    base::math::CVector3D field_0x146fc;
    base::math::CVector3D field_0x14708;
    base::math::CVector3D field_0x14714;
    base::math::CVector3D field_0x14720;
    f32 field_0x1472c;
    u32 field_0x14730;
    UnkRenderItemPair_b64a2 field_0x14738;
    u8 pad_0x14748[8];
    void** field_0x14750;
    void* field_0x14758;
    u32 field_0x14760;
    u32 field_0x14764;
    u32 field_0x14768;
    bool field_0x1476c;
    u32 field_0x14770;
    void* field_0x14778;
    u32 field_0x14780;
    base::CountedRef field_0x14788;
    void** field_0x14790;
    void* field_0x14798;
    u32 field_0x147a0;
    u32 field_0x147a4;
    u32 field_0x147a8;
    bool field_0x147ac;
    u32 field_0x147b0;
    void* field_0x147b8;
    u32 field_0x147c0;
    base::CountedRef field_0x147c8;
    bool field_0x147d0;
};
static_assert(__builtin_offsetof(UnkComponent_71004076e4, field_0x14738) == 0x14738, "layout");
static_assert(__builtin_offsetof(UnkComponent_71004076e4, field_0x147d0) == 0x147d0, "layout");

void* fn_7100083990_alloc();

void fn_71004076e4(UnkComponent_71004076e4* self) {
    fn_710036932c(self);
    self->vtable = g_unk_7101a337d8 + 2;
    self->field_0x146d0 = nullptr;
    self->field_0x146d8 = 0;
    self->field_0x146dc = 0;
    self->field_0x146e0 = 10;
    self->field_0x146e4 = true;
    self->field_0x146e8 = 0xf;
    self->field_0x146f0 = fn_7100083990_alloc();
    self->field_0x146f8 = false;
    self->field_0x146fc = {};
    self->field_0x14708 = {};
    self->field_0x14714 = {};
    self->field_0x14720 = {};
    self->field_0x1472c = 0.0f;
    self->field_0x14730 = 0x7fffffff;
    fn_710035d4e0(&self->field_0x14738);
    void** vtable_a = g_unk_7101a20998 + 2;
    self->field_0x14750 = vtable_a;
    self->field_0x14758 = nullptr;
    self->field_0x14760 = 0;
    self->field_0x14764 = 0;
    self->field_0x14768 = 10;
    self->field_0x1476c = true;
    self->field_0x14770 = 0xf;
    void* alloc_b = fn_7100083990_alloc();
    void** vtable_b = g_unk_7101a33fa0 + 2;
    self->field_0x14750 = vtable_b;
    self->field_0x14778 = alloc_b;
    self->field_0x14780 = 0;
    self->field_0x14788.ptr = nullptr;
    self->field_0x14790 = vtable_a;
    self->field_0x14798 = nullptr;
    self->field_0x147a0 = 0;
    self->field_0x147a4 = 0;
    self->field_0x147a8 = 10;
    self->field_0x147ac = true;
    self->field_0x147b0 = 0xf;
    void* alloc_c = fn_7100083990_alloc();
    self->field_0x147b8 = alloc_c;
    self->field_0x147c0 = 0;
    self->field_0x14790 = vtable_b;
    self->field_0x147c8.ptr = nullptr;
    self->field_0x147d0 = false;
    reinterpret_cast<void (*)(UnkComponent_71004076e4*)>(self->vtable[3])(self);
}
