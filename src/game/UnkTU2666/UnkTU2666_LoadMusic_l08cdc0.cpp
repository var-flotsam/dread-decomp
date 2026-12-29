// Unit 2666 (lua_bind): a script binding that asks the music manager to load a music file ("Loading"):
// a request holding the path, the slot given and a value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/UnkMusicKind_l08cdc0.h"
#include "game/UnkMusicRequest_l08cdc0.h"
#include "game/UnkTU2677.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// The music manager, created on first use.
static inline void* MusicManager_l08cdc0() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

s32 fn_710108cdc0(lua_State* L) {
    const char* path;
    s32 slot;
    f32 value;
    if (fn_71010c0270(L, "sif", &path, &slot, &value)) {
        UnkMusicRequest_l08cdc0 request;
        request.name.ReleaseAndTake(CStrId("Loading", true));
        UnkMusicPath_l08cdc0& entry = request.paths.Add();
        entry.path = CFilePathStrId(path, true);
        entry.field_0x10 = -1;
        request.field_0x0 = 8;
        request.field_0x4 = 2;
        request.field_0x10 = 2.0f;
        request.field_0x8 = value;
        fn_7100fd54c4(MusicManager_l08cdc0(), slot, reinterpret_cast<UnkMusicRequest_lfd54c4&>(request), 0x14);
    }
    return 0;
}
