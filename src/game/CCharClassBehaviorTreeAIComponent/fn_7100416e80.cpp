// Destructor of an unidentified class: if its file-path id at 0x500 is set, unregisters it from
// a lazily created manager, resets it to a shared global id, releases it, then runs the base
// class destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "game/UnkPathRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

void fn_7100db3f24(UnkPathRegistry* self, CFilePathStrId* id);
// The registry and the vtable come from UnkPathRegistry.h, the shared id g_empty_file_path_id from
// CFilePathStrId.h; all three are reached through the GOT.

struct UnkStruct_7100416e80 {
    char* vtable;
    u8 unk_0x8[0x4f8];
    CFilePathStrId sBehaviorTreePath;
};

void fn_7100413720(UnkStruct_7100416e80* self);

static inline UnkPathRegistry* GetManager() {
    if (!g_unk_71726b3240) {
        UnkPathRegistry* m = static_cast<UnkPathRegistry*>(AllocateObject(0x70, 0x3f));
        fn_7100db37ec(m);
        g_unk_71726b3240 = m;
    }
    return g_unk_71726b3240;
}

void fn_7100416e80(UnkStruct_7100416e80* self) {
    self->vtable = g_unk_7101a34218 + 0x10;
    if (self->sBehaviorTreePath.data != &g_file_path_pool->empty) {
        fn_7100db3f24(GetManager(), &self->sBehaviorTreePath);
        // Copy-assignment from the shared id, inlined (CFilePathStrId has none yet): retain the
        // new id, release the old one, as CStrId's on the other pool.
        StringPoolEntry*& data = self->sBehaviorTreePath.data;
        if (data != g_empty_file_path_id.data) {
            StringPoolEntry* d = g_empty_file_path_id.data;
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
    }
    // The id's destructor, inlined (decrement and test in two steps).
    if (StringPool* pool = g_file_path_pool) {
        StringPoolEntry*& data = self->sBehaviorTreePath.data;
        if (data && data != &pool->empty) {
            --data->ref_count;
            if (data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_file_path_pool;
            }
        }
        data = &pool->empty;
    }
    fn_7100413720(self);
}
