// CHydrogigaAIComponent's unit (tools/tu_map.py unit 883): tells the music manager the fight is on, runs the
// base handler, links the component into the AI manager's list and hands the manager its target with a
// time (0.26 or 0.1 by the event's flags); when the manager refuses, unlinks and sends the owner's character
// class a request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CBossAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

// The manager as seen here: the list its listeners join at +0x24a8.
struct UnkHydrogigaManager_l5bfe64 {
    u8 pad_0x0[0x24a8];
    u8 listeners[0x10];  // 0x24a8
};

struct UnkHydrogigaCounted_l5bfe64 : base::RefCounted {
    UnkWeakTarget* target;  // 0x10
};

// A link to a target, resolved from the source on first use (state 1 -> 2).
struct UnkHydrogigaLazyLink_l5bfe64 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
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
        UnkHydrogigaCounted_l5bfe64* p = static_cast<UnkHydrogigaCounted_l5bfe64*>(handle.ptr);
        return p ? p->target : nullptr;
    }
};

// A place in a listener list: the list it is in, or null.
struct UnkHydrogigaListener_l5bfe64 {
    UnkLinkList* list;
    u8 pad_0x8[0x10];

    void Leave() {
        if (list) {
            fn_71002aeb9c(list, &list);
            list = nullptr;
        }
    }
    // Leaves the list it is in and joins the manager's.
    void Join(UnkHydrogigaManager_l5bfe64* manager) {
        Leave();
        list = reinterpret_cast<UnkLinkList*>(manager->listeners);
        fn_71002af070(list, &list);
    }
};

struct UnkHydrogigaEvent_l5bfe64 {
    u8 pad_0x0[0xb4];
    u16 flags;
};

struct UnkHydrogigaAI_l5bfe64 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // +0x30
    u8 pad_0x38[0x14d98 - 0x38];
    UnkHydrogigaLazyLink_l5bfe64 target;  // 0x14d98
    u8 pad_0x14dd8[0x15060 - 0x14dd8];
    UnkHydrogigaListener_l5bfe64 listener;  // 0x15060
};
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bfe64, listener) == 0x15060, "layout");

static inline UnkMgr_0xf18* MusicManager() {
    void* instance = g_unk_71726bc560;
    if (!instance) {
        instance = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(instance);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(instance);
    }
    return static_cast<UnkMgr_0xf18*>(instance);
}

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return m;
}

static inline bool Hand(UnkHydrogigaLazyLink_l5bfe64* link, f32 time) {
    return fn_7100da9018(reinterpret_cast<UnkTimedRef*>(Manager()), link->Target(), time);
}

// CAnimationComponent_SendActionToTrack with both flag sets by value (UnkReflStatics.h declares it with untyped
// pointers).
bool SendActionToTrack_l5bfe64(void* target, u64 id, u64 track, UnkFlags_7101176ea8 flags, const ActionBlendTime& blend,
                               const AnimTimeRef& start, UnkFlags_7101176ea8 layers)
    asm("_Z37CAnimationComponent_SendActionToTrackPvmmPN4base10reflection16UnkReflTypeIdArgEPKvS5_S3_");

void fn_71005bfe64(UnkHydrogigaAI_l5bfe64* self, UnkHydrogigaEvent_l5bfe64* event) {
    fn_7100fdbd84(MusicManager(), 1);
    fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), event);
    f32 time = (event->flags & 0x504) ? 0.26f : 0.1f;
    self->listener.Join(reinterpret_cast<UnkHydrogigaManager_l5bfe64*>(Manager()));
    if (Hand(&self->target, time))
        return;
    self->listener.Leave();
    void* target = self->owner->field_0x220;
    if (!target)
        return;
    SendActionToTrack_l5bfe64(target, 0x7531238cb72381d8, 0xbd794f4bf6d1d598, 1, g_action_blend_time_default,
                              g_anim_time_ref_start, base::global::timeline::NoLayers().bits);
}
