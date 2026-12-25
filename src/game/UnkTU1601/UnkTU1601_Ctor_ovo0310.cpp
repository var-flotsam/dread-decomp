// CThermalDeviceComponent's unit (unit 1601): the component's constructor. The base constructor runs, the
// device list (a base::global::CRntVector written as flat members) is emptied with step 10 and flags 0xf, the five
// ids start empty, and the component's vf_0x18 finishes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CUsableComponent.h"
#include "game/UnkTU1601.h"
#include "types.h"

using base::global::CStrId;

struct UnkCallbackSetElem_7101a33fa0;

struct UnkThermalComp_b0237_a946ec {
    void** vtable;
    u8 pad_0x8[0x540];
    UnkCallbackSetElem_7101a33fa0* devices_data;  // 0x548
    u32 devices_count;
    u32 devices_capacity;
    u32 devices_step;
    bool devices_grow;
    u32 devices_flags;
    base::IAllocator* devices_allocator;
    CStrId id_0x570;
    CStrId id_0x578;
    CStrId id_0x580;
    CStrId id_0x588;
    CStrId id_0x590;
    u32 field_0x598;
    u8 pad_0x59c[1];
    u8 field_0x59d;
};
static_assert(__builtin_offsetof(UnkThermalComp_b0237_a946ec, id_0x570) == 0x570, "UnkThermalComp_b0237_a946ec layout");

void fn_7100a946ec(UnkThermalComp_b0237_a946ec* self) {
    fn_7100a9e244(self);
    self->devices_data = nullptr;
    self->devices_step = 10;
    self->devices_count = 0;
    self->devices_capacity = 0;
    self->vtable = g_unk_7101a92ed0 + 2;
    self->devices_grow = true;
    self->devices_flags = 15;
    self->devices_allocator = GetDefaultAllocator();
    new (&self->id_0x570) CStrId(base::global::CStrId::Empty());
    new (&self->id_0x578) CStrId(base::global::CStrId::Empty());
    new (&self->id_0x580) CStrId(base::global::CStrId::Empty());
    new (&self->id_0x588) CStrId(base::global::CStrId::Empty());
    new (&self->id_0x590) CStrId(base::global::CStrId::Empty());
    self->field_0x598 = 0;
    self->field_0x59d = 0;
    reinterpret_cast<void (*)(UnkThermalComp_b0237_a946ec*)>(self->vtable[3])(self);
}
