// CCameraComponent's unit (tools/tu_map.py unit 2691): the component's constructor. Builds the base
// component, two node lists and a keyed id table, two interpolated slots and the camera state, then
// resets both slots to their start values. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CCameraComponent.h"
#include "game/CComponent.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "game/UnkTU39.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

// An empty list: its virtual table, no nodes, the default allocator and the flags its nodes are allocated with.
template <class T>
static inline void InitList(base::LinkedList<T>* list, char* vtable) {
    *reinterpret_cast<char**>(list) = vtable + 0x10;
    list->count = 0;
    list->first = nullptr;
    list->last = nullptr;
    list->allocator = GetDefaultAllocator();
    list->allocation_flags = 0x13;
}

void fn_71010e19ac(CCameraComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    *reinterpret_cast<char**>(self) = g_unk_7101cb1390 + 0x10;
    self->field_0x40 = nullptr;
    self->field_0x48 = -1.0f;
    self->field_0x4c = -1.0f;

    InitList(&self->field_0x50, g_unk_7101cb1510);

    self->field_0x80.values = nullptr;
    self->field_0x80.keys = nullptr;
    self->field_0x80.count = 0;
    self->field_0x80.capacity = 0;
    self->field_0x80.step = 10;
    self->field_0x80.flags = 5;
    self->field_0x80.allocator = GetDefaultAllocator();
    fn_71010e7a04(&self->field_0x80, 10);

    InitList(&self->field_0xa8, g_unk_7101cb1530);

    self->field_0xd8 = 45.0f;
    self->field_0xdc = 100.0f;
    self->field_0xe0 = 60000.0f;
    self->field_0xe4 = 45.0f;
    self->field_0xe8 = 0.0f;
    self->fDefaultNear = 100.0f;
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->field_0xf0));
    self->fDefaultFar = 60000.0f;
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->field_0x1a8));

    self->fDefaultInterp = 1.0f;
    self->fCurrentInterp = 1.0f;
    self->field_0x260 = 1.0f;
    self->fCurrentInterpChangeSpeed = -1.0f;
    self->field_0x268 = 0.0f;
    self->field_0x26c = 0.0f;
    self->field_0x270 = false;
    self->field_0x278 = 500.0f;
    fn_71009ca9fc(&self->field_0x280, "CameraComponent", 0xc003f0);
    self->bIgnoreSlomo = false;
    self->field_0xc24 = -1.0f;
    self->field_0xc28 = false;
    self->field_0xc2c = 0;
    self->field_0xc30 = nullptr;
    self->field_0xc38 = nullptr;
    self->field_0xc40 = 0.0f;
    self->field_0xc48 = nullptr;
    self->field_0x280.heard_while_paused = true;

    fn_7100030ce0(&self->field_0xf0);
    fn_7100030fc0(&self->field_0xf0, g_unk_7172a045f0, 100.0f);
    fn_7100030ce0(&self->field_0x1a8);
    fn_7100030fc0(&self->field_0x1a8, g_unk_7172a045f0 + 8, 60000.0f);
}
