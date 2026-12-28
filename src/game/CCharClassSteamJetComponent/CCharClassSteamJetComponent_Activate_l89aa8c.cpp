// CCharClassSteamJetComponent's unit (tools/tu_map.py unit 1350): on message 1, starts the jet on the linked
// actor (action, listener, timing, timeline, nav mesh item and water target) and drops the timeline listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CTimelineComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

void fn_71007e6778(UnkWaterTarget* target, f32 value);
struct UnkNavMeshItem_b49;
void fn_71009c0fc8(UnkNavMeshItem_b49* self, CStrId* value);

extern u64 g_unk_710164af20;
extern u8 g_unk_717272d610[];  // a CStrId: "finished"

// The actor the jet is linked to.
struct UnkSteamJetActor_l89aa8c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkSteamJetHandle_l89aa8c {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

// A link to the actor, resolved from the source on first use (state 1 -> 2).
struct UnkSteamJetLink_l89aa8c {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38: an UnkSteamJetHandle_l89aa8c

    UnkSteamJetHandle_l89aa8c* Handle() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return reinterpret_cast<UnkSteamJetHandle_l89aa8c*>(handle.ptr);
    }
    UnkWeakTarget* Target() {
        UnkSteamJetHandle_l89aa8c* h = Handle();
        return h ? h->target : nullptr;
    }
    // The linked actor, once known to be there.
    UnkSteamJetActor_l89aa8c* Actor() { return reinterpret_cast<UnkSteamJetActor_l89aa8c*>(Handle()->target); }
};

// A listener registered with an animation through a weak handle.
struct UnkSteamJetListener_l89aa8c {
    u8 pad_0x0[0x18];
    UnkRefPtr track;  // 0x18: the weak handle

    // Unregisters from the animation the listener follows now.
    void Disconnect() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_710117b3f0(target, this);
            ResetRef(&track.ptr);
        }
    }

    // Follows `target` and registers with it.
    void Connect(UnkWeakTarget* target) {
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_7100316018(target, ref);
        fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkSteamJetMessage_l89aa8c {
    u32 kind;
};

struct UnkSteamJetComponent_l89aa8c {
    u8 pad_0x0[0xf8];
    UnkSteamJetLink_l89aa8c link;  // 0xf8
    u8 pad_0x138[0x40];
    UnkSteamJetListener_l89aa8c animation_listener;  // 0x178
    UnkSteamJetListener_l89aa8c timeline_listener;   // 0x198
    u8 pad_0x1b8[0x44];
    bool active;    // 0x1fc
    f32 duration;   // 0x200
    u32 elapsed;    // 0x204
    bool running;   // 0x208
};
static_assert(__builtin_offsetof(UnkSteamJetComponent_l89aa8c, animation_listener) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkSteamJetComponent_l89aa8c, running) == 0x208, "layout");

static inline void ListenToAnimation(UnkSteamJetListener_l89aa8c& listener, UnkAnimationComponent* animation) {
    listener.Disconnect();
    if (animation)
        listener.Connect(reinterpret_cast<UnkWeakTarget*>(animation));
}

bool fn_710089aa8c(UnkSteamJetComponent_l89aa8c* self, const UnkSteamJetMessage_l89aa8c* msg) {
    if (msg->kind != 1)
        return true;
    if (UnkWeakTarget* actor = self->link.Target()) {
        if (UnkAnimationComponent* animation = reinterpret_cast<UnkSteamJetActor_l89aa8c*>(actor)->animation) {
            const u64 track = 0xf4061ff25a2163d6ull;
            UnkSendAction(animation, 0xf4f16aa254fe9ff2ull, track, 0, base::global::timeline::AllLayers().bits);
            ListenToAnimation(self->animation_listener, self->link.Actor()->animation);
            self->active = true;
            self->running = true;
            self->elapsed = 0;
            self->duration = fn_7101177e24(self->link.Actor()->animation, track) * 2.0f + 3.5f;
        }
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->link.Target()), &g_unk_710164af20, false);
        if (self->link.Handle() && self->link.Handle()->target) {
            if (void* item = fn_71002b3b84(self->link.Target())) {
                CStrId& finished = reinterpret_cast<CStrId&>(g_unk_717272d610);
                fn_71009c0f1c(item, finished.data->Key());
                fn_71009c0fc8(static_cast<UnkNavMeshItem_b49*>(item), &finished);
            }
        }
        if (UnkWaterTarget* water = fn_710089a1b0(self->link.Target()))
            fn_71007e6778(water, -1.0f);
    }
    if (UnkRefObject* old = self->timeline_listener.track.ptr) {
        if (UnkWeakTarget* target = static_cast<WeakHandle*>(old)->target)
            fn_7100a2d4d0(target, &self->timeline_listener);
        ResetRef(&self->timeline_listener.track.ptr);
    }
    return false;
}
