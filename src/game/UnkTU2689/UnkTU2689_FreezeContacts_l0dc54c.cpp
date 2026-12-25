// Unit 2689 (player movement): in either of two game modes, sends each freezable actor in the movement's
// contacts a request built from the reversed contact, then clears its "frozenplatform" collision shapes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAINavigationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CCollisionComponent.h"
#include "game/CDroppableLifeComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkGameManager.h"
#include "game/UnkMove_b152.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;
struct UnkEntry;
struct UnkDamageTarget_l7ffa70;
struct UnkDamageRequest_l7ffa70;

struct UnkSpanArg_b152 {
    const void* data;
    u64 count;
};

// A vector copied a component at a time.
struct UnkVec3_l0dc54c {
    f32 x;
    f32 y;
    f32 z;

    UnkVec3_l0dc54c& operator=(const UnkVec3_l0dc54c& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// A contact's segment: its two ends and the position along it.
struct UnkSegment_l0dc54c {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    UnkVec3_l0dc54c start;  // 0x10
    UnkVec3_l0dc54c end;    // 0x1c
    f32 t;                  // 0x28
    f32 field_0x2c;

    UnkSegment_l0dc54c& operator=(const UnkSegment_l0dc54c& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        start = other.start;
        end = other.end;
        t = other.t;
        field_0x2c = other.field_0x2c;
        return *this;
    }

    // Turns the segment round.
    void Reverse() {
        const UnkVec3_l0dc54c old_start = start;
        start = end;
        end = old_start;
        t = 1.0f - t;
    }
};

struct UnkCollision_l0dc54c {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x10];
    UnkWeakTarget* owner;  // 0x18
};

struct UnkContactLink_l0dc54c {
    u8 pad_0x0[0x10];
    UnkCollision_l0dc54c* collision;  // 0x10
};

struct UnkContactObj_l0dc54c {
    u8 pad_0x0[0x10];
    UnkContactLink_l0dc54c* link;  // 0x10
};

struct UnkContact_l0dc54c {
    UnkContactObj_l0dc54c* obj;
    u8 pad_0x8[0x8];
    UnkSegment_l0dc54c segment;  // 0x10
    u8 pad_0x40[0x8];
};
static_assert(sizeof(UnkContact_l0dc54c) == 0x48, "contact size");

struct UnkFrozenLife_l0dc54c {
    u8 pad_0x0[0x50];
    f32 field_0x50;
    u8 pad_0x54[0x1c];
    s32 state;  // 0x70
};

struct UnkFrozenRequest_l0dc54c {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x48];
    UnkContactLink_l0dc54c* link;  // 0x60
    UnkSegment_l0dc54c segment;    // 0x68
    UnkShape* shape;               // 0x98
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x48];

    UnkFrozenRequest_l0dc54c() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkFrozenRequest_l0dc54c() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkFrozenRequest_l0dc54c) == 0x100, "request layout");

// The shape entries the collision component collects, as this function reads them.
struct UnkShapeEntry_l0dc54c {
    u8 pad_0x0[0x28];
    UnkEntry* field_0x28;
};

// GetWeakHandle (game_s2/WeakHandle.h) with the new handle's count cleared before its vtable is set.
static inline WeakHandle* Handle_l0dc54c(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

void fn_71010dc54c(UnkMove_b152* self, UnkSpanArg_b152* span) {
    const bool first_mode = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    const bool second_mode = fn_7100df5a4c(g_unk_7101d47310);
    if (!first_mode && !second_mode)
        return;
    const UnkContact_l0dc54c* contact = static_cast<const UnkContact_l0dc54c*>(span->data);
    const UnkContact_l0dc54c* contacts_end = contact + span->count;
    for (; contact != contacts_end; ++contact) {
        UnkContactLink_l0dc54c* link = contact->obj ? contact->obj->link : nullptr;
        if (!link)
            continue;
        UnkCollision_l0dc54c* collision = link->collision;
        if (!collision)
            continue;
        if (!fn_710009d50c(collision->vf_0x0(), fn_710085fc44()))
            continue;
        UnkWeakTarget* actor = collision->owner;
        if (!actor)
            continue;
        UnkWeakTarget* frozen = fn_71006f4a30(actor);
        UnkFrozenLife_l0dc54c* life =
            static_cast<UnkFrozenLife_l0dc54c*>(fn_71007bb940(reinterpret_cast<UnkEntity_b0165*>(actor)));
        if (!life)
            continue;
        if (life->state == 2)
            continue;
        if (!frozen)
            continue;
        if (!fn_71007f9f20(frozen))
            continue;
        if (fn_71007f9fd0(reinterpret_cast<UnkFrostbiteComponent*>(frozen)))
            continue;

        UnkFrozenRequest_l0dc54c request;
        request.segment = contact->segment;
        request.segment.Reverse();
        request.link = contact->obj ? contact->obj->link : nullptr;
        request.shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(self));
        AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->actor)));
        AssignRef(&request.target, Handle_l0dc54c(actor));
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), life->field_0x50);
        request.flags = first_mode ? 0x2000000 : (second_mode ? 0x8000 : 0);
        fn_7101160e70(reinterpret_cast<UnkDamageTarget_l7ffa70*>(life),
                      reinterpret_cast<UnkDamageRequest_l7ffa70*>(&request));

        UnkOut_71008651c8 shapes(0xf);
        {
            const CStrId key("frozenplatform", true);
            CCollisionComponent_CollectRecordsBySecondaryId(reinterpret_cast<UnkStruct_71008651c8*>(collision),
                                                            reinterpret_cast<void* const*>(&key), &shapes);
        }
        for (UnkStruct_71008651c8_Entry* entry : shapes)
            fn_7100d35a98(reinterpret_cast<UnkShapeEntry_l0dc54c*>(entry)->field_0x28, false);
        shapes.Free();
    }
}
