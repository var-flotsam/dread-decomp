// CMeleeComponent's unit: while the owner plays a melee damage track that checks colliders, queries the
// collision tree with the melee collider and sends a damage request for every collision component found
// whose actor was not hit yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CBillboardCollisionComponent.h"
#include "game/CDroppableComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTimeline.h"
#include "game/UnkTimelineEvent.h"
#include "game/UnkVec3Result.h"
#include "game/nn/time.h"
#include "game_s2/UnkRefObject.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CBillboardCollisionComponent.h"
#include "reflected/CCharClassDashMeleeDamageTrack.h"
#include "reflected/CCharClassMeleeDamageProgressiveArcTrack.h"
#include "reflected/CCharClassMeleeDamageTrack.h"
#include "reflected/CCollisionComponent.h"
#include "types.h"

#include <algorithm>

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkMelee2_ovb0041;
struct UnkMeleeVictim_ovb0041;
bool fn_710092e4e8(UnkMelee2_ovb0041* self, UnkMeleeVictim_ovb0041* victim);

struct UnkMelee_l92b738;
struct UnkMeleeActor_l92b738;
struct UnkMeleeRequest_l92b738;
struct UnkMeleeHit_l92b738;

struct UnkMeleeVictim_l92b0f0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

// The collision component of a hit: its +0x30 is the victim.
struct UnkMeleeCollision_l92b0f0 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkMeleeVictim_l92b0f0* victim;  // 0x30
};

// The billboard parts of a billboard collision component's victim.
struct UnkMeleePart_l92b0f0 {
    u8 pad_0x0[0x148];
};
struct UnkMeleeBillboards_l92b0f0 {
    u8 pad_0x0[0x50];
    UnkMeleePart_l92b0f0* parts;  // 0x50
    u8 pad_0x58[0xb8];
    s32 part_count;  // 0x110
};

struct UnkMeleeHitLink_l92b0f0 {
    u8 pad_0x0[0x10];
    UnkMeleeCollision_l92b0f0* object;  // 0x10
    u64 part;                           // 0x18
};

struct UnkMeleeHitRef_l92b0f0 : UnkRefObject {
    UnkMeleeHitLink_l92b0f0* link;  // 0x10
};

#pragma pack(push, 4)
struct UnkMeleeHit_l92b0f0 {
    UnkMeleeHitRef_l92b0f0* ref;
    UnkRefObject* second;
    u8 pad_0x10[4];
    CVector3D position;  // 0x14
    u8 pad_0x20[0x28];

    // The collision component hit, when it is there.
    UnkMeleeCollision_l92b0f0* Object() const {
        if (!ref || !ref->link)
            return nullptr;
        return ref->link->object;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkMeleeHit_l92b0f0) == 0x48, "hit");

static inline void ReleaseRef_l92b0f0(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

#pragma pack(push, 4)
// The hits of one query (vtable g_unk_7101a70eb0).
struct UnkMeleeHitList_l92b0f0 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkMeleeHit_l92b0f0)];  // 0xc

    UnkMeleeHitList_l92b0f0() : count(0) { vtable = g_unk_7101a70eb0 + 2; }

    UnkMeleeHit_l92b0f0* items() { return reinterpret_cast<UnkMeleeHit_l92b0f0*>(storage); }

    ~UnkMeleeHitList_l92b0f0() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l92b0f0(items()[i].second);
            ReleaseRef_l92b0f0(items()[i].ref);
        }
        count = 0;
    }
};
#pragma pack(pop)

struct UnkMeleeRequest_l92b0f0 {
    u8 pad_0x0[0x60];
    UnkMeleeHitLink_l92b0f0* link;  // 0x60
    u8 pad_0x68[0x4c];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x48];

    UnkMeleeRequest_l92b0f0() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkMeleeRequest_l92b0f0() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkMeleeRequest_l92b0f0) == 0x100, "request layout");

struct UnkMeleeOwner_l92b0f0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* anim;  // 0x220
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0
};

#pragma pack(push, 4)
// The victims already hit, in place.
struct UnkMeleeVictimList_l92b0f0 {
    void** vtable;
    u32 count;
    u8 storage[8];  // 0xc, more follow

    UnkMeleeVictim_l92b0f0** begin() { return reinterpret_cast<UnkMeleeVictim_l92b0f0**>(storage); }
    UnkMeleeVictim_l92b0f0** end() { return begin() + count; }
};

struct UnkMelee_l92b0f0 {
    u8 pad_0x0[0x30];
    UnkMeleeOwner_l92b0f0* owner;  // 0x30
    u8 pad_0x38[0x60];
    bool second;  // 0x98
    u8 pad_0x99[0x3f];
    UnkMeleeVictimList_l92b0f0 victims_hit;  // 0xd8
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkMelee_l92b0f0, victims_hit) == 0xd8, "melee layout");

static const u64 kMeleeTrackKey_l92b0f0 = 0xf4061ff25a2163d6ull;

static inline bool ChecksColliders_l92b0f0(UnkAnimationComponent* anim) {
    UnkTrackQuery query = {fn_7100d19258(), nullptr, -1.0f};
    fn_710117b08c(anim, &query);
    return query.result && static_cast<CCharClassMeleeDamageTrack*>(query.result)->bCheckCollider;
}

static inline f32 Clamp01_l92b0f0(f32 t) {
    if (t <= 0.0f)
        return 0.0f;
    return !(t >= 1.0f) ? t : 1.0f;
}

static inline f32 Lerp_l92b0f0(f32 from, f32 to, f32 t) { return from + (to - from) * t; }

// How far the progressive arc track playing has gone (0 to 1), or 1 when there is none.
static inline f32 ArcProgress_l92b0f0(UnkAnimationComponent* anim) {
    if (anim) {
        UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101177d2c(anim, kMeleeTrackKey_l92b0f0));
        f32 frame = fn_7101177ea0(anim, kMeleeTrackKey_l92b0f0);
        const base::reflection::CClass* cls = CCharClassMeleeDamageProgressiveArcTrack::refl_GetClass();
        UnkTimelineEvent* event = fn_710006bb80(frame, &timeline->events, cls, timeline->frame_count);
        if (event) {
            f32 t = (frame - event->start) / (event->end - event->start);
            return Lerp_l92b0f0(0.0f, 1.0f, Clamp01_l92b0f0(t));
        }
    }
    return 1.0f;
}

struct UnkMeleeUpdate_l929558;

void fn_710092b0f0(UnkMeleeUpdate_l929558* melee) {
    UnkMelee_l92b0f0* self = reinterpret_cast<UnkMelee_l92b0f0*>(melee);
    if (!ChecksColliders_l92b0f0(self->owner->anim))
        return;

    UnkCollisionObject* collider = fn_71008640a4(self->owner->collision, fn_710092dfd4(self->second));
    if (!collider)
        return;

    UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
    UnkTree* tree = static_cast<UnkTree*>(world ? world->field_0x820 : nullptr);
    UnkMeleeHitList_l92b0f0 hits;
    if (!fn_7100d5bfbc(tree, 0x40001080, reinterpret_cast<UnkBvhCollider*>(collider), &hits, 0))
        return;

    for (UnkMeleeHit_l92b0f0* it = hits.items(); it != hits.items() + hits.count; ++it) {
        UnkMeleeCollision_l92b0f0* object = it->Object();
        if (!object)
            continue;
        if (!fn_710009d50c(object->refl_GetDynamicClass(), CCollisionComponent::refl_GetClass()))
            continue;
        UnkMeleeVictim_l92b0f0* victim = object->victim;
        if (std::find(self->victims_hit.begin(), self->victims_hit.end(), victim) != self->victims_hit.end())
            continue;

        CVector3D pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        if (fn_710009d50c(object->refl_GetDynamicClass(), CBillboardCollisionComponent::refl_GetClass())) {
            s32 index = static_cast<s32>(it->ref->link->part);
            UnkMeleeBillboards_l92b0f0* billboards =
                reinterpret_cast<UnkMeleeBillboards_l92b0f0*>(fn_7100726598(victim));
            UnkMeleePart_l92b0f0* part = nullptr;
            if (billboards->part_count > index && billboards->parts)
                part = &billboards->parts[index];
            UnkVec3Result at = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(part));
            pos = reinterpret_cast<const CVector3D&>(at);
        } else {
            UnkMeleeVictim_l92b0f0* at = object->victim;
            pos = {at->x, at->y, at->z};
        }

        f32 scale = ArcProgress_l92b0f0(self->owner->anim);

        UnkWeakTarget* attacked = fn_7100726598(victim) ? nullptr : reinterpret_cast<UnkWeakTarget*>(victim);
        if (!fn_710092e0a8(reinterpret_cast<UnkMelee2_ovb0041*>(self), &pos,
                           reinterpret_cast<UnkMeleeVictim_ovb0041*>(attacked), &it->position,
                           fn_710092e4e8(reinterpret_cast<UnkMelee2_ovb0041*>(self),
                                         reinterpret_cast<UnkMeleeVictim_ovb0041*>(victim)),
                           scale))
            continue;

        UnkMeleeRequest_l92b0f0 request;
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 0.0f);
        request.link = it->ref ? it->ref->link : nullptr;
        if (UnkAnimationComponent* anim = self->owner->anim) {
            if (fn_710117b348(anim, fn_7100c13dd8()))
                request.flags = 0x40000;
        }
        fn_710092b970(reinterpret_cast<UnkMelee_l92b738*>(self),
                      reinterpret_cast<UnkMeleeActor_l92b738*>(victim),
                      reinterpret_cast<UnkWeakTarget*>(collider),
                      reinterpret_cast<UnkMeleeRequest_l92b738*>(it),
                      reinterpret_cast<UnkMeleeHit_l92b738*>(&request));
    }
}
