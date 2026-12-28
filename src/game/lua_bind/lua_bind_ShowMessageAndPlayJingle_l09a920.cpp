// lua_bind unit: a script binding that shows a popup message, then (when asked) fades the music out, mutes a
// sound group, plays the power-up vibration and starts the power-up jingle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkHandle.h"
#include "game/UnkMask.h"
#include "game/UnkMusicMode.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2677.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::input::UnkRumbleManager;

struct UnkRumbleParams;
__attribute__((visibility("hidden"))) void fn_710109c594();

static inline UnkRumbleManager* RumbleManager() {
    if (!g_unk_7101d47348) {
        UnkRumbleManager* m = static_cast<UnkRumbleManager*>(AllocateObject(sizeof(UnkRumbleManager), 0x3f));
        fn_71000733e4(m);
        g_unk_7101d47348 = m;
    }
    return g_unk_7101d47348;
}

static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// A music mode passed by value: its copy constructor makes the caller pass the address of a copy.
struct UnkMusicModeValue_l09a920 : UnkMusicMode {
    explicit UnkMusicModeValue_l09a920(u32 mode_kind) { kind = mode_kind; }
    UnkMusicModeValue_l09a920(const UnkMusicModeValue_l09a920& other) : UnkMusicMode() { kind = other.kind; }
};

static inline void PlayMusic(void* music, const CRntString& name, UnkMusicModeValue_l09a920 mode, void (*done)()) {
    fn_7100fd90d8(-1.0f, -1.0f, music, &name, 4, &mode, 0, 0, reinterpret_cast<void*>(done));
}

static inline void MuteGroups(UnkSoundMgr* sound, UnkMask groups) {
    fn_7100108464(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(sound), true, &groups.bits);
}

struct UnkRumbleWords_l09a920 {
    u32 x, y, z;
};

// What a rumble is played from (0x48 bytes), with its defaults.
struct UnkRumbleParams_l09a920 {
    CFilePathStrId path;
    u64 field_0x8;
    s32 field_0x10;
    UnkRumbleWords_l09a920 field_0x14;
    u64 field_0x20;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u16 field_0x40;

    UnkRumbleParams_l09a920()
        : path(g_empty_file_path_id), field_0x8(0), field_0x10(0x7fffffff),
          field_0x14(reinterpret_cast<const UnkRumbleWords_l09a920&>(g_unk_710164779c)), field_0x20(0),
          field_0x28(1.0f), field_0x2c(1.0f), field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(0) {}

    void SetPath(const CFilePathStrId& other) {
        StringPoolEntry* old = path.data;
        StringPoolEntry* d = other.data;
        if (d != old) {
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (old != &pool->empty) {
                if (--old->ref_count == 0)
                    StringPool_Release(pool, old);
            }
            path.data = d;
        }
    }
};

struct UnkGuiEntry_l09a920 {
    u8 pad_0x0[0x10];
    void* composition;  // 0x10
};

s32 fn_710109a920(lua_State* L) {
    const char* first = g_empty_text;
    const char* second = g_empty_text;
    bool unused = false;
    bool flag = true;
    bool play_music = false;
    if (fn_71010c0270(L, "sbs|bb", &first, &unused, &second, &flag, &play_music)) {
        UnkGuiEntry_l09a920* entry = static_cast<UnkGuiEntry_l09a920*>(g_unk_7101d47310->field_0x2258);
        void* object = entry ? entry->composition : nullptr;
        if (object && *first) {
            {
                CStrId text(first, true);
                CStrId close_script(second, true);
                fn_7100b5fd6c(object, &text.data, &close_script, flag, false);
            }
            if (play_music) {
                void* music = MusicManager();
                fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(4),
                              UnkMaskOf<UnkMusicMaskTag>::All(), 1.0f);
                fn_7100108b34(g_unk_7101d4d820, 5, true, 0.2f);
                MuteGroups(g_unk_7101d4d820, UnkMask(0x20));
                static CFilePathStrId s_path("streams/music/s_jingle_powerupget.bnvib", true);
                UnkRumbleParams_l09a920 params;
                params.SetPath(s_path);
                params.field_0x10 = 4;
                params.field_0x28 = 1.0f;
                params.field_0x34 = 0.1f;
                fn_7100074354(RumbleManager(), reinterpret_cast<const UnkRumbleParams*>(&params));
                static CRntString s_name("powerup_jingle");
                PlayMusic(MusicManager(), s_name, UnkMusicModeValue_l09a920(0x62), fn_710109c594);
            }
        }
    }
    return 0;
}
