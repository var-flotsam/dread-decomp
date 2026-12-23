// CScorpiusAIComponent's unit: ends a stage of the boss. Resets the target's state machine and the audio
// mask, restores the music and takes the owner off the game's list. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/CAudioComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CScorpiusAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"
#include "base/UnkCountedArray.h"
#include <algorithm>

struct UnkScorpiusKey_b59a4;
extern UnkScorpiusKey_b59a4 g_unk_710164a560;  // reached through the GOT
extern const u64 g_unk_710164a608;
extern const u64 g_unk_710164a548;

typedef base::UnkCountedArray<UnkCollisionContainer*, 0x20> UnkKeyList_l692c8c;

// Takes `entry` out of the list, closing the gap.
static inline void RemoveEntry(UnkKeyList_l692c8c& list, UnkCollisionContainer* const& entry) {
    UnkCollisionContainer** it = std::find(list.begin(), list.end(), entry);
    if (it == list.end())
        return;
    for (UnkCollisionContainer** next = it + 1; next != list.end(); ++next)
        next[-1] = *next;
    u32 n = list.count - 1;
    for (u32 i = list.count; i < n; i++)
        list.begin()[i] = nullptr;
    list.count = n;
}

struct UnkScorpiusRegistry_l692c8c {
    u8 pad_0x0[0x848];
    base::UnkCountedArray<UnkCollisionContainer*, 0x20> list;  // 0x848
};

struct UnkScorpiusTarget_l692c8c {
    u8 pad_0x0[0x138];
    struct Inner {
        u8 pad_0x0[0x78];
        void* machine;  // 0x78
        u8 pad_0x80[0x35c - 0x80];
        bool field_0x35c;  // 0x35c
    }* inner;  // 0x138
};

struct UnkScorpiusLink_l692c8c {
    u8 pad_0x0[0x50];
    UnkScorpiusTarget_l692c8c* target;  // 0x50
};

struct UnkScorpiusOwner_l692c8c {
    u8 pad_0x0[0x228];
    UnkScorpiusLink_l692c8c* link;  // 0x228
    u8 pad_0x230[0x70];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x8];
    UnkScorpiusRegistry_l692c8c* registry;  // 0x2b0
    void* audio;  // 0x2b8
    u8 pad_0x2c0[0x28];
    UnkTimelineComponent* timeline;  // 0x2e8
};

// The component as this function reads it (all of it: game/CScorpiusAIComponentLayout.h).
struct UnkScorpiusAI_l693150 {
    u8 pad_0x0[0x30];
    UnkScorpiusOwner_l692c8c* owner;  // 0x30
    u8 pad_0x38[0x14c28 - 0x38];
    bool started;       // 0x14c28
    bool entered_once;  // 0x14c29
    u8 pad_0x14c2a[0x14cc4 - 0x14c2a];
    f32 field_0x14cc4;
    u8 pad_0x14cc8[0x14d80 - 0x14cc8];
    bool field_0x14d80;  // the music follows the stage
};
static_assert(__builtin_offsetof(UnkScorpiusAI_l693150, field_0x14cc4) == 0x14cc4, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l693150, field_0x14d80) == 0x14d80, "layout");

static inline UnkScorpiusOwner_l692c8c* Owner(UnkScorpiusAI_l693150* self) {
    return self->owner;
}

static inline void SetMask(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
}

static inline UnkMgr_0xf18* MusicManager() {
    if (!g_unk_71726bc560) {
        void* block = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(block);
        g_unk_71726bc560 = reinterpret_cast<UnkMgr_0xf18*>(block);
    }
    return g_unk_71726bc560;
}

void fn_7100692c8c(UnkScorpiusAI_l693150* self, s32 value, bool flag) {
    u64 off;
    alignas(8) u32 maskA;
    alignas(8) u32 maskB;
    if (value & 1) {
        self->started = false;
        if (UnkScorpiusTarget_l692c8c* target = Owner(self)->link->target) {
            u64 on = 0x771d79f0dfb117cfull;
            off = 0xbdf1cd4cf595f96bull;
            fn_7100199420(target->inner->machine, &on, false);
            fn_7100199420(target->inner->machine, &off, true);
        }
        self->field_0x14cc4 = 0.0f;
    }
    if (void* audio = Owner(self)->audio) {
        maskA = 1;
        fn_710071a398(static_cast<UnkAudioVolumes_l71a398*>(audio), &maskA, 1.0f, 0.0f);
        maskB = 0x40;
        fn_710071a398(static_cast<UnkAudioVolumes_l71a398*>(audio), &maskB, 0.0f, 0.0f);
    }
    if (self->field_0x14d80) {
        fn_7100fdcf2c(MusicManager(), 0, false, 0.2f);
        fn_7100fdcf2c(MusicManager(), 1, true, 0.2f);
    }
    if (self->entered_once) {
        self->entered_once = false;
        if (UnkTimelineComponent* timeline = Owner(self)->timeline) {
            if (flag)
                SetMask(timeline, &g_unk_710164a608);
            else
                SetMask(timeline, &g_unk_710164a548);
        }
        if (UnkOwner* player = fn_7100defcd4(g_unk_7101d47310)) {
            if (UnkScorpiusRegistry_l692c8c* registry = reinterpret_cast<UnkScorpiusOwner_l692c8c*>(player)->registry)
                RemoveEntry(registry->list, Owner(self)->collision);
        }
        fn_7100a2b7b8(Owner(self)->timeline, reinterpret_cast<const u64*>(&g_unk_710164a560));
    }
    if (Owner(self)->link && Owner(self)->link->target)
        Owner(self)->link->target->inner->field_0x35c = true;
}
