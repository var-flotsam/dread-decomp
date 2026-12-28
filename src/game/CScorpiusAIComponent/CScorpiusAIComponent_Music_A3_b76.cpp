// CScorpiusAIComponent's unit (tools/tu_map.py), fn_7100698200: makes two calls of fn_7100fdcf2c on the music
// manager (game/sound/CMusicManager.h) with 0.2, their flags set by the flag at +0x14c28, then sets the flag at
// +0x14d80.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBossAIComponent.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

// The music manager singleton (as src/game/CHydrogigaAIComponent/CHydrogigaAIComponent_Send_b59_2.cpp declares it).

static inline void* MusicManager_A3_b76() {
    if (!g_unk_71726bc560) {
        void* m = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(m);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(m);
    }
    return g_unk_71726bc560;
}

struct UnkScorpiusMusic_A3_b76 {
    bool flag;  // 0x14c28
    u8 pad_0x1[0x158 - 0x1];
    bool done;  // 0x14d80
};

struct UnkScorpiusMusicAI_A3_b76 {
    u8 pad_0x0[0x14c28];
    UnkScorpiusMusic_A3_b76 music;  // 0x14c28
};

void fn_7100698200(UnkScorpiusMusicAI_A3_b76* self) {
    UnkScorpiusMusic_A3_b76* music = &self->music;
    if (music->flag) {
        fn_7100fdcf2c(MusicManager_A3_b76(), 0, 1, 0.2f);
        fn_7100fdcf2c(MusicManager_A3_b76(), 1, 0, 0.2f);
    } else {
        fn_7100fdcf2c(MusicManager_A3_b76(), 0, 0, 0.2f);
        fn_7100fdcf2c(MusicManager_A3_b76(), 1, 1, 0.2f);
    }
    music->done = true;
}
