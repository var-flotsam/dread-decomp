// CMeleeComponent unit: clears the pending flag (+0x90) and resets the owner's collision container, then,
// when the hit has a linked actor, picks the collider to attack with (the hit's own when its flags have
// 0x100, else the container's by mask or by two table names), builds a request and passes it on.
// Names and layouts are placeholders.
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTakumakuRequest;
struct UnkTakumakuSettings;
void fn_71006d4d4c(UnkTakumakuRequest* self, UnkWeakTarget* owner, const UnkTakumakuSettings* src,
                   UnkWeakTarget* other);

struct UnkColliderShape_b44a2;
struct UnkCollisionComponent_b44a2;
UnkColliderShape_b44a2* fn_71008642c4(UnkCollisionComponent_b44a2* self, u32 mask);

char* fn_7100861048(char* p0);

struct UnkMeleeActor_l92b738 {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* collision;
};

struct UnkMeleeLink_l92b738 {
    u8 pad_0x0[0x10];
    UnkMeleeActor_l92b738* actor;
};

struct UnkMeleeCollider_l92b738 {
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
    virtual u32 vf_0x58();  // the collider's flags
};

struct UnkMeleeHit_l92b738 {
    u8 pad_0x0[8];
    UnkMeleeLink_l92b738* target;
    UnkMeleeLink_l92b738* source;
    u8 pad_0x18[0x60 - 0x18];
    UnkMeleeCollider_l92b738* collider;
    u8 settings[0x98 - 0x68];
    UnkWeakTarget* other;
};

struct UnkMelee_l92b738 {
    u8 pad_0x0[0x30];
    UnkMeleeActor_l92b738* owner;
    u8 pad_0x38[0x90 - 0x38];
    bool pending;
};

// A counted reference to a weak handle, dropped when it goes out of scope.
struct UnkMeleeRef_l92b738 {
    WeakHandle* handle;

    ~UnkMeleeRef_l92b738() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

// What fn_71006d4d4c builds: weak references to the collider and the other object, and the settings.
struct UnkMeleeRequest_l92b738 {
    UnkMeleeRef_l92b738 owner;
    UnkMeleeRef_l92b738 other;
    u8 settings[0x38];
};

void fn_710092b970(UnkMelee_l92b738* self, UnkMeleeActor_l92b738* actor, UnkWeakTarget* other,
                   UnkMeleeRequest_l92b738* request, UnkMeleeHit_l92b738* hit);

void fn_710092b738(UnkMelee_l92b738* self, UnkMeleeHit_l92b738* hit) {
    if (self->pending) {
        self->pending = false;
        fn_7100861048(reinterpret_cast<char*>(self->owner->collision));
    }
    if (!hit->target || !hit->target->actor)
        return;

    void* collider;
    if (hit->collider && (hit->collider->vf_0x58() & 0x100))
        collider = hit->collider;
    else
        collider = fn_71008642c4(reinterpret_cast<UnkCollisionComponent_b44a2*>(hit->source->actor->collision), 0x100);
    if (!collider) {
        // The table's string id at +0x978 has no member of its own.
        collider = fn_71008640a4(hit->source->actor->collision,
                                 reinterpret_cast<const base::global::CStrId*>(GameManagerIdTable().pad_0x978));
        if (!collider)
            collider = fn_71008640a4(hit->source->actor->collision, &GameManagerIdTable().field_0x18c0);
    }

    UnkMeleeRequest_l92b738 request;
    fn_71006d4d4c(reinterpret_cast<UnkTakumakuRequest*>(&request), static_cast<UnkWeakTarget*>(collider),
                  reinterpret_cast<const UnkTakumakuSettings*>(hit->settings), hit->other);
    fn_710092b970(self, hit->source ? hit->source->actor : nullptr, hit->other, &request, hit);
}
