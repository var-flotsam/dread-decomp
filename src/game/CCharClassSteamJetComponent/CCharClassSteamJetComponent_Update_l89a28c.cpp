// CCharClassSteamJetComponent unit (tools/tu_map.py): the update. While the jet runs (+0x1fc) it advances its
// timer and passes the progress to its own vtable slot 0x170; then it either sets a level from two actors'
// heights or eases the current level (+0xe0) towards a target and hands it to the jet actor's component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include "base/CountedRef.h"
#include "game/CComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkParent;

struct UnkSteamJetActor_l89a28c {
    u8 pad_0x0[0x54];
    f32 height;  // 0x54
};

// The actor a link refers to, while it lives; other threads may clear it.
struct UnkLinked_l89a28c : base::RefCounted {
    std::atomic<UnkSteamJetActor_l89a28c*> actor;  // 0x10

    UnkSteamJetActor_l89a28c* Actor() const { return actor.load(std::memory_order_relaxed); }
};

// A lazily resolved link: while the state is 1 the source is looked up into the handle.
struct UnkLazyLink_l89a28c {
    u8 source[0x28];
    u32 state;  // 0x28
    u32 pad_0x2c;
    base::CountedRef handle;  // 0x30
};

// A component that shows a level (vtable slot 0x170).
struct UnkLevelView_l89a28c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void SetLevel(f32 value);  // 0x170
};

// The same slot as FollowActors calls it. The slot has one type; this second one, whose bool is never read, is not
// shown by the game: it only keeps that call from being merged with the others.
struct UnkLevelResultView_l89a28c {
    void** vtable;

    bool SetLevel(f32 value) {
        return reinterpret_cast<bool (*)(UnkLevelResultView_l89a28c*, f32)>(vtable[0x170 / 8])(this, value);
    }
};

struct UnkSteamJet_l89a28c : UnkLevelView_l89a28c {
    u8 pad_0x8[0xe0 - 0x8];
    f32 level;        // 0xe0
    f32 start;        // 0xe4
    f32 target;       // 0xe8
    f32 duration;     // 0xec
    f32 elapsed;      // 0xf0
    u8 pad_0xf4[0x100 - 0xf4];
    UnkLazyLink_l89a28c base_actor;  // 0x100
    u8 pad_0x138[0x140 - 0x138];
    UnkLazyLink_l89a28c jet_actor;   // 0x140
    u8 pad_0x178[0x1f4 - 0x178];
    f32 scale;        // 0x1f4
    u8 pad_0x1f8[0x1fc - 0x1f8];
    bool running;     // 0x1fc
    f32 total;        // 0x200
    f32 time;         // 0x204
    bool from_actors; // 0x208
};
static_assert(__builtin_offsetof(UnkSteamJet_l89a28c, jet_actor) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkSteamJet_l89a28c, from_actors) == 0x208, "layout");

static inline void ResolveBase(UnkSteamJet_l89a28c* self) {
    if (self->base_actor.state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->base_actor.source);
            fn_710031d208(&self->base_actor.handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->base_actor.state = 2;
    }
}

static inline void ResolveJet(UnkSteamJet_l89a28c* self) {
    if (self->jet_actor.state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->jet_actor.source);
            fn_710031d208(&self->jet_actor.handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->jet_actor.state = 2;
    }
}

static inline const UnkLinked_l89a28c* LinkedBase(UnkSteamJet_l89a28c* self) {
    ResolveBase(self);
    return static_cast<const UnkLinked_l89a28c*>(self->base_actor.handle.ptr);
}

static inline const UnkLinked_l89a28c* LinkedJet(UnkSteamJet_l89a28c* self) {
    ResolveJet(self);
    return static_cast<const UnkLinked_l89a28c*>(self->jet_actor.handle.ptr);
}

static inline UnkLevelView_l89a28c* ViewOf(UnkSteamJetActor_l89a28c* actor) {
    return static_cast<UnkLevelView_l89a28c*>(fn_710082e510(actor));
}

static inline void SetJetLevel(UnkSteamJet_l89a28c* self, f32 value) {
    const UnkLinked_l89a28c* linked = LinkedJet(self);
    if (linked && linked->Actor()) {
        if (UnkLevelView_l89a28c* view = ViewOf(linked->Actor()))
            view->SetLevel(value);
    }
}

// Sets the level from the height between the two actors.
static inline void FollowActors(UnkSteamJet_l89a28c* self) {
    const UnkLinked_l89a28c* jet = LinkedJet(self);
    if (jet && jet->Actor()) {
        const f32 top = jet->Actor()->height;
        const UnkLinked_l89a28c* base = LinkedBase(self);
        const f32 scale = self->scale;
        self->level = self->start = self->target = (top - base->Actor()->height) / scale;
        const UnkLinked_l89a28c* linked = LinkedJet(self);
        if (void* view = fn_710082e510(linked ? linked->Actor() : nullptr))
            static_cast<UnkLevelResultView_l89a28c*>(view)->SetLevel(self->level);
    }
}

// Eases the level towards its target, and ends the run once it is there.
static inline void EaseLevel(UnkSteamJet_l89a28c* self, f32 dt) {
    const f32 level = self->level;
    const f32 target = self->target;
    if (level - 1e-5f <= target && level + 1e-5f >= target) {
        SetJetLevel(self, 0.0f);
        self->SetLevel(1.0f);
        self->running = false;
    } else {
        self->elapsed += dt;
        f32 value = target;
        if (self->elapsed < self->duration) {
            f32 t = self->elapsed / self->duration;
            t = !(t >= 1.0f) ? t : 1.0f;
            value = self->start + t * (target - self->start);
        }
        self->level = value;
        SetJetLevel(self, value);
    }
}

// CLEANUP(steering): call type: keeps FollowActors' call of slot 0x170 apart from the others
void fn_710089a28c(UnkSteamJet_l89a28c* self, f32 dt) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    if (self->running) {
        self->time += dt;
        self->SetLevel(self->time / self->total);
        if (self->from_actors)
            FollowActors(self);
        else
            EaseLevel(self, dt);
    }
}
