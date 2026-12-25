// CHecathonPlanktonFXComponent's constructor (tools/tu_map.py; the name from reflection): the base
// constructor (fn_71009f1910), the vtable, a copy of the empty path id at +0x48, a cleared word, the
// intensity at +0x1294, a list (allocation flags 0xf) and no model (+0x12c0), then the
// post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "game/CHecathonPlanktonFXComponent.h"
#include "game/CSceneComponent.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkBreakableTileGroup_b46a2;

struct UnkPlanktonFX_b53 {
    void** vtable;
    u8 pad_0x8[0x40];
    CFilePathStrId path_0x48;
    u32 field_0x50;
    u8 pad_0x54[0x1240];
    f32 intensity;  // 0x1294
    base::global::CRntVector<u64> list_0x1298{0xf};
    void* model;  // 0x12c0
};

void fn_710080ed3c(UnkPlanktonFX_b53* self) {
    fn_71009f1910(reinterpret_cast<UnkBreakableTileGroup_b46a2*>(self));
    self->vtable = reinterpret_cast<void**>(g_unk_7101a74d08 + 0x10);
    new (&self->path_0x48) CFilePathStrId(g_empty_file_path_id);
    self->field_0x50 = 0;
    self->intensity = 0.0f;
    new (&self->list_0x1298) base::global::CRntVector<u64>(0xf);
    self->model = nullptr;
    reinterpret_cast<void (*)(UnkPlanktonFX_b53*)>(self->vtable[3])(self);
}
