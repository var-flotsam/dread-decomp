// CChozoCommanderAIComponent's unit (tools/tu_map.py): the commander's defeat. Posts the defeat and the two ability
// messages, runs the base's step, then starts the cutscene of the linked actor with its callback and asks the
// music manager for the piece that goes with it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCopyVec_b56.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// The callback the cutscene manager runs, and the music's name and file.
void fn_7100456978();
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726c9570;
extern __attribute__((visibility("hidden"))) CFilePathStrId g_unk_71726c9568;

struct UnkChozoCommanderAI_l45569c {
    u8 pad_0x0[0x15d78];
    UnkResolvedLink<void> cutscene_actor;  // 0x15d78
};
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45569c, cutscene_actor) == 0x15d78, "layout");

// A file path and three words (built by fn_7100456ac0).
struct UnkMusicPath_l08cdc0 {
    CFilePathStrId path;
    u32 field_0x8;
    s32 field_0xc;
    s32 field_0x10;
};
static_assert(sizeof(UnkMusicPath_l08cdc0) == 0x18, "UnkMusicPath_l08cdc0 layout");

template <>
inline void UnkCopyVec_b56<UnkMusicPath_l08cdc0>::Reserve(u32 n) {
    fn_7100456980(reinterpret_cast<UnkPathVec_b0019*>(this), n);
}

// The request's paths.
struct UnkMusicPathList_l08cdc0 : UnkCopyVec_b56<UnkMusicPath_l08cdc0> {
    UnkMusicPathList_l08cdc0() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~UnkMusicPathList_l08cdc0() { Free(); }

    // Appends a fresh path and returns it.
    UnkMusicPath_l08cdc0& Add() {
        u32 n = count + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&data[i]));
        count = n;
        UnkMusicPath_l08cdc0* end = &data[n];
        return n ? end[-1] : *end;
    }
};

struct UnkMusicRequest_l08cdc0 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    u32 field_0xc = 0;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    u64 field_0x18 = 0;
    bool field_0x20 = false;
    bool field_0x21 = false;
    bool field_0x22 = false;
    bool field_0x23 = false;
    bool field_0x24 = false;
    bool field_0x25 = false;
    bool field_0x26 = true;
    UnkMusicPathList_l08cdc0 paths;  // 0x28
    u64 field_0x50 = 0;
    CStrId name{g_empty_text, true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_l08cdc0) == 0x60, "UnkMusicRequest_l08cdc0 layout");

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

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

static inline UnkMlogMessage_b42a1 MlogMessage(CStrId text) { return UnkMlogMessage_b42a1(text); }

// The game manager as this file reads it: the listeners its log messages go to.
struct UnkGameManagerLog_l45569c {
    u8 pad_0x0[0x2128];
    u8 listeners[8];  // 0x2128
};

// Hands a message to the game manager's log listeners.
static inline void PostMessage(const UnkMlogMessage_b42a1& message) {
    fn_7100456b7c(reinterpret_cast<UnkGameManagerLog_l45569c*>(g_unk_7101d47310)->listeners, &message);
}

void fn_710045569c(UnkChozoCommanderAI_l45569c* self, void* defeat) {
    UnkMlogMessage_b42a1 defeated = MlogMessage(CStrId("#MLOG_DEFEAT_BOSS_COMMANDER", true));
    PostMessage(defeated);
    UnkMlogMessage_b42a1 hyper_suit = MlogMessage(CStrId("#MLOG_ABILITY_HYPER_SUIT", true));
    PostMessage(hyper_suit);
    UnkMlogMessage_b42a1 hyper_beam = MlogMessage(CStrId("#MLOG_ABILITY_HYPER_BEAM", true));
    PostMessage(hyper_beam);
    fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), defeat);

    if (self->cutscene_actor.Target()) {
        if (void* cutscene = fn_71004067a4(self->cutscene_actor.Target())) {
            fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{self, fn_7100456978});
            fn_71007a8280(cutscene);

            UnkMusicRequest_l08cdc0 request;
            request.name = g_unk_71726c9570;
            UnkMusicPath_l08cdc0& entry = request.paths.Add();
            entry.path = g_unk_71726c9568;
            entry.field_0x10 = -1;
            request.field_0x10 = 1.0f;
            request.field_0x14 = 1.0f;
            request.field_0x0 = 6;
            request.field_0x8 = 1.0f;
            fn_7100fd54c4(MusicManager(), 1, &request, 0x10);
        }
    }
}
