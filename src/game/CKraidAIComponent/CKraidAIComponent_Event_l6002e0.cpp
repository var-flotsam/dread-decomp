// CKraidAIComponent unit (tools/tu_map.py unit 921): handles an event. While the component holds events back it
// keeps this one for later; otherwise the base handler runs first, and on the STAGE_2 id the component
// registers with the lazily created AI manager and hands it the linked target; when the manager does not take
// it, it unregisters and calls the stage's activation script.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CBossAIComponent.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU0.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

extern base::global::StrIdBase g_unk_71726f3490;  // "STAGE_2"

// The manager as seen here: the list its listeners join at +0x24a8.
struct UnkKraidManager_l6002e0 {
    u8 pad_0x0[0x24a8];
    u8 listeners[0x10];  // 0x24a8
};

struct UnkKraidCounted_l6002e0 : base::RefCounted {
    UnkWeakTarget* target;  // 0x10
};

// A link to a target, resolved from the source on first use (state 1 -> 2).
struct UnkKraidLazyLink_l6002e0 {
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
        UnkKraidCounted_l6002e0* p = static_cast<UnkKraidCounted_l6002e0*>(handle.ptr);
        return p ? p->target : nullptr;
    }
};

struct UnkKraidEvent_l6002e0 {
    u8 pad_0x0[0x10];
    base::global::StringPoolEntry* id;  // 0x10
};

struct UnkKraidAI_l6002e0 {
    u8 pad_0x0[0x149d5];
    bool holding;   // 0x149d5
    bool has_held;  // 0x149d6
    u8 pad_0x149d7;
    const UnkKraidEvent_l6002e0* held;  // 0x149d8
    u8 pad_0x149e0[0x14d40 - 0x149e0];
    UnkKraidLazyLink_l6002e0 target;  // 0x14d40
    u8 pad_0x14d80[0x14e38 - 0x14d80];
    UnkLinkList* listener;  // 0x14e38
};
static_assert(__builtin_offsetof(UnkKraidAI_l6002e0, target) == 0x14d40, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l6002e0, listener) == 0x14e38, "layout");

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

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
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

static inline void Listen(UnkLinkList** slot) {
    UnkManager_71726af468* manager = Manager();
    Unlink(slot);
    UnkLinkList* list =
        reinterpret_cast<UnkLinkList*>(reinterpret_cast<UnkKraidManager_l6002e0*>(manager)->listeners);
    *slot = list;
    fn_71002af070(list, slot);
}

static inline bool Hand(UnkKraidLazyLink_l6002e0* link, f32 time) {
    return fn_7100da9018(reinterpret_cast<UnkTimedRef*>(Manager()), link->Target(), time);
}

void fn_71006002e0(UnkKraidAI_l6002e0* self, const UnkKraidEvent_l6002e0* event) {
    fn_7100fdbd84(MusicManager(), 1);
    if (self->holding) {
        self->held = event;
        self->has_held = true;
        return;
    }
    fn_71003ad45c(reinterpret_cast<UnkSelf_71003ad45c*>(self), event);
    if (event->id == g_unk_71726f3490.data) {
        Listen(&self->listener);
        if (Hand(&self->target, 0.2f))
            return;
        Unlink(&self->listener);
        fn_7100000790("CurrentScenario.OnEnter_Kraid_Activation_Stage_02", g_empty_text);
    }
}
