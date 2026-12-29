// CHecathonAIComponent unit (tools/tu_map.py, the name from reflection): the constructor. The base AI
// component's constructor (fn_710036932c), the class's vtable (0x7101a4f7f0), then its own state from
// +0x146c8: a pair of 1.0 scales, two allocator-backed lists (the 0x48-byte object of
// src/game/CAIComponent/UnkAIDeviceList.cpp, base vtable 0x7101a20998, final 0x7101a20950) and two
// cleared runs, then the virtual at slot 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CHecathonAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkComponent_71004076e4;
struct WeakHandle;

struct UnkHecathonList_b55 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u32 field_0x18;
    bool field_0x1c;
    u32 field_0x20;
    base::IAllocator* field_0x28;
    u32 field_0x30;
    u64 field_0x38;
    u64 field_0x40;

    void Construct() {
        vtable = g_unk_7101a20998 + 2;
        field_0x8 = 0;
        field_0x10 = 0;
        field_0x18 = 10;
        field_0x1c = true;
        field_0x20 = 15;
        field_0x28 = GetDefaultAllocator();
        field_0x30 = 0;
        vtable = g_unk_7101a20950 + 2;
        field_0x38 = 0;
    }
};

// The state at +0x146c8 (offsets relative to it).
struct UnkHecathonState_b55 {
    f32 scale[2];
    u8 pad_0x8[8];
    UnkHecathonList_b55 list0;  // 0x10
    UnkHecathonList_b55 list1;  // 0x58
};

struct UnkHecathonStateOwner_b55 {
    u8 pad_0x0[0x146c8];
    UnkHecathonState_b55 field_0x146c8;
};

struct UnkHecathonAI_b55 {
    void** vtable;
    u8 pad_0x8[0x14788 - 0x8];
    base::math::CVector3D field_0x14788;
    bool field_0x14794;
    u8 pad_0x14795[0x147d8 - 0x14795];
    WeakHandle* field_0x147d8;
    WeakHandle* field_0x147e0;
};
static_assert(__builtin_offsetof(UnkHecathonAI_b55, field_0x147d8) == 0x147d8, "layout");

void fn_71005abd7c(UnkHecathonAI_b55* self) {
    UnkHecathonState_b55* state =
        &reinterpret_cast<UnkHecathonStateOwner_b55*>(self)->field_0x146c8;
    fn_710036932c(reinterpret_cast<UnkComponent_71004076e4*>(self));
    self->vtable = g_unk_7101a4f7f0 + 2;
    state->scale[0] = 1.0f;
    state->scale[1] = 1.0f;
    state->list0.Construct();
    state->list1.Construct();
    self->field_0x14788 = {0.0f, 0.0f, 0.0f};
    self->field_0x14794 = false;
    self->field_0x147d8 = nullptr;
    self->field_0x147e0 = nullptr;
    reinterpret_cast<void (*)(UnkHecathonAI_b55*)>(self->vtable[3])(self);
}
