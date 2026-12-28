// Unit 2666 (Lua bindings): plays a music track by name on the music manager, the optional second
// argument naming how it treats the music stack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "game/UnkMask.h"
#include "game/UnkTU2677.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;

// The music manager, created on first use.
static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// The music stack mode named `name` (0x7fffffff when unknown).
static inline s32 StackModeFromName(const char* name) {
    if (strcmp(name, "None") == 0)
        return 0;
    if (strcmp(name, "PLAY_NEXT") == 0)
        return 1;
    if (strcmp(name, "CLEAR_STACK") == 0)
        return 2;
    if (strcmp(name, "REMOVE_MUSIC_FROM_STACK") == 0)
        return 3;
    return 0x7fffffff;
}

namespace lua_bind {
s32 StopMusicPreset(lua_State* L) {
    const char* name = nullptr;
    const char* modeName = nullptr;
    if (fn_71010c0ad0(L, 0, 1, "s|s", &name, &modeName)) {
        s32 mode = modeName ? StackModeFromName(modeName) : 1;
        u32 bits = 1u << mode;
        void* manager = MusicManager();
        CRntString key(name);
        fn_7100fd82dc(static_cast<UnkMusicMgr_b0019*>(manager), &key, UnkMask(bits),
                      UnkMaskOf<UnkMusicMaskTag>::All(), 0.0f);
    }
    return 0;
}
}  // namespace lua_bind
