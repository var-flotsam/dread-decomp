// CCharClassChozoCommanderXLifeComponent: its constructor (fn_71008ae790). The base constructor
// fn_71008bca30, the vtable, the floats 10 and 0.7 at +0xa4, 3500 at +0x18, then the class-entry pass
// of base::core::CBaseObject (fn_7100023854).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CCharClassLifeComponent.h"
#include "types.h"

struct UnkNode;
extern void* g_unk_7101a7dbf0[];

struct UnkChozoCommanderXLife_8ae790 {
    void** vtable;
    u8 pad_0x8[0x10];
    u64 field_0x18;
    u8 pad_0x20[0x84];
    f32 fTimeToWin;
    f32 fImpactedPlayRate;
};

void fn_71008ae790(UnkChozoCommanderXLife_8ae790* self) {
    fn_71008bca30(self);
    self->vtable = g_unk_7101a7dbf0 + 2;
    self->fTimeToWin = 10.0f;
    self->fImpactedPlayRate = 0.7f;
    self->field_0x18 = 3500;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
