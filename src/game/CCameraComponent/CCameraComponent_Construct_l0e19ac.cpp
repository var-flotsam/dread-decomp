// CCameraComponent's unit (tools/tu_map.py unit 2691): the component's constructor. Builds the base
// component, two node lists and a keyed id table, two interpolated slots and the camera state, then
// resets both slots to their start values. Names and layouts are placeholders.
#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntVector.h"
#include "game/CComponent.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "game/UnkComponent.h"
#include "game/UnkTU39.h"
#include "types.h"

extern char g_unk_7101cb1390[];
extern char g_unk_7101cb1510[];
extern char g_unk_7101cb1530[];
extern char g_unk_7172a045f0[] __attribute__((visibility("hidden")));

struct UnkStateList_71010e2278;
void fn_71010e7a04(UnkStateList_71010e2278* list, u32 n);  // reserves

struct UnkCameraNodeList_l0e19ac {
    char* vtable;
    u32 count;
    void* head;
    void* tail;
    base::IAllocator* allocator;
    u32 field_0x28;
};

struct UnkCameraComponent_l0e19ac : UnkBaseComponent {
    u64 field_0x40;
    f32 field_0x48;
    f32 field_0x4c;
    UnkCameraNodeList_l0e19ac list_0x50;
    UnkKeyedStrIds ids;  // +0x80
    UnkCameraNodeList_l0e19ac list_0xa8;
    f32 field_0xd8;
    f32 field_0xdc;
    f32 field_0xe0;
    f32 field_0xe4;
    f32 field_0xe8;
    f32 field_0xec;
    u8 slot_0xf0[0xb0];
    f32 field_0x1a0;
    u8 pad_0x1a4[4];
    u8 slot_0x1a8[0xb0];
    f32 field_0x258;
    f32 field_0x25c;
    f32 field_0x260;
    f32 field_0x264;
    u64 field_0x268;
    u8 field_0x270;
    u8 pad_0x271[7];
    f32 field_0x278;
    u8 pad_0x27c[4];
    u8 state[0x9a0];  // +0x280
    u8 field_0xc20;
    f32 field_0xc24;
    u8 field_0xc28;
    u32 field_0xc2c;
    void* field_0xc30;
    void* field_0xc38;
    u32 field_0xc40;
    void* field_0xc48;
};
static_assert(__builtin_offsetof(UnkCameraComponent_l0e19ac, list_0xa8) == 0xa8, "layout");
static_assert(__builtin_offsetof(UnkCameraComponent_l0e19ac, slot_0x1a8) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkCameraComponent_l0e19ac, state) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkCameraComponent_l0e19ac, field_0xc48) == 0xc48, "layout");

void fn_71010e19ac(UnkCameraComponent_l0e19ac* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = reinterpret_cast<void**>(g_unk_7101cb1390 + 0x10);
    self->field_0x40 = 0;
    self->field_0x48 = -1.0f;
    self->field_0x4c = -1.0f;

    self->list_0x50.vtable = g_unk_7101cb1510 + 0x10;
    self->list_0x50.count = 0;
    self->list_0x50.head = nullptr;
    self->list_0x50.tail = nullptr;
    self->list_0x50.allocator = GetDefaultAllocator();
    self->list_0x50.field_0x28 = 0x13;

    self->ids.keys = nullptr;
    self->ids.ids = nullptr;
    self->ids.count = 0;
    self->ids.capacity = 0;
    self->ids.field_0x18 = 10;
    self->ids.field_0x1c = 5;
    self->ids.allocator = GetDefaultAllocator();
    fn_71010e7a04(reinterpret_cast<UnkStateList_71010e2278*>(&self->ids), 10);

    self->list_0xa8.vtable = g_unk_7101cb1530 + 0x10;
    self->list_0xa8.count = 0;
    self->list_0xa8.head = nullptr;
    self->list_0xa8.tail = nullptr;
    self->list_0xa8.allocator = GetDefaultAllocator();
    self->list_0xa8.field_0x28 = 0x13;

    self->field_0xd8 = 45.0f;
    self->field_0xdc = 100.0f;
    self->field_0xe0 = 60000.0f;
    self->field_0xe4 = 45.0f;
    self->field_0xe8 = 0.0f;
    self->field_0xec = 100.0f;
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->slot_0xf0));
    self->field_0x1a0 = 60000.0f;
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->slot_0x1a8));

    self->field_0x258 = 1.0f;
    self->field_0x25c = 1.0f;
    self->field_0x260 = 1.0f;
    self->field_0x264 = -1.0f;
    self->field_0x268 = 0;
    self->field_0x270 = 0;
    self->field_0x278 = 500.0f;
    fn_71009ca9fc(self->state, "CameraComponent", 0xc003f0);
    self->field_0xc20 = 0;
    self->field_0xc24 = -1.0f;
    self->field_0xc28 = 0;
    self->field_0xc2c = 0;
    self->field_0xc30 = nullptr;
    self->field_0xc38 = nullptr;
    self->field_0xc40 = 0;
    self->field_0xc48 = nullptr;
    self->state[0x34] = 1;

    fn_7100030ce0(self->slot_0xf0);
    fn_7100030fc0(self->slot_0xf0, g_unk_7172a045f0, 100.0f);
    fn_7100030ce0(self->slot_0x1a8);
    fn_7100030fc0(self->slot_0x1a8, g_unk_7172a045f0 + 8, 60000.0f);
}
