// CChozoCommanderAIComponent unit: handles an event after the base handler (fn_71003ad45c). On the stage 2
// id it enters the stage (fn_7100452268), plays the cutscene of the target's object or shows the stage's
// message, and queues the stage's music; on the stage 3 id it registers with the lazily created AI manager,
// hands it the stage's linked target, shows the stage's message when the manager does not take it, and queues
// that stage's music. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/UnkRefHandle.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkAmiiboCallback_laf0d38.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkAmiiboComposition_laf0d38;
void fn_710045697c(UnkAmiiboComposition_laf0d38* self);
void fn_7100456978();
void fn_7100452268(void* self);
extern u64 g_unk_71016496f0;
extern CStrId g_unk_71726c9228;
extern CStrId g_unk_71726c9230;
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726c9550;
extern __attribute__((visibility("hidden"))) CFilePathStrId g_unk_71726c9548;
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726c9560;
extern __attribute__((visibility("hidden"))) CFilePathStrId g_unk_71726c9558;

struct UnkChozoCounted_l45270c : base::UnkRefCounted {
    UnkWeakTarget* target;  // 0x10
};

// A link to a target, resolved from the source on first use (state 1 -> 2).
struct UnkChozoLazyLink_l45270c {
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
        UnkChozoCounted_l45270c* p = static_cast<UnkChozoCounted_l45270c*>(handle.ptr);
        return p ? p->target : nullptr;
    }
};

struct UnkChozoOwner_l45270c {
    u8 pad_0x0[0x220];
    UnkActorTarget* gui;  // 0x220
    u8 pad_0x228[0xc0];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkChozoGuiRef_l45270c {
    u8 pad_0x0[0x10];
    UnkAmiiboMessages_laf0d38* messages;  // 0x10
};

struct UnkChozoListeners_l45270c {
    u8 raw[0x10];
};

struct UnkChozoManager_l45270c {
    u8 pad_0x0[0x2428];
    UnkChozoListeners_l45270c listeners_0x2428;
    u8 pad_0x2438[0x70];
    UnkChozoListeners_l45270c listeners_0x24a8;
};

struct UnkChozoEvent_l45270c {
    u8 pad_0x0[0x10];
    base::global::StringPoolEntry* id;  // 0x10
};

struct UnkChozoCommanderAI_l45270c {
    u8 pad_0x0[0x30];
    UnkChozoOwner_l45270c* owner;  // 0x30
    u8 pad_0x38[0x15cdc];
    u32 field_0x15d14;
    u8 pad_0x15d18[0xa0];
    UnkChozoLazyLink_l45270c stage2_target;  // 0x15db8
    UnkChozoLazyLink_l45270c stage3_target;  // 0x15df8
    u8 pad_0x15e38[0x120];
    UnkLinkList* listener_a;  // 0x15f58
    u8 pad_0x15f60[0x10];
    UnkLinkList* listener_b;  // 0x15f70
};
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, stage2_target) == 0x15db8, "");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, stage3_target) == 0x15df8, "");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, listener_a) == 0x15f58, "");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, listener_b) == 0x15f70, "");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, field_0x15d14) == 0x15d14, "");

// A path record as this function fills it.
struct UnkChozoPathRecord_l45270c {
    CFilePathStrId file;
    f32 x, y;
    s32 index;  // 0x10
    u32 pad_0x14;
};
static_assert(sizeof(UnkChozoPathRecord_l45270c) == 0x18, "");

// The path list of a music request: freed when the request goes.
struct UnkRequestPaths_l45270c : UnkPathVec_b0019 {
    UnkRequestPaths_l45270c() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~UnkRequestPaths_l45270c() { Free(); }
};

// A music request as the music manager takes it (0x60 bytes, as its entries).
struct UnkMusicStart_l45270c {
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
    UnkRequestPaths_l45270c paths;  // 0x28
    u64 field_0x50;
    CStrId name;  // 0x58

    UnkMusicStart_l45270c()
        : kind(0), field_0x4(1), field_0x8(1.0f), field_0xc(0), field_0x10(0), field_0x14(1.0f), field_0x18(0),
          field_0x1c(0), field_0x20(0), field_0x24(0), field_0x25(0), field_0x26(1), field_0x50(0),
          name(g_empty_text, true) {}
};
static_assert(sizeof(UnkMusicStart_l45270c) == 0x60, "");
void fn_7100fd54c4(UnkMgr_0xf18* manager, u32 slot, UnkMusicStart_l45270c* request, const u32* flags);

// The music manager, created on first use.
static inline UnkMgr_0xf18* MusicManager() {
    void* instance = g_unk_71726bc560;
    if (!instance) {
        instance = fn_71000839a0(0xf18, 0x3f);
        fn_7100fd3804(instance);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(instance);
    }
    return static_cast<UnkMgr_0xf18*>(instance);
}

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(fn_71000839a0(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return m;
}

static inline void Unlink(UnkLinkList** slot) {
    if (*slot) {
        fn_71002aeb9c(*slot, slot);
        *slot = nullptr;
    }
}

static inline void Listen(UnkLinkList** slot, UnkChozoListeners_l45270c UnkChozoManager_l45270c::*listeners) {
    UnkManager_71726af468* manager = Manager();
    Unlink(slot);
    UnkLinkList* list = reinterpret_cast<UnkLinkList*>(&(reinterpret_cast<UnkChozoManager_l45270c*>(manager)->*listeners));
    *slot = list;
    fn_71002af070(list, slot);
}

// The message box that shows cutscene titles, or null.
static inline UnkAmiiboMessages_laf0d38* CutsceneMessages() {
    UnkChozoGuiRef_l45270c* gui = static_cast<UnkChozoGuiRef_l45270c*>(g_unk_7101d47310->field_0x2258);
    return gui ? gui->messages : nullptr;
}

void fn_710045270c(UnkChozoCommanderAI_l45270c* self, const UnkChozoEvent_l45270c* event) {
    fn_71003ad45c(reinterpret_cast<UnkSelf_71003ad45c*>(self), event);
    self->field_0x15d14 = 0;
    if (self->owner->timeline)
        fn_7100a2b7b8(self->owner->timeline, &g_unk_71016496f0);
    if (event->id == g_unk_71726c9228.data) {
        fn_7100452268(self);
        if (UnkActorTarget* gui = self->owner->gui) {
            fn_7101178e08(gui, 5, false, false, -1.0f);
            fn_710117662c(gui, 4, 1, false, false, -1.0f);
        }
        if (self->stage2_target.state) {
            fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{self, fn_7100456978});
            fn_71007a8280(fn_71004067a4(self->stage2_target.Target()));
        } else if (UnkAmiiboMessages_laf0d38* messages = CutsceneMessages()) {
            fn_7100b5fd9c(messages, CStrId("#CUT_COMMANDER_STAGE_2", true),
                          UnkAmiiboCallback_laf0d38(reinterpret_cast<UnkAmiiboComposition_laf0d38*>(self),
                                                    fn_710045697c),
                          true, false);
        }
        {
        UnkMusicStart_l45270c request;
        request.name = g_unk_71726c9550;
        u32 n = request.paths.count + 1;
        request.paths.Reserve(n);
        for (u32 j = request.paths.count; j < n; ++j)
            fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&request.paths.data[j]));
        request.paths.count = n;
        UnkPathRecord_b0019* end = &request.paths.data[n];
        UnkPathRecord_b0019* record = n ? end - 1 : end;
        UnkChozoPathRecord_l45270c* entry = reinterpret_cast<UnkChozoPathRecord_l45270c*>(record);
        entry->file = g_unk_71726c9548;
        entry->index = -1;
        request.field_0x10 = 1.0f;
        request.field_0x14 = 1.0f;
        request.field_0x8 = 1.0f;
        request.kind = 6;
        u32 flags = 0x10;
        fn_7100fd54c4(MusicManager(), 1, &request, &flags);
        }
    } else if (event->id == g_unk_71726c9230.data) {
        Listen(&self->listener_a, &UnkChozoManager_l45270c::listeners_0x2428);
        Listen(&self->listener_b, &UnkChozoManager_l45270c::listeners_0x24a8);
        if (!fn_7100da9018(reinterpret_cast<UnkTimedRef*>(Manager()), self->stage3_target.Target(), 0.16f)) {
            Unlink(&self->listener_b);
            Unlink(&self->listener_a);
            if (UnkAmiiboMessages_laf0d38* messages = CutsceneMessages())
                fn_7100b5fd9c(messages, CStrId("#CUT_COMMANDER_STAGE_3", true),
                              UnkAmiiboCallback_laf0d38(reinterpret_cast<UnkAmiiboComposition_laf0d38*>(self),
                                                        fn_710045697c),
                              true, false);
        }
        {
        UnkMusicStart_l45270c request;
        request.name = g_unk_71726c9560;
        u32 n = request.paths.count + 1;
        request.paths.Reserve(n);
        for (u32 j = request.paths.count; j < n; ++j)
            fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&request.paths.data[j]));
        request.paths.count = n;
        UnkPathRecord_b0019* end = &request.paths.data[n];
        UnkPathRecord_b0019* record = n ? end - 1 : end;
        UnkChozoPathRecord_l45270c* entry = reinterpret_cast<UnkChozoPathRecord_l45270c*>(record);
        entry->file = g_unk_71726c9558;
        entry->index = -1;
        request.field_0x10 = 1.0f;
        request.field_0x14 = 1.0f;
        request.field_0x8 = 1.0f;
        request.kind = 6;
        u32 flags = 0x10;
        fn_7100fd54c4(MusicManager(), 0, &request, &flags);
        }
    }
}
