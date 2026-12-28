// CCharClassSteamJetComponent's unit: handles a message that has flag 0x80 and one of 0xe set (+0xb4) while
// the component's flag at +0xf4 is clear: marks the owner (+0x30) with g_unk_710164af20 (fn_7100d7c828), moves
// the component's listener (+0x198) onto the owner's timeline (+0x2e8), clears a byte of what fn_710035379c
// returns for the owner, and sets 0x1000 in the flags of the owner's "collision" object. Returns false.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CTimelineComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

extern u64 g_unk_710164af20;

struct UnkSteamJetNode_l89a7c0 {
    u8 pad_0x0[0x3d];
    u8 field_0x3d;
};

struct UnkSteamJetFlagged_l89a7c0 {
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
    virtual u32 vf_0x58();
    virtual void vf_0x60(u32 flags);
};

struct UnkSteamJetMessage_l89a7c0 {
    u8 pad_0x0[0xb4];
    u32 flags;
};

// A listener on a timeline: the callback with its context, and the weak handle of what it listens to.
struct UnkSteamJetLink_l89a7c0 {
    u8 pad_0x0[0x18];
    UnkRefPtr track;  // 0x18

    // Stops listening to what the handle points at, and drops the handle.
    void Detach() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_7100a2d4d0(target, this);
            ResetRef(&track.ptr);
        }
    }
    // Listens to `timeline` instead.
    void Attach(UnkTimelineComponent* timeline) {
        Detach();
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_710082efe8(timeline, &ref->handle);
        fn_7100a2d4c8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkSteamJetOwner_l89a7c0 {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x40];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkSteamJetComponent_l89a7c0 {
    u8 pad_0x0[0x30];
    UnkSteamJetOwner_l89a7c0* owner;  // 0x30
    u8 pad_0x38[0xbc];
    bool field_0xf4;
    u8 pad_0xf5[0xa3];
    UnkSteamJetLink_l89a7c0 link;  // 0x198
};
static_assert(__builtin_offsetof(UnkSteamJetComponent_l89a7c0, link) == 0x198, "layout");

bool fn_710089a7c0(UnkSteamJetComponent_l89a7c0* self, UnkActor* unused, UnkSteamJetMessage_l89a7c0* message) {
    u32 flags = message->flags;
    if (!(flags & 0x80) || !(flags & 0xe) || self->field_0xf4)
        return false;
    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164af20, false);
    if (UnkTimelineComponent* timeline = self->owner->timeline)
        self->link.Attach(timeline);
    if (auto* node = static_cast<UnkSteamJetNode_l89a7c0*>(fn_710035379c(self->owner)))
        node->field_0x3d = 0;
    if (UnkCollisionContainer* collision = self->owner->collision) {
        UnkSteamJetFlagged_l89a7c0* object;
        {
            CStrId name("collision", true);
            object = reinterpret_cast<UnkSteamJetFlagged_l89a7c0*>(fn_71008640a4(collision, &name));
        }
        if (object)
            object->vf_0x60(object->vf_0x58() | 0x1000);
    }
    return false;
}
