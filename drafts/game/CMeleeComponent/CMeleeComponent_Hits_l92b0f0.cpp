// CMeleeComponent's unit (tools/tu_map.py unit 1421): while the owner plays a melee damage track that checks
// colliders, queries the collision tree with the melee collider and sends a damage request for every
// collision component found whose actor was not hit yet. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CDroppableComponent.h"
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
#include "reflected/CCharClassMeleeDamageProgressiveArcTrack.h"
#include "reflected/CCharClassMeleeDamageTrack.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkMelee2_ovb0041;
struct UnkMeleeVictim_ovb0041;
bool fn_710092e4e8(UnkMelee2_ovb0041* self, UnkMeleeVictim_ovb0041* victim);
bool fn_710092e0a8(UnkMelee2_ovb0041* self, const base::math::CVector3D* pos, UnkMeleeVictim_ovb0041* victim,
                   void* extra, bool meleeable, f32 scale);
const base::global::CStrId* fn_710092dfd4(bool second);
UnkWeakTarget* fn_7100726598(void* owner);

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
    s32 index;                          // 0x18
};

struct UnkMeleeHitRef_l92b0f0 : UnkRefObject {
    UnkMeleeHitLink_l92b0f0* link;  // 0x10
};

struct UnkMeleePoint_l92b0f0 {
    f32 x;
    f32 y;
    f32 z;
};

#pragma pack(push, 4)
struct UnkMeleeHit_l92b0f0 {
    UnkMeleeHitRef_l92b0f0* ref;
    UnkRefObject* second;
    u8 pad_0x10[4];
    UnkMeleePoint_l92b0f0 position;  // 0x14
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
struct UnkMelee_l92b0f0 {
    u8 pad_0x0[0x30];
    UnkMeleeOwner_l92b0f0* owner;  // 0x30
    u8 pad_0x38[0x60];
    bool second;  // 0x98
    u8 pad_0x99[0x47];
    u32 hit_count;                           // 0xe0
    UnkMeleeVictim_l92b0f0* hit_victims[1];  // 0xe4

    // Whether the victim was hit already.
    bool WasHit(UnkMeleeVictim_l92b0f0* victim) {
        UnkMeleeVictim_l92b0f0** end = hit_victims + hit_count;
        for (UnkMeleeVictim_l92b0f0** p = hit_victims; p != end; ++p) {
            if (*p == victim)
                return true;
        }
        return false;
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkMelee_l92b0f0, hit_victims) == 0xe4, "melee layout");

void fn_710092b970(UnkMelee_l92b0f0* self, UnkMeleeVictim_l92b0f0* victim, UnkCollisionObject* collider,
                   UnkMeleeHit_l92b0f0* hit, UnkMeleeRequest_l92b0f0* request);

static const u64 kMeleeTrackKey_l92b0f0 = 0xf4061ff25a2163d6ull;

void fn_710092b0f0(UnkMelee_l92b0f0* self) {
    UnkAnimationComponent* ownerAnim = self->owner->anim;
    UnkTrackQuery query = {fn_7100d19258(), nullptr, -1.0f};
    fn_710117b08c(ownerAnim, &query);
    if (!query.result || !static_cast<CCharClassMeleeDamageTrack*>(query.result)->bCheckCollider)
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
        if (!fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44()))
            continue;
        UnkMeleeVictim_l92b0f0* victim = object->victim;
        if (self->WasHit(victim))
            continue;

        base::math::CVector3D pos = {0.0f, 0.0f, 0.0f};
        if (fn_710009d50c(object->refl_GetDynamicClass(), fn_7100723914())) {
            s32 index = it->ref->link->index;
            UnkMeleeBillboards_l92b0f0* billboards =
                reinterpret_cast<UnkMeleeBillboards_l92b0f0*>(fn_7100726598(victim));
            UnkMeleePart_l92b0f0* part = nullptr;
            if (billboards->part_count > index && billboards->parts)
                part = &billboards->parts[index];
            UnkVec3Result at = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(part));
            pos = {at.x, at.y, at.z};
        } else {
            f32 x = victim->x, y = victim->y, z = victim->z;
            pos = {x, y, z};
        }

        f32 scale = 1.0f;
        if (UnkAnimationComponent* anim = self->owner->anim) {
            UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101177d2c(anim, kMeleeTrackKey_l92b0f0));
            f32 frame = fn_7101177ea0(anim, kMeleeTrackKey_l92b0f0);
            UnkTimelineEvent* event = fn_710006bb80(frame, &timeline->events, CCharClassMeleeDamageProgressiveArcTrack::refl_GetClass(), timeline->frame_count);
            if (event) {
                f32 progress = (frame - event->start) / (event->end - event->start);
                scale = !(progress <= 0.0f) ? (!(progress >= 1.0f) ? progress : 1.0f) + 0.0f : 0.0f;
            }
        }

        UnkWeakTarget* attacked = fn_7100726598(victim) ? nullptr : reinterpret_cast<UnkWeakTarget*>(victim);
        bool meleeable = fn_710092e4e8(reinterpret_cast<UnkMelee2_ovb0041*>(self),
                                       reinterpret_cast<UnkMeleeVictim_ovb0041*>(victim));
        if (!fn_710092e0a8(reinterpret_cast<UnkMelee2_ovb0041*>(self), &pos,
                           reinterpret_cast<UnkMeleeVictim_ovb0041*>(attacked), &it->position, meleeable, scale))
            continue;

        UnkMeleeRequest_l92b0f0 request;
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 0.0f);
        request.link = it->ref ? it->ref->link : nullptr;
        if (UnkAnimationComponent* anim = self->owner->anim) {
            if (fn_710117b348(anim, fn_7100c13dd8()))
                request.flags = 0x40000;
        }
        fn_710092b970(self, victim, collider, it, &request);
    }
}
