// CCharClassPickableComponent's unit (tools/tu_map.py unit 1491): the constructor (fn_71009cc968): the
// base constructor fn_71011acd10, the vtable, an empty path at +0x58 and an empty id at +0x60, four
// "Energy Fragment acquired." ids (+0x68 to +0x80), "Tank Unknown" at +0x88, then the vtable's slot
// at +0x18 on itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "game/CCharClassPickableComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkStruct_71008bca30;

struct UnkPickableDef_ovb0090 {
    void** vtable;
    u8 pad_0x8[0x50];
    CFilePathStrId sOnPickFX;
    CStrId sOnPickCaption;
    CStrId sOnPickEnergyFragment1Caption;
    CStrId sOnPickEnergyFragment2Caption;
    CStrId sOnPickEnergyFragment3Caption;
    CStrId sOnPickEnergyFragmentCompleteCaption;
    CStrId sOnPickTankUnknownCaption;

    void vf_0x18() { reinterpret_cast<void (*)(UnkPickableDef_ovb0090*)>(vtable[3])(this); }
};

void fn_71009cc968(UnkPickableDef_ovb0090* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->vtable = g_unk_7101a89160 + 2;
    new (&self->sOnPickFX) CFilePathStrId(g_empty_text, true);
    new (&self->sOnPickCaption) CStrId(g_empty_text, true);
    new (&self->sOnPickEnergyFragment1Caption) CStrId("Energy Fragment acquired.", true);
    new (&self->sOnPickEnergyFragment2Caption) CStrId("Energy Fragment acquired.", true);
    new (&self->sOnPickEnergyFragment3Caption) CStrId("Energy Fragment acquired.", true);
    new (&self->sOnPickEnergyFragmentCompleteCaption) CStrId("Energy Fragment acquired.", true);
    new (&self->sOnPickTankUnknownCaption) CStrId("Tank Unknown", true);
    self->vf_0x18();
}
