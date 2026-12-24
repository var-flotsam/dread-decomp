// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100ee6884 starts the sub-area change's fade: the change
// is in state 2; when the environment manager is not yet set up for it, the music manager is asked whether the
// new sub-area's music is playing (and its layers are switched off when not); the player's component is
// disabled and its targeting reset, the follow actor is taken, and the screen fade starts at once or the next
// step is taken. Inferred names, layouts and comments are unchecked unless marked.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2730.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

struct CSubAreaManager;
struct UnkSubArea;

struct UnkMgr_lee6884 {
    u8 pad_0x0[0x110];
    u32 field_0x110;
    u8 pad_0x114[0x2c];
    u32 field_0x140;
    u8 pad_0x144[0x2ac];
    UnkSubArea* field_0x3f0;
    u8 pad_0x3f8[0x6e8];
    bool field_0xae0;
};
static_assert(__builtin_offsetof(UnkMgr_lee6884, field_0x140) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkMgr_lee6884, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkMgr_lee6884, field_0xae0) == 0xae0, "layout");

struct UnkEnvMgr_lee6884 {
    u8 pad_0x0[0x4a5];
    bool field_0x4a5;
};

struct UnkPlayerHolder_lee6884 {
    u8 pad_0x0[0x25c];
    f32 field_0x25c;
    u8 pad_0x260[8];
    f32 field_0x268;
    f32 field_0x26c;
};
static_assert(__builtin_offsetof(UnkPlayerHolder_lee6884, field_0x26c) == 0x26c, "layout");

struct UnkPlayerSub_0x6c_lee6884 {
    u8 pad_0x0[0x6c];
    bool field_0x6c;
};
struct UnkPlayerSub_0x7b9_lee6884 {
    u8 pad_0x0[0x7b9];
    u8 field_0x7b9;
};
struct UnkPlayer_lee6884 {
    u8 pad_0x0[0x1c0];
    UnkPlayerSub_0x6c_lee6884* field_0x1c0;
    u8 pad_0x1c8[0x38];
    UnkPlayerSub_0x7b9_lee6884* field_0x200;
};
static_assert(__builtin_offsetof(UnkPlayer_lee6884, field_0x200) == 0x200, "layout");

struct UnkGuiRoot_lee6884 {
    u8 pad_0x0[0xb14];
    bool field_0xb14;
};

static inline UnkEnvMgr_lee6884* EnvManager() {
    if (!g_unk_7101d47368) {
        void* mgr = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(mgr);
        g_unk_7101d47368 = mgr;
    }
    return static_cast<UnkEnvMgr_lee6884*>(g_unk_7101d47368);
}

static inline UnkMgr_0xf18* MusicManager() {
    UnkMgr_0xf18* manager = g_unk_71726bc560;
    if (!manager) {
        manager = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(manager);
        g_unk_71726bc560 = manager;
    }
    return manager;
}

void fn_7100ee6884(CSubAreaManager* manager) {
    UnkMgr_lee6884* self = reinterpret_cast<UnkMgr_lee6884*>(manager);
    self->field_0x110 = 2;
    if (!EnvManager()->field_0x4a5) {
        const base::global::CStrId* music_id = fn_7100fac818(self->field_0x3f0, 8);
        ++music_id->data->reads;
        const base::global::CRntString* source = &music_id->data->string;
        UnkBufferString<0x80, g_unk_7101a1b750> text;
        CRntString_Assign(text.Str(), source);
        UnkMgr_0xf18* music = MusicManager();
        alignas(8) u32 layers = 4;
        if (!fn_7100fd6f74(music, reinterpret_cast<const char*>(text.Str()), &layers)) {
            fn_7100fd63b0(reinterpret_cast<UnkMusicManager*>(MusicManager()), 0, true);
            fn_7100fd63b0(reinterpret_cast<UnkMusicManager*>(MusicManager()), 1, true);
        }
    }
    void* effects = g_unk_7101d47310->field_0x1040;
    UnkPlayerHolder_lee6884* holder = static_cast<UnkPlayerHolder_lee6884*>(fn_7100defcec(g_unk_7101d47310));
    holder->field_0x25c = 0.0f;
    holder->field_0x268 = 0.0f;
    holder->field_0x26c = 3.4028235e38f;
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(holder), false);
    UnkPlayer_lee6884* player = reinterpret_cast<UnkPlayer_lee6884*>(fn_7100dec788(g_unk_7101d47310));
    if (player && player->field_0x1c0)
        player->field_0x1c0->field_0x6c = true;
    fn_7100ee6ae4(manager);
    self->field_0x140 = 5;
    if (fn_7101053a0c(effects)) {

        if (!fn_7101196fd8(g_unk_7101d47330) && !static_cast<UnkGuiRoot_lee6884*>(g_unk_7101d47330)->field_0xb14) {
            fn_7100ee5dcc(manager);
            return;
        }
    }
    if (self->field_0xae0) {
        bool flag = true;
        if (player && player->field_0x200)
            flag = !player->field_0x200->field_0x7b9;
        base::math::Vector3 zero(0.0f, 0.0f, 0.0f);
        fn_7101053850(effects, reinterpret_cast<UnkVec_710048a194*>(&zero), flag, 0.1f, 1.0f);
    }
}
