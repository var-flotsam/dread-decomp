// CStandaloneFXComponent (unit 1274): setting the effect's path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "game/CActorComponent.h"
#include "game/CStandaloneFXComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU2739.h"

using base::global::CFilePathStrId;

struct UnkStandaloneFxPath;

struct UnkStandaloneFxOwner {
    u8 unk_0x0[0x40];
    u32 field_0x40;
};

struct UnkStandaloneFx {
    UnkStandaloneFxOwner* owner;  // 0x0
    CFilePathStrId path;          // 0x8
    u8 unk_0x10[0x28];
    void* field_0x38;             // the effect the model manager holds for it
};

static inline UnkModelManager* GetManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

void fn_7100811e18(UnkStandaloneFx* self, const UnkStandaloneFxPath* path_) {
    const CFilePathStrId* path = reinterpret_cast<const CFilePathStrId*>(path_);
    if (self->path.data == path->data) return;
    if (self->field_0x38) {
        fn_71011a91c4(GetManager(), self->field_0x38, self->owner->field_0x40);
        self->field_0x38 = nullptr;
    }
    self->path = *path;
    if (self->path.data != &g_file_path_pool->empty && fn_710024fbc8(self->owner)) fn_7100811f28(self);
}
