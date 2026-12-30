// Unit 2666 Lua binding: plays a music stream by path ("s"). The sound system's group 1 fades over
// 0.2 s (fn_7100108b0c), then a sound description (group 1) takes the path, the music manager's
// volume for it (fn_7100fdc468) and its two words (fn_7100fdc3c4), and goes to the sound system
// (fn_7100108620).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/UnkBlock_7100108620.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2677.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;

struct lua_State;

struct UnkTuneMgrView_b0019;
void fn_7100fdc3c4(UnkTuneMgrView_b0019* manager, const u64* path, s32* first, s32* second);

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
struct UnkPlayingRef_ovb0074;

// The music manager, created on first use.
static inline UnkTuneMgrView_b0019* MusicManager_l092720() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return static_cast<UnkTuneMgrView_b0019*>(manager);
}

namespace lua_bind {
s32 DebugPlayStream(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        CFilePathStrId path(name, true);
        fn_7100108b0c(g_unk_7101d4d820, 1, 0.2f);
        UnkBlock_7100108620 desc;
        desc.field_0x2c = fn_7100fdc468(MusicManager_l092720(), reinterpret_cast<const u64*>(&path));
        fn_7100fdc3c4(MusicManager_l092720(), reinterpret_cast<const u64*>(&path), &desc.field_0x1c, &desc.field_0x20);
        desc.field_0x18 = 1;
        reinterpret_cast<CFilePathStrId&>(desc.path) = path;
        desc.field_0x0 = 1;
        CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                      reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));
    }
    return 0;
}
}  // namespace lua_bind
