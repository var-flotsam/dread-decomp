// Unit 2666 Lua binding ("i|fi"): for a music slot index the music manager has, submits an empty
// request (a fade time, default 0, and a channel bit, default 1) under the full music mask.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/UnkMask.h"
#include "game/UnkPathEntry_0x18.h"
#include "game/UnkTU2677.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

struct lua_State;

// A list of file paths; freed on destruction.
struct UnkPathList_l091740 : base::global::CRntVector<UnkPathEntry_0x18> {
    explicit UnkPathList_l091740(u32 flags) : base::global::CRntVector<UnkPathEntry_0x18>(flags) {}
    ~UnkPathList_l091740() { Free(); }
};

// What the music manager is asked to play on a slot (0x60 bytes).
struct UnkMusicRequest_l091740 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    u32 field_0xc = 0;
    u32 field_0x10 = 0;
    f32 field_0x14 = 1.0f;
    u8 field_0x18[0xe] = {};
    bool field_0x26 = true;
    UnkPathList_l091740 paths{0xf};  // 0x28
    u64 field_0x50 = 0;
    base::global::CStrId name{g_empty_text, true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_l091740) == 0x60, "UnkMusicRequest_l091740 layout");

// The music manager, created on first use.
static inline UnkMusicManager* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return static_cast<UnkMusicManager*>(manager);
}

s32 fn_7101091740(lua_State* L) {
    s32 slot = 0;
    f32 time = 0.0f;
    s32 channel = 1;
    if (fn_71010c0270(L, "i|fi", &slot, &time, &channel) && slot >= 0 &&
        slot < static_cast<s32>(MusicManager()->slot_count)) {
        UnkMusicRequest_l091740 request;
        fn_7100fd7c3c(reinterpret_cast<UnkMgr_0xf18*>(MusicManager()), slot,
                      reinterpret_cast<UnkRequest_7100fd16ec*>(&request), time, UnkMask(1u << channel),
                      UnkMaskOf<UnkMusicMaskTag>::All());
    }
    return 0;
}
