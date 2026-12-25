// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): releases the file paths a sub-area setup lists, from the
// file device, the sound manager and the manager's list of loaded paths.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/file/CPackManagerDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "game/UnkTU67.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

char* fn_7100089848(char* p0, char* p1);
char* fn_710008985c(char* p0, char* p1);

struct UnkSubAreaMgrPaths_lee9488 {
    u8 pad_0x0[0x388];
    CRntVector<CFilePathStrId> loaded;  // 0x388
};

struct UnkSubAreaSetup_lee9488 {
    u8 pad_0x0[0xa0];
    CRntVector<UnkPathIdMember> paths;  // 0xa0
    u8 pad_0xc8[8];
    u32 field_0xd0;
};
static_assert(__builtin_offsetof(UnkSubAreaSetup_lee9488, field_0xd0) == 0xd0, "layout");

void fn_7100ee9f1c(UnkSubAreaMgrPaths_lee9488* self, UnkSubAreaSetup_lee9488* setup);

// Both report whether the path was released; the other users ignore the result.
static inline bool ReleaseFromDevice(base::file::UnkFileDevice* device, const CFilePathStrId* path) {
    return reinterpret_cast<bool (*)(base::file::UnkFileDevice*, const CFilePathStrId*, u32)>(fn_710008987c)(
        device, path, 0);
}
static inline bool ReleaseFromSound(const CFilePathStrId* path) {
    return reinterpret_cast<bool (*)(UnkSoundMgr*, const CFilePathStrId*)>(fn_7100108c94)(g_unk_7101d4d820, path);
}
static inline bool IsOnDevice(base::file::UnkFileDevice* device, const CFilePathStrId* path) {
    return reinterpret_cast<bool (*)(base::file::UnkFileDevice*, const CFilePathStrId*)>(fn_7100089848)(device, path);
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

void fn_7100ee9488(UnkSubAreaMgrPaths_lee9488* self, UnkSubAreaSetup_lee9488* setup) {
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }

    for (u32 i = setup->paths.count; i != 0;) {
        --i;
        const CFilePathStrId* path = reinterpret_cast<const CFilePathStrId*>(fn_710008c174(&setup->paths, i));
        bool released = ReleaseFromDevice(device, path);
        released &= ReleaseFromSound(path);

        if (released || !IsOnDevice(device, path)) {
            u32 count = self->loaded.count;
            for (u64 j = 0; j != count; ++j) {
                if (self->loaded.data[j] == *path) {
                    ErasePath(self->loaded, j);
                    break;
                }
            }
        }
        if (!released && IsOnDevice(device, path))
            reinterpret_cast<void (*)(base::file::UnkFileDevice*, const CFilePathStrId*)>(fn_710008985c)(device, path);
    }

    if (setup->field_0xd0 != 0)
        fn_7100ee9f1c(self, setup);
}
