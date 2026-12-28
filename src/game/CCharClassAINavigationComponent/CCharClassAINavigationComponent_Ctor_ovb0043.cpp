// CCharClassAINavigationComponent's unit (tools/tu_map.py): the constructor (fn_71006f7a78).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CCharClassComponent.h"
#include "types.h"

struct UnkStruct_71008bca30;
struct UnkNode;
extern void* g_unk_7101a6b7a0[];

struct UnkAINavigationComponent_ovb0043 {
    void** vtable;
    u8 pad_0x8[0x10];
    u64 field_0x18;
    u8 pad_0x20[0x38];
    u32 eFollowPathRotationMode;
    f32 field_0x5c;
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    bool field_0x74;
    u8 pad_0x75[3];
    f32 field_0x78;
};

// The constructor: the base (fn_71011acd10), the vtable and the tunable defaults, then fn_7100023854.
void fn_71006f7a78(UnkAINavigationComponent_ovb0043* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->vtable = g_unk_7101a6b7a0 + 2;
    self->eFollowPathRotationMode = 0;
    self->field_0x5c = 150.0f;
    self->field_0x60 = 1.0f;
    self->field_0x64 = 25.0f;
    self->field_0x68 = 120.0f;
    self->field_0x6c = 3.0f;
    self->field_0x70 = 0.5f;
    self->field_0x74 = false;
    self->field_0x78 = 10.0f;
    self->field_0x18 = 0x109a;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
