// In the CChangeStateDoorsLogicAction unit: fn_7100a3a808 constructs the allocator-backed list of
// fn_7100a94384 (CThermalDeviceComponent_Ctor.cpp): all 0x48 bytes cleared, the base vtable
// g_unk_7101a20998, three small defaults and the allocator from fn_7100083990, then its own vtable
// g_unk_7101a33fa0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

#include "base/global/CRntVector.h"

struct UnkDoorsLogicActionList {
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
};

void fn_7100a3a808(UnkDoorsLogicActionList* self) {
    *self = {};
    self->vtable = g_unk_7101a20998 + 2;
    self->field_0x8 = 0;
    self->field_0x10 = 0;
    self->field_0x18 = 10;
    self->field_0x1c = true;
    self->field_0x20 = 15;
    self->field_0x28 = GetDefaultAllocator();
    self->field_0x30 = 0;
    self->vtable = g_unk_7101a33fa0 + 2;
    self->field_0x38 = 0;
}
