// CCharClassSteamJetComponent's unit (tools/tu_map.py, unit 1350): on message 1, starts the jet on the linked
// actor: sends its animation an action, re-hooks the listeners and sets the jet's timing, then marks the actor's
// timeline, nav mesh item and water target. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/UnkRefHandle.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CTimelineComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkActor;
struct UnkAnimationComponent;
struct UnkNavMeshItem_b49;

f32 fn_7101177e24(UnkAnimationComponent* self, u64 key);
void fn_71007e6778(UnkWaterTarget* target, f32 value);
void fn_71009c0fc8(UnkNavMeshItem_b49* self, CStrId* value);

struct UnkSteamJetTimelineKey_l89aa8c;
extern UnkSteamJetTimelineKey_l89aa8c g_unk_710164af20;  // reached through the GOT
extern u8 g_unk_717272d610[];                            // a CStrId

// The actor the jet is linked to; what it animates is at +0x220.
struct UnkSteamJetActor_l89aa8c {
    u8 pad_0x0[0x220];
    UnkWeakTarget* animation;  // 0x220
};

// A link to the actor, resolved from the source on first use (state 1 -> 2).
struct UnkSteamJetLink_l89aa8c {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::UnkRefHandle handle;  // 0x38

    WeakHandle* Handle() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
            }
            state = 2;
        }
        return reinterpret_cast<WeakHandle*>(handle.ptr);
    }
    UnkWeakTarget* Target() {
        WeakHandle* h = Handle();
        return h ? h->target : nullptr;
    }
    UnkWeakTarget* Animation() { return reinterpret_cast<UnkSteamJetActor_l89aa8c*>(Handle()->target)->animation; }
};

// A listener registered with an object through a weak handle.
struct UnkSteamJetListener_l89aa8c {
    u8 pad_0x0[0x18];
    UnkWeakRef ref;  // 0x18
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

bool fn_710089aa8c(UnkSteamJetComponent_l89aa8c* self, const UnkSteamJetMessage_l89aa8c* msg) {
    if (msg->kind != 1)
        return true;
    WeakHandle* h = self->link.Handle();
    if (h && h->target) {
        if (UnkWeakTarget* animation = reinterpret_cast<UnkSteamJetActor_l89aa8c*>(h->target)->animation) {
            base::reflection::refl_EmitU32(animation, 0xf4f16aa254fe9ff2ull, 0xf4061ff25a2163d6ull, 0,
                                           &g_action_blend_time_default, &g_anim_time_ref_start);
            UnkSteamJetListener_l89aa8c* listener = &self->animation_listener;
            UnkWeakTarget* track = self->link.Animation();
            if (WeakHandle* old = self->animation_listener.ref.handle) {
                if (UnkWeakTarget* target = old->target)
                    fn_710117b3f0(target, listener);
                ResetRef(&self->animation_listener.ref.handle);
            }
            if (track) {
                UnkWeakRef* ref = &self->animation_listener.ref;
                fn_7100316018(track, ref);
                fn_710117b3e8(self->animation_listener.ref.handle ? self->animation_listener.ref.handle->target
                                                                  : nullptr,
                              listener);
            }
            self->active = true;
            self->running = true;
            self->elapsed = 0;
            f32 length = fn_7101177e24(reinterpret_cast<UnkAnimationComponent*>(self->link.Animation()),
                                       0xf4061ff25a2163d6ull);
            self->duration = length * 2.0f + 3.5f;
        }
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->link.Target()),
                      reinterpret_cast<const u64*>(&g_unk_710164af20), false);
        WeakHandle* handle = self->link.Handle();
        if (handle && handle->target) {
            if (void* item = fn_71002b3b84(handle->target)) {
                CStrId* finished = reinterpret_cast<CStrId*>(g_unk_717272d610);
                fn_71009c0f1c(item, finished->data->Key());
                fn_71009c0fc8(static_cast<UnkNavMeshItem_b49*>(item), finished);
            }
        }
        if (UnkWaterTarget* water = fn_710089a1b0(self->link.Target()))
            fn_71007e6778(water, -1.0f);
    }
    if (WeakHandle* old = self->timeline_listener.ref.handle) {
        if (UnkWeakTarget* target = old->target)
            fn_7100a2d4d0(target, &self->timeline_listener);
        ResetRef(&self->timeline_listener.ref.handle);
    }
    return false;
}
