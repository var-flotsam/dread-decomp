// Unit 2573: a shot's destructor (the shot CTunableShotManager's copy constructor fn_7100eddc68 builds):
// the path and its resource, the two vectors of counted references, then the counted references.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/UnkDestructors.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntVector.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkRefSlot_b49a3.h"
#include "types.h"

struct UnkShotRecord18_lecc148 {
    UnkRefSlot_b49a3 ref;
    u8 pad_0x8[0x10];
};

struct UnkShotRecord10_lecc148 {
    UnkRefSlot_b49a3 ref;
    u8 pad_0x8[0x8];
};

struct UnkShot_lecc148 {
    void** vtable;
    u8 pad_0x8[0x20];
    UnkRefSlot_b49a3 field_0x28;
    UnkRefSlot_b49a3 field_0x30;
    u8 pad_0x38[0x30];
    UnkRefSlot_b49a3 field_0x68;
    UnkRefSlot_b49a3 field_0x70;
    UnkRefSlot_b49a3 field_0x78;
    u8 pad_0x80[0x78];
    base::global::CRntVector<UnkShotRecord18_lecc148> field_0xf8;
    base::global::CRntVector<UnkShotRecord10_lecc148> field_0x120;
    u8 pad_0x148[0x10];
    base::core::CAssetLink path;  // 0x158
};
static_assert(__builtin_offsetof(UnkShot_lecc148, field_0xf8) == 0xf8, "placeholder layout");
static_assert(__builtin_offsetof(UnkShot_lecc148, path) == 0x158, "placeholder layout");

void fn_7100ecc148(UnkShot_lecc148* self) {
    self->vtable = &g_unk_7101ca9fe0[2];
    fn_7100027044(&self->path);
    if (base::core::CAsset* r = self->path.resource) {
        if (--r->ref_count == 0)
            fn_710001737c(r);
    }
    self->path.ids.path.~CFilePathStrId();
    self->path.ids.id.~CStrId();
    self->field_0x120.Free();
    self->field_0xf8.Free();
    self->field_0x78.~UnkRefSlot_b49a3();
    self->field_0x70.~UnkRefSlot_b49a3();
    self->field_0x68.~UnkRefSlot_b49a3();
    self->field_0x30.~UnkRefSlot_b49a3();
    self->field_0x28.~UnkRefSlot_b49a3();
}
