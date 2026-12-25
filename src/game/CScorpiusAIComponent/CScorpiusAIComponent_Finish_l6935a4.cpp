// CScorpiusAIComponent's unit: enters a stage of the boss. Sets a flag, tells the target's state machine,
// resets the audio component mask, restores the music and registers the owner once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/CAudioComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CScorpiusAIComponent.h"
#include "game/CScorpiusAIComponentLayout.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

extern const u64 g_unk_710164a5e8;
extern const u64 g_unk_710164a5f0;
extern const u64 g_unk_710164a5f8;
extern const u64 g_unk_710164a600;

// A bounded list of collision containers: a count followed by up to 0x20 entries.
struct UnkScorpiusKeyList_l6935a4 {
    u32 count;
    UnkCollisionContainer* entries[0x20];

    void Add(UnkCollisionContainer* entry) {
        u32 n = count;
        if (n != 0x20) {
            entries[n] = entry;
            count = n + 1;
        }
    }
} __attribute__((packed));

struct UnkScorpiusRegistry_l6935a4 {
    u8 pad_0x0[0x848];
    UnkScorpiusKeyList_l6935a4 list;  // 0x848
};

struct UnkScorpiusTarget_l6935a4 {
    u8 pad_0x0[0x138];
    struct Inner {
        u8 pad_0x0[0x78];
        void* machine;  // 0x78
        u8 pad_0x80[0x35c - 0x80];
        bool field_0x35c;  // 0x35c
    }* inner;  // 0x138
};

struct UnkScorpiusLink_l6935a4 {
    u8 pad_0x0[0x50];
    UnkScorpiusTarget_l6935a4* target;  // 0x50
};

struct UnkScorpiusOwner_l6935a4 {
    u8 pad_0x0[0x228];
    UnkScorpiusLink_l6935a4* link;  // 0x228
    u8 pad_0x230[0x70];
    UnkCollisionContainer* collision;  // 0x2a0: the collision container (UnkActor::field_0x2a0)
    u8 pad_0x2a8[0x8];
    UnkScorpiusRegistry_l6935a4* registry;  // 0x2b0
    void* audio;  // 0x2b8
    u8 pad_0x2c0[0x28];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkScorpiusOwner_l6935a4, timeline) == 0x2e8, "layout");
static_assert(__builtin_offsetof(UnkScorpiusOwner_l6935a4, audio) == 0x2b8, "layout");

// The owner as this function reads it.
inline UnkScorpiusOwner_l6935a4* Owner(CScorpiusAIComponent* self) {
    return reinterpret_cast<UnkScorpiusOwner_l6935a4*>(self->entity);
}

inline void SetMask(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
}

inline UnkMgr_0xf18* MusicManager() {
    if (!g_unk_71726bc560) {
        void* block = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(block);
        g_unk_71726bc560 = reinterpret_cast<UnkMgr_0xf18*>(block);
    }
    return g_unk_71726bc560;
}

void fn_71006935a4(CScorpiusAIComponent* self, bool start, bool alternate) {
    u64 off;
    alignas(8) u32 maskA;
    alignas(8) u32 maskB;
    if (start) {
        self->started = true;
        if (UnkScorpiusTarget_l6935a4* target = Owner(self)->link->target) {
            u64 on = 0x771d79f0dfb117cfull;
            off = 0xbdf1cd4cf595f96bull;
            fn_7100199420(target->inner->machine, &on, true);
            fn_7100199420(target->inner->machine, &off, false);
        }
    }
    if (void* audio = Owner(self)->audio) {
        maskA = 1;
        fn_710071a398(static_cast<UnkAudioVolumes_l71a398*>(audio), &maskA, 0.0f, 0.0f);
        maskB = 0x40;
        fn_710071a398(static_cast<UnkAudioVolumes_l71a398*>(audio), &maskB, 1.0f, 0.0f);
    }
    if (self->field_0x14d80) {
        fn_7100fdcf2c(MusicManager(), 0, true, 0.2f);
        fn_7100fdcf2c(MusicManager(), 1, false, 0.2f);
    }
    if (!self->entered_once) {
        self->entered_once = true;
        if (UnkTimelineComponent* timeline = Owner(self)->timeline) {
            if (alternate) {
                SetMask(timeline, &g_unk_710164a5e8);
                SetMask(timeline, &g_unk_710164a5f0);
            } else {
                SetMask(timeline, &g_unk_710164a5f8);
                SetMask(timeline, &g_unk_710164a600);
            }
        }
        if (UnkOwner* player = fn_7100defcd4(g_unk_7101d47310)) {
            if (UnkScorpiusRegistry_l6935a4* registry = reinterpret_cast<UnkScorpiusOwner_l6935a4*>(player)->registry)
                registry->list.Add(Owner(self)->collision);
        }
    }
    if (Owner(self)->link && Owner(self)->link->target)
        Owner(self)->link->target->inner->field_0x35c = false;
}
