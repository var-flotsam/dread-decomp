// CAttackComponent (unit 2706): remembers a hit and, unless the target ignores it, sends the target a
// damage request built from the hit and the component's attack settings (virtual 0x190).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAttackComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassIgnoreMeleeHitReactionDamageTrack.h"
#include "reflected/CCharClassMeleeHitReactionTrack.h"
#include "reflected/CCharClassRotateToInstigatorHitColliderTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::global::StringPool;
using base::global::StringPoolEntry;


struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;

// Where and how a hit landed (0x30 bytes).
struct UnkHitInfo_l136314 {
    u32 id;                      // 0x0
    base::math::Vector3 point;   // 0x4
    base::math::Vector3 normal;  // 0x10
    base::math::Vector3 back;    // 0x1c
    u32 field_0x28;
    u32 flags;  // 0x2c

    UnkHitInfo_l136314() {}
    // A hit at `at` along `direction`, on no part.
    UnkHitInfo_l136314(const base::math::Vector3& at, const CVector3D& direction)
        : id(0xffffffff),
          point(at),
          normal(direction.x, direction.y, direction.z),
          back(-direction.x, -direction.y, -direction.z),
          field_0x28(0),
          flags(0x38) {}

    UnkHitInfo_l136314& operator=(const UnkHitInfo_l136314& other) {
        id = other.id;
        point = other.point;
        normal = other.normal;
        back = other.back;
        field_0x28 = other.field_0x28;
        flags = other.flags;
        return *this;
    }
};

struct UnkHitLink_l136314 {
    u8 pad_0x0[0x10];
    void* collider;  // 0x10
};

struct UnkHitMessage_l136314 {
    UnkHitLink_l136314* link;
    u8 pad_0x8[0x8];
    UnkHitInfo_l136314 info;  // 0x10
};

struct UnkHitOther_l136314 {
    u8 pad_0x0[0x20];
    u64 id;  // 0x20
};

struct UnkAttackGate_l136314 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkAttackActor_l136314 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkAttackGate_l136314* gate;  // 0x1b8
    u8 pad_0x1c0[0x220 - 0x1c0];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkIdList_l136314 {
    u64* data;
    u32 count;

    bool Contains(const u64& id) const {
        for (u64 i = 0; i < count; i++)
            if (data[i] == id)
                return true;
        return false;
    }
};

struct UnkAttackConfig_l136314 {
    u8 pad_0x0[0x58];
    CStrId damage_id;  // 0x58
    u8 pad_0x60[0x8];
    u32 flags;  // 0x68
    bool rotate_to_instigator;  // 0x6c
    u8 pad_0x6d[0x3];
    u32 field_0x70;
    bool field_0x74;
    bool field_0x75;
    u8 pad_0x76[0x2];
    s32 kind;  // 0x78
    bool field_0x7c;
    u8 pad_0x7d[0xd0 - 0x7d];
    UnkIdList_l136314 ignored;  // 0xd0
};

// The damage request (fn_71008c0c74 builds it, fn_71008c1558 tears it down).
struct UnkAttackRequest_l136314 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    bool field_0x18;
    u8 pad_0x19[0x3];
    s32 mode;  // 0x1c
    u8 pad_0x20[0x1];
    bool field_0x21;
    u8 pad_0x22[0x1];
    bool field_0x23;
    u8 pad_0x24[0x1];
    bool rotate_to_instigator;  // 0x25
    u8 pad_0x26[0x60 - 0x26];
    void* collider;  // 0x60
    UnkHitInfo_l136314 hit;  // 0x68
    UnkHitOther_l136314* other;  // 0x98
    u8 pad_0xa0[0x10];
    u32 field_0xb0;
    u32 flags;  // 0xb4
    StringPoolEntry* id;  // 0xb8: a CStrId's
    u8 pad_0xc0[0x8];
    s32 kind;  // 0xc8
    u8 pad_0xcc[0x8];
    bool field_0xd4;
    u8 pad_0xd5[0x2b];

    UnkAttackRequest_l136314() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkAttackRequest_l136314() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkAttackRequest_l136314) == 0x100, "request layout");

// What fn_71011368a0 finds for a hit: the damage id, its kind and its amount.
struct UnkAttackQuery_l136314 {
    CStrId id;
    s32 kind;
    f32 amount;

    UnkAttackQuery_l136314() : id(g_empty_str_id), kind(0x7fffffff), amount(-1.0f) {}
};

struct UnkAttackComponent_l136314 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkAttackActor_l136314* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkHitInfo_l136314 last_hit;  // 0x50
    u8 pad_0x80[0x130 - 0x80];
    UnkAttackConfig_l136314* config;  // 0x130

    s32 Send(UnkAttackActor_l136314* target, UnkAttackRequest_l136314* request, void* arg,
              UnkHitOther_l136314* other) {
        using Fn = s32 (*)(UnkAttackComponent_l136314*, UnkAttackActor_l136314*, UnkAttackRequest_l136314*, void*,
                            UnkHitOther_l136314*);
        return reinterpret_cast<Fn>(vtable[0x190 / 8])(this, target, request, arg, other);
    }
};

struct UnkAttackComponent_l1368a0;
struct UnkHit_l1368a0;
struct UnkDamageSource_l1368a0;

struct UnkAIAttackComponent_l135434;
struct UnkAttackTarget_l135434;
struct UnkDamageInfo_l135434;

static inline bool IsEmpty(const StringPoolEntry* id) {
    return id == &g_string_pool->empty;
}

static inline CVector3D Position(const UnkAttackActor_l136314* actor) {
    return CVector3D{actor->xform.m[0][3], actor->xform.m[1][3], actor->xform.m[2][3]};
}

// Holds `data` for an id that is to refer to it; `pool` is the pool its count was checked against.
static inline StringPoolEntry* Hold(StringPool*& pool, StringPoolEntry* data) {
    pool = g_string_pool;
    if (&pool->empty != data)
        ++data->ref_count;
    return data;
}

// Releases the string `id` refers to and makes it refer to `data`, which is held already.
static inline void ReleaseAndTake(StringPoolEntry*& id, StringPool* pool, StringPoolEntry* data) {
    if (pool) {
        if (id && id != &pool->empty) {
            --id->ref_count;
            if (id->ref_count == 0) {
                StringPool_Release(pool, id);
                pool = g_string_pool;
            }
        }
        id = &pool->empty;
    }
    id = data;
}

s32 fn_7101136314(UnkAIAttackComponent_l135434* component, UnkAttackTarget_l135434* actor, void* message,
                  UnkDamageInfo_l135434* info, s32 mode) {
    auto* self = reinterpret_cast<UnkAttackComponent_l136314*>(component);
    auto* target = reinterpret_cast<UnkAttackActor_l136314*>(actor);
    auto* hit = static_cast<UnkHitMessage_l136314*>(message);
    auto* other = reinterpret_cast<UnkHitOther_l136314*>(info);
    self->last_hit = hit->info;
    if (self->owner == target)
        return 0;
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, CCharClassMeleeHitReactionTrack::refl_GetClass())) {
        if (target->animation && fn_710117b348(target->animation, CCharClassIgnoreMeleeHitReactionDamageTrack::refl_GetClass()))
            return 0;
    } else if (!target) {
        return 0;
    }
    if (!target->gate || target->gate->state == 2)
        return 0;

    UnkAttackRequest_l136314 request;
    UnkAttackQuery_l136314 query;
    bool found = fn_71011368a0(reinterpret_cast<UnkAttackComponent_l1368a0*>(self), reinterpret_cast<UnkHit_l1368a0*>(hit),
                               reinterpret_cast<UnkDamageSource_l1368a0*>(&query));
    StringPool* pool;
    StringPoolEntry* damage_id;
    if (found && query.id.data != &g_string_pool->empty)
        damage_id = Hold(pool, query.id.data);
    else
        damage_id = Hold(pool, self->config->damage_id.data);
    ReleaseAndTake(request.id, pool, damage_id);
    if (found && query.amount >= 0.0f)
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), query.amount);
    else if (IsEmpty(request.id))
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 0.0f);
    else
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), fn_7100789f5c(reinterpret_cast<const CStrId*>(&request.id)));

    request.kind = found && query.kind != 0x7fffffff ? query.kind : 0;
    if (mode == 1 && (request.kind < 3 || request.kind > 5))
        request.kind = self->config->kind;

    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    AssignRef(&request.target, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(target)));

    request.flags = self->config->flags;
    if (self->config->rotate_to_instigator) {
        request.rotate_to_instigator = true;
    } else {
        UnkAnimationComponent* own = self->owner->animation;
        request.rotate_to_instigator = own && fn_710117b348(own, CCharClassRotateToInstigatorHitColliderTrack::refl_GetClass());
    }
    request.field_0xb0 = self->config->field_0x70;
    request.field_0x21 = self->config->field_0x74;
    request.field_0x18 = self->config->field_0x75;
    request.field_0x23 = self->config->field_0x7c;

    if (hit->info.flags & 0x20) {
        request.hit = hit->info;
    } else {
        CVector3D offset = Position(target) - Position(self->owner);
        request.hit = UnkHitInfo_l136314(hit->info.point, offset * (1.0f / (Length(offset) + 0.0001f)));
    }
    request.collider = hit->link ? hit->link->collider : nullptr;
    request.other = other;

    request.field_0xd4 = true;
    if (other && self->config->ignored.Contains(other->id))
        request.field_0xd4 = false;
    request.mode = mode;
    return self->Send(target, &request, nullptr, other);
}
