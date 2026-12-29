// Unit 2666 (lua_bind): a script binding that asks the music manager to play a music file as a script
// stream ("LuaStream"), with a direction flag and two values.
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
static inline void* MusicManager_l08ca80() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

s32 fn_710108ca80(lua_State* L) {
    const char* path;
    f32 first;
    f32 second;
    bool reverse;
    if (fn_71010c0270(L, "sbff", &path, &reverse, &first, &second)) {
        UnkMusicRequest_l08cdc0 request;
        request.name.ReleaseAndTake(CStrId("LuaStream", true));
        UnkMusicPath_l08cdc0& entry = request.paths.Add();
        entry.path = CFilePathStrId(path, true);
        entry.field_0x10 = reverse ? -1 : 1;
        request.field_0x0 = 7;
        request.field_0x8 = first;
        request.field_0x10 = second;
        fn_7100fd54c4(MusicManager_l08ca80(), 0, reinterpret_cast<UnkMusicRequest_lfd54c4&>(request), 0x60);
    }
    return 0;
}
