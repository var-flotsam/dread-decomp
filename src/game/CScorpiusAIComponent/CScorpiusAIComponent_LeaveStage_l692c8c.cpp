// CScorpiusAIComponent's unit: leaves a stage of the boss (the reverse of fn_71006935a4). Tells the target's
// state machine, sets the audio masks and the music back and takes the owner's collision off the player's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkCountedArray.h"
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
#include <algorithm>
#include <new>

extern UnkScorpiusKey_b59a4 g_unk_710164a560;
extern const u64 g_unk_710164a548;
extern const u64 g_unk_710164a608;

struct UnkScorpiusRegistry_l692c8c {
    u8 pad_0x0[0x848];
    base::UnkCountedArray<UnkCollisionContainer*, 0x20> list;  // 0x848

    void Resize(u32 n) {
        const u32 old = list.count;
        for (u32 i = old; i < n; ++i)
            new (&list.begin()[i]) UnkCollisionContainer*();
        list.count = n;
    }

    void Remove(UnkCollisionContainer* const& entry) {
        UnkCollisionContainer** it = std::find(list.begin(), list.end(), entry);
        if (it == list.end())
            return;
        for (UnkCollisionContainer** next = it + 1; next != list.end(); ++next)
            next[-1] = *next;
        Resize(list.count - 1);
    }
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
static_assert(__builtin_offsetof(UnkScorpiusOwner_l692c8c, timeline) == 0x2e8, "layout");

// The owner as this function reads it.
static inline UnkScorpiusOwner_l692c8c* Owner(CScorpiusAIComponent* self) {
    return reinterpret_cast<UnkScorpiusOwner_l692c8c*>(self->entity);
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

void fn_7100692c8c(CScorpiusAIComponent* self, bool stop, bool alternate) {
    u64 off;
    alignas(8) u32 maskA;
    alignas(8) u32 maskB;
    if (stop) {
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
            if (alternate)
                SetMask(timeline, &g_unk_710164a608);
            else
                SetMask(timeline, &g_unk_710164a548);
        }
        if (UnkOwner* player = fn_7100defcd4(g_unk_7101d47310)) {
            if (UnkScorpiusRegistry_l692c8c* registry = reinterpret_cast<UnkScorpiusOwner_l692c8c*>(player)->registry)
                registry->Remove(Owner(self)->collision);
        }
        fn_7100a2b7b8(Owner(self)->timeline, reinterpret_cast<const u64*>(&g_unk_710164a560));
    }
    if (Owner(self)->link && Owner(self)->link->target)
        Owner(self)->link->target->inner->field_0x35c = true;
}
