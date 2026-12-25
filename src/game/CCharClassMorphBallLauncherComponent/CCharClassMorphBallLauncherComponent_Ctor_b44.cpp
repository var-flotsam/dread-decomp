// CCharClassMorphBallLauncherComponent (tools/tu_map.py; the name from reflection): the
// constructor. The base constructor fn_71011acd10, the vtable, cleared fields, a copy of the empty
// string id (base::global::CStrId::Empty()) at +0x70, then the vtable's slot at +0x18 on itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "types.h"

struct UnkStruct_71008bca30;
extern void* g_unk_7101a7bd50[];  // the class's vtable

struct UnkMorphBallLauncherDef_b44a2 {
    void** vtable;
    u8 pad_0x8[0x50];
    u64 field_0x58;
    u64 field_0x60;
    u32 field_0x68;
    u32 pad_0x6c;
    base::global::CStrId sCannonActionPlayRateEasingFunction;
};

void fn_7100885304(UnkMorphBallLauncherDef_b44a2* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->vtable = g_unk_7101a7bd50 + 2;
    self->field_0x68 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    new (&self->sCannonActionPlayRateEasingFunction) base::global::CStrId(base::global::CStrId::Empty());
    reinterpret_cast<void (*)(UnkMorphBallLauncherDef_b44a2*)>(self->vtable[3])(self);
}
