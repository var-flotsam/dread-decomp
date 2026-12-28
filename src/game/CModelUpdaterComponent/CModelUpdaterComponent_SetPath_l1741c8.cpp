// CModelUpdaterComponent unit: sets the updater's model path and, when it is not empty, drops the
// loaded model and loads the one at that path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPool;

// The loaded model: its render item at +8.
struct UnkLoadedModel_l1741c8 {
    u8 pad_0x0[0x8];
    u8 item[0x8];  // 0x8
};

struct UnkModelUpdaterPath_l1741c8 {
    u8 pad_0x0[0x40];
    u32 layer;  // 0x40
    u8 pad_0x44[0x4];
    CFilePathStrId loaded_path;  // 0x48
    UnkLoadedModel_l1741c8* model;  // 0x50
    CFilePathStrId path;  // 0x58
};

// Releases the id in two steps (the original reloads it after the decrement) and leaves the empty one.
static inline void ResetPath(CFilePathStrId& path) {
    if (StringPool* pool = g_file_path_pool) {
        if (path.data && path.data != &pool->empty) {
            --path.data->ref_count;
            if (path.data->ref_count == 0) {
                StringPool_Release(pool, path.data);
                pool = g_file_path_pool;
            }
        }
        path.data = &pool->empty;
    }
}

void fn_71011741c8(UnkModelUpdaterPath_l1741c8* self, const CFilePathStrId& path) {
    self->path = path;
    if (self->path.data == &g_file_path_pool->empty)
        return;
    ++path.data->reads;
    const base::global::CRntString* text = &path.data->string;
    if (self->model) {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(self->model->item),
                      self->layer);
        ResetPath(self->loaded_path);
        self->model = nullptr;
    }
    fn_7101171a08(reinterpret_cast<UnkModelUpdater_ovb0032*>(self), text, &g_empty_rnt_string);
}
