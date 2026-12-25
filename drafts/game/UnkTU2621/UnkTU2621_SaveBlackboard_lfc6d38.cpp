// UnkTU2621 (tools/tu_map.py unit 2621): writes a blackboard into an in-memory file and saves its
// contents through the save device at g_unk_71729f0020, once the user's save is mounted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntFile.h"
#include "game/CBlackboard.h"
#include "game/UnkTU2621.h"
#include "game/UnkUserId_b0235.h"
#include "types.h"

void fn_7101047988(CBlackboard* self, base::global::CRntFile* file);

struct UnkSaveState_lfc6d38 {
    u8 pad_0x0[0x10];
    bool mount_pending;  // 0x10

    // Mounts the user's save while the flag asks for it; true once the flag is clear.
    s32 EnsureMounted() {
        s32 mounted = true;
        if (mount_pending) {
            fn_71001329f0();
            if (static_cast<u32>(fn_7100fc3510()))
                mounted = mount_pending == false;
            else
                mount_pending = false;
        }
        return mounted;
    }
};

s32 fn_7100fc6d38(UnkSaveState_lfc6d38* self, CBlackboard* blackboard) {
    bool mounted = self->EnsureMounted();
    s32 result = 5;
    if (blackboard && mounted) {
        base::global::CRntFile file;
        fn_710007be8c(&file, 0x16, nullptr);
        file.alloc_align = 8;
        CRntFile_Allocate(&file, 0x8000);
        fn_7101047988(blackboard, &file);
        if (!fn_710002eec8(g_unk_71729f0020, g_unk_71729f0020 + 0x30, file.data, file.position, true, true))
            result = 0;
        fn_710007c144(&file);
        fn_710007c0e4(&file);
    }
    return result;
}
