// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): loads the file paths a sub-area setup lists on the file
// device and the sound manager and moves each to the manager's list of loaded paths. Placeholder names and layouts.
#include <new>

#include "base/UnkResPathVec.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "game/operator_new.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkFileRequestArgs {
    u64 field_0x0;
    u64 field_0x8;
};

void fn_7100089850(base::file::UnkFileDevice* self, const CFilePathStrId* path, u32 flags);
CFilePathStrId* fn_71000d0dc0(CRntVector<CFilePathStrId>* self, CFilePathStrId* it);

struct UnkSubAreaMgrPaths_lee98d4 {
    u8 pad_0x0[0x388];
    CRntVector<CFilePathStrId> loaded;    // 0x388
    u8 pad_0x3b0[8];
    CRntVector<CFilePathStrId> resident;  // 0x3b8
};

struct UnkSubAreaSetup_lee98d4 {
    u8 pad_0x0[0xc8];
    CRntVector<CFilePathStrId> pending;  // 0xc8
};

// The sound manager's load reports whether it took the path.
static inline bool LoadOnSound(const CFilePathStrId* path) {
    return reinterpret_cast<bool (*)(UnkSoundMgr*, const CFilePathStrId*)>(fn_7100107b74)(g_unk_7101d4d820, path);
}

static inline CFilePathStrId* FindPath(CRntVector<CFilePathStrId>& paths, const CFilePathStrId& path) {
    for (u32 i = 0; i < paths.count; ++i) {
        if (paths.data[i] == path)
            return &paths.data[i];
    }
    return paths.data + paths.count;
}

static inline void AppendPath(CRntVector<CFilePathStrId>& paths, const CFilePathStrId& path) {
    u32 count = paths.count;
    u32 capacity = paths.capacity;
    if (capacity <= count && paths.step != 0)
        capacity = (count / paths.step + 1) * paths.step;
    if (static_cast<s32>(count) >= static_cast<s32>(capacity))
        for (;;) {
        }
    fn_7100018450(&paths, capacity);
    new (&paths.data[paths.count]) CFilePathStrId(path);
    ++paths.count;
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

void fn_7100ee98d4(UnkSubAreaMgrPaths_lee98d4* self, UnkSubAreaSetup_lee98d4* setup) {
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    fn_7100089894(device);
    fn_71000839c0(true);

    CRntVector<CFilePathStrId>& pending = setup->pending;
    for (CFilePathStrId* it = pending.data; it != pending.data + pending.count;) {
        CFilePathStrId* found = FindPath(self->resident, *it);
        bool loaded;
        if (found != self->resident.data + self->resident.count) {
            fn_71000d0dc0(&self->resident, found);
            fn_7100089850(device, it, 0);
            loaded = true;
        } else {
            UnkFileRequestArgs args = {0, 0};
            loaded = fn_7100089754(device, it, false, 9, &args);
        }
        bool sound_loaded = LoadOnSound(it);
        fn_71000898c4(device);

        if (loaded && sound_loaded) {
            fn_7100089850(device, it, 1);
            AppendPath(self->loaded, *it);
            u32 count = pending.count;
            for (u64 i = 0; i != count; ++i) {
                if (pending.data[i] == *it) {
                    ErasePath(pending, i);
                    break;
                }
            }
            it = pending.data;
        }
    }

    fn_7100083a10();
    fn_7100089894(device);
}
