// Unit 2647 (sound::CAudioPreset): makes an object's file-path list match another: paths the other lacks are
// released from the sound manager and removed, then the other's new non-empty paths are taken and appended.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/UnkResPathVec.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "game/UnkTU67.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkPathOwner_l0366a4 {
    u8 pad_0x0[0x28];
    CRntVector<CFilePathStrId> paths;  // 0x28
};

static inline CFilePathStrId* PathAt(CRntVector<CFilePathStrId>* list, u32 index) {
    return reinterpret_cast<CFilePathStrId*>(
        fn_710008c174(reinterpret_cast<CRntVector<UnkPathIdMember>*>(list), index));
}

static inline bool Contains(const CRntVector<CFilePathStrId>& list, const CFilePathStrId& id) {
    for (u32 i = 0; i < list.count; ++i)
        if (list.data[i] == id)
            return true;
    return false;
}

// Releases the path at `index` and moves the later ones down.
static inline void ErasePath(CRntVector<CFilePathStrId>& paths, u32 index) {
    if (index < paths.count) {
        paths.data[index].~CFilePathStrId();
        for (u32 i = index; i < paths.count - 1; ++i) {
            CFilePathStrId::MoveConstruct(paths.data + i, *(paths.data + i + 1));
            (paths.data + i + 1)->~CFilePathStrId();
        }
        paths.count = paths.count - 1;
    }
}

static inline void AddPath(CRntVector<CFilePathStrId>& paths, const CFilePathStrId& id) {
    u32 n = paths.count;
    u32 capacity = paths.capacity;
    if (capacity <= n && paths.step != 0)
        capacity = (n / paths.step + 1) * paths.step;
    if (static_cast<s32>(n) >= static_cast<s32>(capacity))
        for (;;) {
        }
    fn_7100018450(&paths, capacity);
    new (&paths.data[paths.count]) CFilePathStrId(id);
    ++paths.count;
}

void fn_71010366a4(UnkPathOwner_l0366a4* self, CRntVector<CFilePathStrId>* other) {
    for (s32 i = self->paths.count; i-- > 0;) {
        CFilePathStrId* id = PathAt(&self->paths, i);
        if (Contains(*other, *id))
            continue;
        fn_7100108094(g_unk_7101d4d820, reinterpret_cast<UnkPathNode_CEntity_2*>(id));
        ErasePath(self->paths, i);
    }
    for (u32 i = 0; i < other->count; ++i) {
        CFilePathStrId* id = PathAt(other, i);
        if (id->data == &g_file_path_pool->empty || Contains(self->paths, *id))
            continue;
        fn_710010808c(g_unk_7101d4d820, reinterpret_cast<UnkPathNode_CEntity_2*>(id));
        AddPath(self->paths, *id);
    }
}
