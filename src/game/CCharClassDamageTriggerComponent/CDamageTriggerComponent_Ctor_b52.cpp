// CDamageTriggerComponent unit (tools/tu_map.py unit 1563): its constructor, on the component base
// (fn_71011acd10): the vtable, a flag at +0x58, an empty file-path id at +0x60, string ids at +0x70
// ("") and +0x88 ("Lava Pool"), a flag pair at +0x90, a copy of the global id base::global::CStrId::Empty() at
// +0x98 and cleared words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

// The base constructor, as src/game/CMagnetSurfaceHuskComponent/CMagnetSurfaceHuskComponent_Ctor_b51.cpp
// declares it.
struct UnkStruct_71008bca30;
extern char g_unk_7101a8f020[];

struct UnkDamageTriggerComponent_b52 {
    void* vtable;
    u8 pad_0x8[0x50];
    bool field_0x58;
    StringPoolEntry* path;  // 0x60, a CFilePathStrId
    u32 field_0x68;
    CStrId sDamagePerTime;
    u64 field_0x78;
    u64 field_0x80;
    CStrId sDamageID;
    bool bIgnoreReaction;
    bool bContinuousDamageHit;
    u32 eForceDamageModeHit;
    CStrId field_0x98;
    u32 field_0xa0;
};
static_assert(__builtin_offsetof(UnkDamageTriggerComponent_b52, field_0xa0) == 0xa0, "layout");

void fn_7100a4b100(UnkDamageTriggerComponent_b52* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->field_0x58 = true;
    self->vtable = g_unk_7101a8f020 + 0x10;
    self->path = nullptr;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    self->path = &g_file_path_pool->empty;
    self->field_0x68 = 0;
    new (&self->sDamagePerTime) CStrId("", true);
    self->field_0x78 = 0;
    self->field_0x80 = 0;
    new (&self->sDamageID) CStrId("Lava Pool", true);
    self->bIgnoreReaction = true;
    self->bContinuousDamageHit = false;
    self->eForceDamageModeHit = 0;
    new (&self->field_0x98) CStrId(base::global::CStrId::Empty());
    self->field_0xa0 = 0;
}
