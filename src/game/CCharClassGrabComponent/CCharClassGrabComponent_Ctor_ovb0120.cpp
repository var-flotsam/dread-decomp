// CCharClassGrabComponent's unit (tools/tu_map.py unit 1190): the constructor (fn_71007905b8): the base
// constructor fn_71011acd10, the two vtables (at 0 and +0x58), a cleared block with the default allocator
// and flags 0x13, an empty string id at +0x88, all timeline layers (base/global/timeline/TLayers.h, the
// reflected default of oAnimationLayers) at +0x90 and 0x10cc at +0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CCharClassComponent.h"
#include "game/CCharClassGrabComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_71008bca30;

struct UnkCharClassGrab_ovb0120 {
    void** vtable;
    u8 pad_0x8[0x10];
    u64 field_0x18;
    u8 pad_0x20[0x38];
    void** vtable_0x58;
    u32 field_0x60;
    u64 field_0x68;
    u64 field_0x70;
    base::IAllocator* allocator;  // 0x78
    u32 field_0x80;
    u8 pad_0x84[4];
    CStrId sFireCameraFXPreset;
    u32 field_0x90;
};
static_assert(__builtin_offsetof(UnkCharClassGrab_ovb0120, field_0x90) == 0x90, "layout");

void fn_71007905b8(UnkCharClassGrab_ovb0120* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->vtable = &g_unk_7101a6f508[2];
    self->vtable_0x58 = &g_unk_7101a6f558[2];
    self->field_0x60 = 0;
    self->field_0x68 = 0;
    self->field_0x70 = 0;
    self->allocator = GetDefaultAllocator();
    self->field_0x80 = 0x13;
    new (&self->sFireCameraFXPreset) CStrId(g_empty_text, true);
    self->field_0x90 = base::global::timeline::AllLayers().bits;
    self->field_0x18 = 0x10cc;
}
