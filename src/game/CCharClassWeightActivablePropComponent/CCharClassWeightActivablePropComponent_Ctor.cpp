// CCharClassWeightActivablePropComponent: its constructor. The base constructor fn_71011acd10, the vtable,
// a set flag at +0x58 and 0xc1c at +0x18, then the class-entry pass of base::core::CBaseObject
// (fn_7100023854).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CCharClassComponent.h"
#include "types.h"
struct UnkNode;
struct UnkStruct_71008bca30;
extern void* g_unk_7101a97168[];
struct UnkWeightActivablePropComponent {
    void** vtable;
    u8 pad_0x8[0x10];
    u32 field_0x18;
    u8 pad_0x1c[0x3c];
    bool bDeleteOnOpenAnimationFinished;
};
void fn_7100ac8ca0(UnkWeightActivablePropComponent* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->vtable = g_unk_7101a97168 + 2;
    self->bDeleteOnOpenAnimationFinished = true;
    self->field_0x18 = 0xc1c;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
