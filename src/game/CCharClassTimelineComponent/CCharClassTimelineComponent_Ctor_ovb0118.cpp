// CCharClassTimelineComponent's unit (tools/tu_map.py): the constructor (fn_7100797234): the base
// constructor fn_71011acd10, the vtable, a cleared word at +0x58, an empty id at +0x60 and the word
// after it, then the enum default zero (a guarded static) at +0x70.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassComponent.h"
#include "types.h"


struct UnkStruct_71008bca30;
extern void* g_unk_7101a6f8a0[];  // the class's vtable

struct UnkCharClassTimeline_ovb0118 {
    void** vtable;
    u8 pad_0x8[0x50];
    u32 eNextPolicy;
    base::global::CStrId id;  // 0x60: an empty string id
    u64 field_0x68;
    u32 field_0x70;
};

void fn_7100797234(UnkCharClassTimeline_ovb0118* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->vtable = g_unk_7101a6f8a0 + 2;
    self->eNextPolicy = 0;
    self->id.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id.data = &g_string_pool->empty;
    self->field_0x68 = 0;
    self->field_0x70 = base::global::timeline::NoLayers().bits;
}
