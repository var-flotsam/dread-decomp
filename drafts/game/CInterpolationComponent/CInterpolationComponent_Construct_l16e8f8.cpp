// CInterpolationComponent: its constructor (fn_710116e8f8). The component base constructor, cleared
// fields, a few ones and floats at +0x60..+0x78, the vtable, then the class-entry pass of
// base::core::CBaseObject.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CComponent.h"
#include "types.h"

struct UnkStateObject;
struct UnkNode;
extern void* g_unk_7101cb4388[];

// Note: field_0x7c as u64 pads to 0x80 here; it must sit at 0x7c (packed or split) for the layout.
struct UnkInterpolationComponent {
    void** vtable;
    u8 pad_0x8[0x38];
    u64 field_0x40;
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    u32 field_0x64;
    f32 field_0x68;
    u32 field_0x6c;
    u32 field_0x70;
    f32 field_0x74;
    f32 field_0x78;
    u64 field_0x7c;
    u32 field_0x84;
    void* field_0x88;
    bool field_0x90;
};

void fn_710116e8f8(UnkInterpolationComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->field_0x7c = 0;
    self->field_0x88 = nullptr;
    self->field_0x40 = 0;
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x84 = 0;
    self->field_0x90 = false;
    self->vtable = g_unk_7101cb4388 + 2;
    self->field_0x60 = 1;
    self->field_0x64 = 1;
    self->field_0x68 = 1.0f;
    self->field_0x6c = 1;
    self->field_0x78 = -1.0f;
    self->field_0x70 = 1;
    self->field_0x74 = 1.0f;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
