// CSaveStationUsableComponent unit (tools/tu_map.py): the constructor on the usable base
// (fn_7100a9e244): an empty handle at +0x540 (null, id -1), cleared flags and words, 0.5 and 1.0
// settings, then fn_7100023854 on the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CUsableComponent.h"
#include "types.h"

extern char g_unk_7101a92300[];  // the component's vtable

struct UnkNode;

struct UnkSaveStationUsable_b49a4 {
    char* vtable;
    u8 pad_0x8[0x538];
    void* field_0x540;
    s64 field_0x548;
    bool field_0x550;
    u8 pad_0x551[3];
    f32 field_0x554;
    f32 field_0x558;
    f32 field_0x55c;
    bool field_0x560;
    u8 pad_0x561[3];
    f32 field_0x564;
    bool field_0x568;
};

void fn_7100a8acb8(UnkSaveStationUsable_b49a4* self) {
    fn_7100a9e244(self);
    self->vtable = g_unk_7101a92300 + 0x10;
    self->field_0x540 = nullptr;
    self->field_0x548 = -1;
    self->field_0x550 = false;
    self->field_0x554 = 0.0f;
    self->field_0x558 = 0.0f;
    self->field_0x55c = 0.5f;
    self->field_0x560 = true;
    self->field_0x564 = 1.0f;
    self->field_0x568 = false;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
