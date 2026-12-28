// CChozoCommanderAIComponent: starts stage 2 or stage 3 of the fight when its event arrives. Each stage plays
// its cutscene (or shows the cutscene's title when it cannot) and asks the music manager for its track; stage 3
// first listens to the AI manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkCopyVec_b56.h"
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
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

struct UnkChozoCommander_l452268;
void fn_7100452268(UnkChozoCommander_l452268* self);
void fn_710045697c(UnkAmiiboComposition_laf0d38* self);
void fn_7100456978();
extern CStrId g_unk_71726c9228;  // the stage 2 event
extern CStrId g_unk_71726c9230;  // the stage 3 event
extern __attribute__((visibility("hidden"))) CFilePathStrId g_unk_71726c9548;  // stage 2's music
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726c9550;
extern __attribute__((visibility("hidden"))) CFilePathStrId g_unk_71726c9558;  // stage 3's music
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726c9560;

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

// A music request with its fade at +0x18.
struct UnkMusicRequest_l45270c {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    u32 field_0xc = 0;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    f32 field_0x18 = 0.0f;
    f32 field_0x1c = 0.0f;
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
static_assert(sizeof(UnkMusicRequest_l45270c) == 0x60, "UnkMusicRequest_l45270c layout");

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

struct UnkChozoCounted_l45270c : base::RefCounted {
    UnkWeakTarget* target;  // 0x10
};

// A link to a target, resolved from its source on first use (state 1 -> 2).
struct UnkChozoLink_l45270c {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30, 0 while the link names nothing
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    UnkWeakTarget* Target() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        UnkChozoCounted_l45270c* counted = static_cast<UnkChozoCounted_l45270c*>(handle.ptr);
        return counted ? counted->target : nullptr;
    }
};

struct UnkChozoOwner_l45270c {
    u8 pad_0x0[0x220];
    UnkActorTarget* animation;  // 0x220
    u8 pad_0x228[0xc0];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkChozoGuiRef_l45270c {
    u8 pad_0x0[0x10];
    UnkAmiiboMessages_laf0d38* messages;  // 0x10
};

// The AI manager's two listener lists.
struct UnkChozoManager_l45270c {
    struct Listeners {
        u8 unk_0x0[0x80];
    };
    u8 pad_0x0[0x2428];
    Listeners listeners_0x2428;
    Listeners listeners_0x24a8;
    u8 pad_0x2528[0xe8];
};
static_assert(sizeof(UnkChozoManager_l45270c) == 0x2610, "UnkChozoManager_l45270c layout");

// A place in a listener list: the list it is in, or null.
struct UnkChozoListener_l45270c {
    UnkLinkList* list;
    u8 pad_0x8[0x10];

    void Leave() {
        if (list) {
            fn_71002aeb9c(list, &list);
            list = nullptr;
        }
    }
    // Leaves the list it is in and joins one of the manager's.
    void Join(UnkChozoManager_l45270c* manager,
              UnkChozoManager_l45270c::Listeners UnkChozoManager_l45270c::*listeners) {
        Leave();
        list = reinterpret_cast<UnkLinkList*>(&(manager->*listeners));
        fn_71002af070(list, &list);
    }
};

struct UnkChozoEvent_l45270c {
    u8 pad_0x0[0x10];
    CStrId id;  // 0x10
};

struct UnkChozoCommanderAI_l45270c {
    u8 pad_0x0[0x30];
    UnkChozoOwner_l45270c* owner;  // 0x30
    u8 pad_0x38[0x15cdc];
    u32 field_0x15d14;
    u8 pad_0x15d18[0xa0];
    UnkChozoLink_l45270c stage2_cutscene;  // 0x15db8
    UnkChozoLink_l45270c stage3_cutscene;  // 0x15df8
    u8 pad_0x15e38[0x120];
    UnkChozoListener_l45270c listener_a;  // 0x15f58
    UnkChozoListener_l45270c listener_b;  // 0x15f70
};
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, stage2_cutscene) == 0x15db8, "");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, stage3_cutscene) == 0x15df8, "");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l45270c, listener_b) == 0x15f70, "");

// The music manager, created on first use.
static inline void* MusicManager_l45270c() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// The AI manager, created on first use.
static inline UnkChozoManager_l45270c* AIManager_l45270c() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return reinterpret_cast<UnkChozoManager_l45270c*>(manager);
}

// The message box that shows a cutscene's title in place of the cutscene, or null.
static inline UnkAmiiboMessages_laf0d38* Messages_l45270c() {
    UnkChozoGuiRef_l45270c* gui = static_cast<UnkChozoGuiRef_l45270c*>(g_unk_7101d47310->field_0x2258);
    return gui ? gui->messages : nullptr;
}

void fn_710045270c(UnkChozoCommanderAI_l45270c* self, const UnkChozoEvent_l45270c* event) {
    fn_71003ad45c(reinterpret_cast<UnkSelf_71003ad45c*>(self), event);
    self->field_0x15d14 = 0;
    if (UnkTimelineComponent* timeline = self->owner->timeline)
        fn_7100a2b7b8(timeline, &g_unk_71016496f0);
    if (event->id.data == g_unk_71726c9228.data) {
        fn_7100452268(reinterpret_cast<UnkChozoCommander_l452268*>(self));
        if (UnkActorTarget* animation = self->owner->animation) {
            fn_7101178e08(animation, 5, false, false, -1.0f);
            fn_710117662c(animation, 4, 1, false, false, -1.0f);
        }
        if (self->stage2_cutscene.state) {
            fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{self, fn_7100456978});
            fn_71007a8280(fn_71004067a4(self->stage2_cutscene.Target()));
        } else if (UnkAmiiboMessages_laf0d38* messages = Messages_l45270c()) {
            UnkAmiiboComposition_laf0d38* object = reinterpret_cast<UnkAmiiboComposition_laf0d38*>(self);
            fn_7100b5fd9c(messages, CStrId("#CUT_COMMANDER_STAGE_2", true),
                          UnkAmiiboCallback_laf0d38(object, fn_710045697c), true, false);
        }
        UnkMusicRequest_l45270c request;
        request.name = g_unk_71726c9550;
        UnkMusicPath_l08cdc0& entry = request.paths.Add();
        entry.path = g_unk_71726c9548;
        entry.field_0x10 = -1;
        request.field_0x10 = 1.0f;
        request.field_0x14 = 1.0f;
        request.field_0x0 = 6;
        request.field_0x8 = 1.0f;
        fn_7100fd54c4(MusicManager_l45270c(), 1, reinterpret_cast<const UnkMusicRequest_l08cdc0*>(&request), 0x10);
    } else if (event->id.data == g_unk_71726c9230.data) {
        self->listener_a.Join(AIManager_l45270c(), &UnkChozoManager_l45270c::listeners_0x2428);
        self->listener_b.Join(AIManager_l45270c(), &UnkChozoManager_l45270c::listeners_0x24a8);
        if (!fn_7100da9018(reinterpret_cast<UnkTimedRef*>(AIManager_l45270c()), self->stage3_cutscene.Target(),
                           0.16f)) {
            self->listener_b.Leave();
            self->listener_a.Leave();
            if (UnkAmiiboMessages_laf0d38* messages = Messages_l45270c()) {
                UnkAmiiboComposition_laf0d38* object = reinterpret_cast<UnkAmiiboComposition_laf0d38*>(self);
                fn_7100b5fd9c(messages, CStrId("#CUT_COMMANDER_STAGE_3", true),
                              UnkAmiiboCallback_laf0d38(object, fn_710045697c), true, false);
            }
        }
        UnkMusicRequest_l45270c request;
        request.name = g_unk_71726c9560;
        UnkMusicPath_l08cdc0& entry = request.paths.Add();
        entry.path = g_unk_71726c9558;
        entry.field_0x10 = -1;
        request.field_0x10 = 1.0f;
        request.field_0x14 = 1.0f;
        request.field_0x0 = 6;
        request.field_0x8 = 1.0f;
        request.field_0x18 = 0.16f;
        fn_7100fd54c4(MusicManager_l45270c(), 0, reinterpret_cast<const UnkMusicRequest_l08cdc0*>(&request), 0x10);
    }
}
