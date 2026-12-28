// The Shakernaut AI component's constructor (tools/tu_map.py: the CShakernautAIComponent unit): base
// constructor, vtable, two members constructed out of line, then its state block at +0x14800 (two
// timers at -1, two allocator-backed lists, a cleared range and an id of -1), then a virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CShakernautAIComponent.h"
#include "types.h"

struct UnkShakernautList_b46a2 {
    u32 capacity;
    u8 flag;
    u32 grow;
    base::IAllocator* allocator;
};

struct UnkShakernautAI_b46a2 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    u8 pad_0x8[0x146d0 - 0x8];
    u8 field_0x146d0[0x68];
    u8 field_0x14738[0xc8];
    u32 field_0x14800;
    u8 pad_0x14804[4];
    f32 field_0x14808;
    f32 field_0x1480c;
    f32 field_0x14810[2];
    void* field_0x14818;
    u32 field_0x14820;
    u32 field_0x14824;
    UnkShakernautList_b46a2 list_0x14828;
    void* field_0x14840;
    u32 field_0x14848;
    u32 field_0x1484c;
    UnkShakernautList_b46a2 list_0x14850;
    u8 pad_0x14868[0x14];
    base::math::CVector2D field_0x1487c;
    base::math::CVector2D field_0x14884;
    u8 pad_0x1488c[4];
    u64 field_0x14890;
    s64 field_0x14898;
};

void fn_71006618d8(UnkShakernautAI_b46a2* self);
void fn_71006a41b8(void* member);
void CShakernautPiercingLaserAttack_Construct(void* member);

void fn_71006b21a0(UnkShakernautAI_b46a2* self) {
    fn_71006618d8(self);
    *reinterpret_cast<void**>(self) = g_unk_7101a62f60 + 0x10;
    fn_71006a41b8(self->field_0x146d0);
    CShakernautPiercingLaserAttack_Construct(self->field_0x14738);
    self->field_0x14800 = 1;
    self->field_0x14808 = -1.0f;
    self->field_0x1480c = -1.0f;
    self->field_0x14810[0] = 0.0f;
    self->field_0x14810[1] = 0.0f;
    self->field_0x14818 = nullptr;
    self->field_0x14820 = 0;
    self->field_0x14824 = 0;
    self->list_0x14828.capacity = 0xa;
    self->list_0x14828.flag = 1;
    self->list_0x14828.grow = 0xf;
    self->list_0x14828.allocator = GetDefaultAllocator();
    self->field_0x14840 = nullptr;
    self->field_0x14848 = 0;
    self->field_0x1484c = 0;
    self->list_0x14850.capacity = 0xa;
    self->list_0x14850.flag = 1;
    self->list_0x14850.grow = 0xf;
    self->list_0x14850.allocator = GetDefaultAllocator();
    self->field_0x1487c = {};
    self->field_0x14884 = {};
    self->field_0x14890 = 0;
    self->field_0x14898 = -1;
    self->vf_0x18();
}
