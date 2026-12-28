// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "game/CSceneComponent.h"
#include "game/UnkTU0.h"

struct UnkBreakableTileGroup_b46a2;
extern "C" void fn_71000166c8(void* self, const char* str, bool flag);
extern void* g_unk_7101cb3728[];

struct UnkFXMap_710114dd70 {
    void* field_0x0;  // 0x0
    void* field_0x8;  // 0x8
    u32 field_0x10;  // 0x10
    u32 field_0x14;  // 0x14
    u32 field_0x18;  // 0x18
    u32 field_0x1c;  // 0x1c
    base::IAllocator* field_0x20;  // 0x20
};

struct UnkFXIdList_710114dd70 {
    void** field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
    u8 pad_0xc[0x4];
    void* field_0x10;  // 0x10
    void* field_0x18;  // 0x18
    base::IAllocator* field_0x20;  // 0x20
};

struct UnkFXObject_710114dd70 {
    void** field_0x0;  // 0x0
    u8 pad_0x8[0x40];
    s32 field_0x48;  // 0x48
    float field_0x4c;  // 0x4c
    UnkFXMap_710114dd70 field_0x50;  // 0x50
    UnkFXMap_710114dd70 field_0x78;  // 0x78
    void* field_0xa0;  // 0xa0
    void* field_0xa8;  // 0xa8
    u32 field_0xb0;  // 0xb0
    u8 pad_0xb4[0x4];
    void* field_0xb8;  // 0xb8
    void* field_0xc0;  // 0xc0
    void* field_0xc8;  // 0xc8
    u8 pad_0xd0[0x4];
    float field_0xd4[7];  // 0xd4
    void* field_0xf0;  // 0xf0
    bool field_0xf8;  // 0xf8
    u8 pad_0xf9[0x7];
    void* field_0x100;  // 0x100
    u32 field_0x108;  // 0x108
    s32 field_0x10c;  // 0x10c
    bool field_0x110;  // 0x110
    bool field_0x111;  // 0x111
    u8 pad_0x112[0x2];
    float field_0x114;  // 0x114
    float field_0x118;  // 0x118
    float field_0x11c;  // 0x11c
    float field_0x120;  // 0x120
    float field_0x124[4];  // 0x124
    u8 pad_0x134[0x4];
    void* field_0x138;  // 0x138
    void* field_0x140;  // 0x140
    void* field_0x148;  // 0x148
    u32 field_0x150;  // 0x150
    u8 pad_0x154[0x4];
    void* field_0x158;  // 0x158
    void* field_0x160;  // 0x160
    void* field_0x168;  // 0x168
    void* field_0x170;  // 0x170
    UnkFXIdList_710114dd70 field_0x178;  // 0x178
    u32 field_0x1a0;  // 0x1a0
    u8 pad_0x1a4[0x4];
    void* field_0x1a8;  // 0x1a8
};

// The constructor: the base (fn_71009f1910), then the members' defaults.
void fn_710114dd70(UnkFXObject_710114dd70* self) {
    fn_71009f1910(reinterpret_cast<UnkBreakableTileGroup_b46a2*>(self));
    self->field_0x0 = &g_unk_7101cb3728[2];
    self->field_0x48 = -1;
    self->field_0x4c = 1.0f;
    self->field_0x50.field_0x0 = nullptr;
    self->field_0x50.field_0x8 = nullptr;
    self->field_0x50.field_0x10 = 0;
    self->field_0x50.field_0x14 = 0;
    self->field_0x50.field_0x18 = 10;
    self->field_0x50.field_0x1c = 0x1a;
    self->field_0x50.field_0x20 = GetDefaultAllocator();
    fn_71011579c8(reinterpret_cast<UnkFXList_l1579c8*>(&self->field_0x50), 0x10);
    self->field_0x78.field_0x0 = nullptr;
    self->field_0x78.field_0x8 = nullptr;
    self->field_0x78.field_0x10 = 0;
    self->field_0x78.field_0x14 = 0;
    self->field_0x78.field_0x18 = 10;
    self->field_0x78.field_0x1c = 0xe;
    self->field_0x78.field_0x20 = GetDefaultAllocator();
    self->field_0xa0 = nullptr;
    fn_71000166c8(&self->field_0xa8, g_empty_text, true);
    self->field_0xb0 = 0;
    CStrId_Construct(&self->field_0xb8, g_empty_text, true);
    self->field_0xc0 = nullptr;
    self->field_0xc8 = nullptr;
    self->field_0xd4[0] = 0.0f;
    self->field_0xd4[1] = 0.0f;
    self->field_0xd4[2] = 0.0f;
    self->field_0xd4[3] = 0.0f;
    self->field_0xd4[4] = 0.0f;
    self->field_0xd4[5] = 0.0f;
    self->field_0xd4[6] = 0.0f;
    fn_71000166c8(&self->field_0xf0, g_empty_text, true);
    self->field_0xf8 = true;
    self->field_0x100 = nullptr;
    self->field_0x108 = 0;
    self->field_0x10c = -1;
    self->field_0x110 = false;
    self->field_0x111 = false;
    self->field_0x114 = 1000.0f;
    self->field_0x118 = 400.0f;
    self->field_0x11c = 1000.0f;
    self->field_0x120 = 400.0f;
    self->field_0x124[0] = 0.0f;
    self->field_0x124[1] = 0.0f;
    self->field_0x124[2] = 0.0f;
    self->field_0x124[3] = 0.0f;
    self->field_0x138 = nullptr;
    self->field_0x140 = nullptr;
    self->field_0x148 = nullptr;
    self->field_0x150 = 0;
    self->field_0x158 = nullptr;
    self->field_0x160 = nullptr;
    self->field_0x168 = nullptr;
    self->field_0x170 = nullptr;
    self->field_0x178.field_0x0 = &g_unk_7101cb38a8[2];
    self->field_0x178.field_0x8 = 0;
    self->field_0x178.field_0x10 = nullptr;
    self->field_0x178.field_0x18 = nullptr;
    self->field_0x178.field_0x20 = GetDefaultAllocator();
    self->field_0x1a0 = 0x13;
    self->field_0x1a8 = nullptr;
}
