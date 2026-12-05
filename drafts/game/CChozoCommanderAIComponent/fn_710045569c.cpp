// CChozoCommanderAIComponent unit: what the component does when the Chozo commander is defeated. It posts the
// defeat and the two ability messages, runs the base handler (fn_71003aea40), resolves the commander's target,
// hooks a callback up to the cutscene manager and starts the cutscene, and queues a music request.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/UnkRefHandle.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkChozoCounted_l45569c : base::UnkRefCounted {
    UnkWeakTarget* target;  // 0x10
};

// A link to a target, resolved from the source on first use (state 1 -> 2).
struct UnkChozoLazyLink_l45569c {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::UnkRefHandle handle;  // 0x38

    UnkWeakTarget* Target() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
            }
            state = 2;
        }
        UnkChozoCounted_l45569c* c = static_cast<UnkChozoCounted_l45569c*>(handle.ptr);
        return c ? c->target : nullptr;
    }
};

struct UnkChozoCommanderAI_l45569c {
    u8 pad_0x0[0x15d78];
    UnkChozoLazyLink_l45569c target_link;  // 0x15d78
};
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45569c, target_link) == 0x15d78, "");

extern __attribute__((visibility("hidden"))) CStrId g_unk_71726c9570;
extern __attribute__((visibility("hidden"))) CFilePathStrId g_unk_71726c9568;
void fn_7100456978();

// A path record as this function fills it.
struct UnkChozoPathRecord_l45569c {
    CFilePathStrId file;
    f32 x, y;
    s32 index;  // 0x10
    u32 pad_0x14;
};
static_assert(sizeof(UnkChozoPathRecord_l45569c) == 0x18, "");

// The path list of a music request: freed when the request goes.
struct UnkRequestPaths_l45569c : UnkPathVec_b0019 {
    UnkRequestPaths_l45569c() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~UnkRequestPaths_l45569c() { Free(); }
};

// A music request as the music manager takes it (0x60 bytes, as its entries).
struct UnkMusicStart_l45569c {
    u32 kind;
    u32 field_0x4;
    f32 field_0x8;
    u32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 field_0x24;
    u8 field_0x25;
    u8 field_0x26;
    UnkRequestPaths_l45569c paths;  // 0x28
    u64 field_0x50;
    CStrId name;  // 0x58

    UnkMusicStart_l45569c()
        : kind(0), field_0x4(1), field_0x8(1.0f), field_0xc(0), field_0x10(0), field_0x14(1.0f), field_0x18(0),
          field_0x1c(0), field_0x20(0), field_0x24(0), field_0x25(0), field_0x26(1), field_0x50(0),
          name(g_empty_text, true) {}
};
static_assert(sizeof(UnkMusicStart_l45569c) == 0x60, "");
void fn_7100fd54c4(UnkMgr_0xf18* manager, u32 slot, UnkMusicStart_l45569c* request, const u32* flags);

// The music manager, created on first use.
static inline UnkMgr_0xf18* MusicManager() {
    void* instance = g_unk_71726bc560;
    if (!instance) {
        instance = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(instance);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(instance);
    }
    return static_cast<UnkMgr_0xf18*>(instance);
}

static inline UnkMlogMessage_b42a1 MlogMessage(CStrId text) { return UnkMlogMessage_b42a1(text); }

void fn_710045569c(UnkChozoCommanderAI_l45569c* self, void* defeat) {
    UnkMlogMessage_b42a1 defeated = MlogMessage(CStrId("#MLOG_DEFEAT_BOSS_COMMANDER", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &defeated);
    UnkMlogMessage_b42a1 hyper_suit = MlogMessage(CStrId("#MLOG_ABILITY_HYPER_SUIT", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &hyper_suit);
    UnkMlogMessage_b42a1 hyper_beam = MlogMessage(CStrId("#MLOG_ABILITY_HYPER_BEAM", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &hyper_beam);
    fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), defeat);

    if (UnkWeakTarget* target = self->target_link.Target()) {
        if (void* actor = fn_71004067a4(target)) {
            fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{self, fn_7100456978});
            fn_71007a8280(actor);

            UnkMusicStart_l45569c request;
            request.name = g_unk_71726c9570;
            u32 n = request.paths.count + 1;
            request.paths.Reserve(n);
            for (u32 j = request.paths.count; j < n; ++j)
                fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&request.paths.data[j]));
            request.paths.count = n;
            UnkPathRecord_b0019* end = &request.paths.data[n];
            UnkPathRecord_b0019* record = n ? end - 1 : end;
            UnkChozoPathRecord_l45569c* path = reinterpret_cast<UnkChozoPathRecord_l45569c*>(record);
            path->file = g_unk_71726c9568;
            path->index = -1;
            request.field_0x10 = 1.0f;
            request.field_0x14 = 1.0f;
            request.field_0x8 = 1.0f;
            request.kind = 6;
            u32 flags = 0x10;
            fn_7100fd54c4(MusicManager(), 1, &request, &flags);
        }
    }
}
