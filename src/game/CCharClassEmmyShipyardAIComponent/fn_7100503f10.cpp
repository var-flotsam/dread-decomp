// Constructor of a node: runs its base constructor, sets the vtable, initialises its fields and
// names its string ids, then runs the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_503f10 {
    void** vtable;
    u8 pad_0x8[0x5f8];
    u16 field_0x600;
    u8 field_0x602;
    u8 pad_0x603[0x5];
    CStrId field_0x608;
};

void fn_710051eaa0(UnkNode_503f10*);
extern void* g_unk_7101a46dc8[];

void fn_7100503f10(UnkNode_503f10* self) {
    fn_710051eaa0(self);
    self->vtable = &g_unk_7101a46dc8[2];
    self->field_0x600 = 256;
    self->field_0x602 = 1;
    self->field_0x608.ReleaseAndTake(CStrId("CurrentScenario.OnEmmyShipyardAbilityObtained", true));
    reinterpret_cast<void (*)(UnkNode_503f10*)>(self->vtable[3])(self);
}
