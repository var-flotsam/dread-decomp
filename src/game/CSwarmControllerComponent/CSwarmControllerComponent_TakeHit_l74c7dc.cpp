// CSwarmControllerComponent's unit: a swarm group takes a hit. By the hit's damage flags it damages the members in an
// area, on the shot's path or touching a circle, releases members in every group (missiles, melee), or starts an
// effect on the nearest one, and returns how the hit counts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDamageSourceFactor.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkCollider.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2560.h"
#include "game/UnkVec3Result.h"
#include "reflected/CCharClassSwarmControllerComponent.h"
#include "reflected/CSwarmControllerComponent/CTunableSwarmDamage.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern "C" int rand();
extern CSwarmControllerComponent::CTunableSwarmDamage g_tunable_swarm_damage;
extern u8 g_unk_710164a9f0[];

struct UnkFlockingSwarm_l738edc;
struct UnkSwarmMember_l738edc;
struct UnkSwarmTarget_A5_b65;
struct UnkSwarmBound_A5_b65;
struct UnkSwarmController_l74d654;
struct UnkSearcher_l74d654;
struct UnkMemberList_l74d654;
struct UnkMember_l74d654;
struct UnkSwarmNear_l74d808;
struct UnkGroupCallback_l74d808;
struct UnkSwarmController_ovb6;
struct UnkSwarmGroup_ovb6;
struct UnkSwarmController_l74b57c;
struct UnkSwarmMember_l74b57c;
struct UnkBillboardCollision_l724aa8;
struct UnkBillboardItem_l724aa8;
struct UnkShape_l724aa8;
struct UnkTransform_l724aa8;
struct UnkOffsetObj_1159_l7452d0;

void fn_710074d200(void* owner, void* arg, void* b, UnkSwarmTarget_A5_b65* target, bool flag, f32 value);
void fn_710074ea28(UnkSwarmBound_A5_b65* self, void* arg);
void fn_710074d654(UnkSwarmController_l74d654* self, f32 extra, UnkSearcher_l74d654* searcher,
                   UnkMemberList_l74d654* list, UnkMember_l74d654** outMember, Vector3* outHit);
void fn_710074d808(UnkSwarmNear_l74d808* self, f32 extra, const base::math::CVector2D* point,
                   UnkGroupCallback_l74d808* callback);
s32 fn_710074d95c(UnkSwarmController_ovb6* controller, UnkSwarmGroup_ovb6* group, void* centre_at, f32 radius,
                  f32 chance, s32 min_count, s32 max_count, f32 a, f32 b, s32 level, void* direction_at);
base::global::CRntVector<UnkUnit2560Element*> fn_7100724aa8(UnkBillboardCollision_l724aa8* self,
                                                            UnkBillboardItem_l724aa8* item,
                                                            UnkShape_l724aa8* shape,
                                                            UnkTransform_l724aa8* transform, void* arg);

// The actor the hit came from: its transform and its movement component.
struct UnkHitActor_l74c7dc {
    u8 pad_0x0[0x38];
    Matrix44 matrix;  // 0x38
    u8 pad_0x78[0x178];
    ReflectedObject* movement;  // 0x1f0

    CVector3D Position() const { return {matrix.m[3], matrix.m[7], matrix.m[11]}; }
};
static_assert(__builtin_offsetof(UnkHitActor_l74c7dc, movement) == 0x1f0, "layout");

struct UnkHitSource_l74c7dc {
    u8 pad_0x0[0x10];
    UnkHitActor_l74c7dc* actor;  // 0x10
};

// Where the hit landed: the point, the two normals, and which of them are set.
struct UnkHitContact_l74c7dc {
    Vector3 point;
    Vector3 normalA;
    Vector3 normalB;
    f32 param;
    u32 set;

    void SetPoint(f32 x, f32 y, f32 z) {
        point.x = x;
        point.y = y;
        point.z = z;
        set |= 8;
    }
};

struct UnkSwarmHit_l74c7dc {
    u8 pad_0x0[0x8];
    UnkHitSource_l74c7dc* source;  // 0x8
    u8 pad_0x10[0x5c];
    UnkHitContact_l74c7dc contact;  // 0x6c
    UnkCollider* shape;             // 0x98
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4, the damage's kind
    u8 pad_0xb8[0x20];
    CVector3D center;     // 0xd8
    CVector3D direction;  // 0xe4
    f32 radius;           // 0xf0
    u8 pad_0xf4[0x4];
    f32 damage;  // 0xf8

    UnkHitActor_l74c7dc* Actor() const { return source ? source->actor : nullptr; }
};
static_assert(__builtin_offsetof(UnkSwarmHit_l74c7dc, shape) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkSwarmHit_l74c7dc, damage) == 0xf8, "layout");

struct UnkLifeState_l74c7dc {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkSwarmMember_l74c7dc {
    u8 pad_0x0[0x58];
    UnkLifeState_l74c7dc** state;  // 0x58
    u8 pad_0x60[0x124];
    f32 life;  // 0x184

    bool IsDying() const { return (*state)->id == 0x7531238cb72381d8ull; }
};
static_assert(__builtin_offsetof(UnkSwarmMember_l74c7dc, life) == 0x184, "layout");

struct UnkSwarmGroup_l74c7dc {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x93];
    UnkSwarmMember_l74c7dc** members;  // 0xb8
    u32 count;                         // 0xc0
    u8 pad_0xc4[0x1c];
    u32 alive;  // 0xe0
    u8 pad_0xe4[0x64];
};
static_assert(sizeof(UnkSwarmGroup_l74c7dc) == 0x148, "layout");

struct UnkKeyHolder_l74c7dc {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkBillboard_l74c7dc {
    u8 pad_0x0[0x60];
    f32 radius;  // 0x60
    u8 pad_0x64[0x6c];
    UnkKeyHolder_l74c7dc* effects;  // 0xd0
};

struct UnkSwarm_l74c7dc {
    u8 pad_0x0[0x10];
    ReflectedObject* billboard;  // 0x10
    u8 pad_0x18[0x38];
    UnkSwarmGroup_l74c7dc* groups;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    // Group i, or null past the end.
    UnkSwarmGroup_l74c7dc* Get(s64 i) {
        if (i < count && groups)
            return &groups[i];
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkSwarm_l74c7dc, count) == 0x110, "layout");

struct UnkSwarmRef_l74c7dc {
    u8 pad_0x0[0x10];
    UnkSwarm_l74c7dc* swarm;  // 0x10
};

struct UnkSwarmOwner_l74c7dc {
    u8 pad_0x0[0x2a0];
    ReflectedObject* collision;  // 0x2a0
};

struct UnkSwarmSelf_l74c7dc {
    u8 pad_0x0[0x30];
    UnkSwarmOwner_l74c7dc* owner;  // 0x30
    u8 pad_0x38[0xb0];
    UnkSwarmRef_l74c7dc* ref;  // 0xe8
    u8 pad_0xf0[0xf0];
    CCharClassSwarmControllerComponent* settings;  // 0x1e0
    u8 pad_0x1e8[0x10];
    u32 lastFlags;  // 0x1f8, the kind of the last hit
    bool meleeStarted;  // 0x1fc
    s32 meleeMinKills;  // 0x200, left of this melee
    s32 meleeMaxKills;  // 0x204
};
static_assert(__builtin_offsetof(UnkSwarmSelf_l74c7dc, meleeMaxKills) == 0x204, "layout");

// What fn_710074ea28 hands on to fn_710074d200 for each group.
struct UnkHitBound_l74c7dc {
    UnkSwarmSelf_l74c7dc* self;
    UnkSwarmHit_l74c7dc* hit;
    CVector2D* point;
    f32 reach;
    f32 reachSq;
    Vector3 nearest;

    UnkHitBound_l74c7dc(UnkSwarmSelf_l74c7dc* self, UnkSwarmHit_l74c7dc* hit, CVector2D* point, f32 reach)
        : self(self), hit(hit), point(point), reach(reach), reachSq(0.0f), nearest(0.0f, 0.0f, 0.0f) {}
};

struct UnkGroupVisitor_l74c7dc {
    void* context;
    void (*function)(UnkSwarmBound_A5_b65* self, void* arg);
};

static inline UnkBillboard_l74c7dc* AsBillboard_710074c7dc(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710072be34())
               ? reinterpret_cast<UnkBillboard_l74c7dc*>(object)
               : nullptr;
}

static inline UnkBillboard_l74c7dc* FindBillboard_710074c7dc(UnkSwarmSelf_l74c7dc* self) {
    if (!self->ref || !self->ref->swarm || !self->ref->swarm->billboard)
        return nullptr;
    return AsBillboard_710074c7dc(self->ref->swarm->billboard);
}

// The actor's position in the plane.
static inline void PlanarPosition_710074c7dc(const UnkHitActor_l74c7dc* actor, CVector2D* out) {
    CVector3D position = actor->Position();
    fn_710007b430(out, &position);
}

// A random offset between -50 and 50.
static inline f32 RandomSpread_710074c7dc() {
    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return r * 100.0f + -50.0f;
}

static inline Matrix44 Identity_710074c7dc() {
    Matrix44 mat;
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
    return mat;
}

static inline UnkTransform_l724aa8* AsTransform_710074c7dc(Matrix44&& matrix) {
    return reinterpret_cast<UnkTransform_l724aa8*>(&matrix);
}

// How much wider than the tunable the beam reaches, by its kind.
static inline f32 BeamExtra_710074c7dc(UnkSwarmSelf_l74c7dc* self, UnkSwarmHit_l74c7dc* hit) {
    if (hit->flags & 0x4000)
        return self->settings->fPlasmaBeamRadiusIncrement;
    if (hit->flags & 0x2000)
        return self->settings->fWideBeamRadiusIncrement;
    return self->settings->fDefaultBeamsRadiusIncrement;
}

// Starts the billboard component's effect on a member the hit did not finish.
static inline void StartEffect_710074c7dc(UnkSwarmMember_l74c7dc* member, UnkBillboard_l74c7dc* billboard) {
    if (!g_unk_71726da048) {
        void* manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    u64 key = billboard->effects->key;
    if (void* effect = fn_7100e1cb50(g_unk_71726da048, &key, g_unk_710164a9f0))
        fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(member), effect, 0);
}

// Takes the hit's damage off a member, or releases the member when that is all it had left.
static inline void HitMember_710074c7dc(UnkSwarmSelf_l74c7dc* self, UnkSwarmMember_l74c7dc* member,
                                        UnkSwarmHit_l74c7dc* hit) {
    if (member->life > hit->damage) {
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
        hit->contact.SetPoint(pos.x, pos.y, pos.z);
        member->life -= hit->damage;
    } else {
        fn_710074b680(reinterpret_cast<UnkSwarmController_l74b57c*>(self),
                      reinterpret_cast<UnkSwarmMember_l74b57c*>(member), hit, false);
    }
}

static inline bool InUse_710074c7dc(UnkSwarmMember_l74c7dc* member) {
    return fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member));
}

static inline void HitArea_710074c7dc(UnkSwarmSelf_l74c7dc* self, UnkSwarmGroup_l74c7dc* group, CVector2D* point,
                                      UnkSwarmHit_l74c7dc* hit, f32 radiusSq) {
    fn_710074d200(self, group, point, reinterpret_cast<UnkSwarmTarget_A5_b65*>(hit), false, radiusSq);
}

s32 fn_710074c7dc(UnkFlockingSwarm_l738edc* swarm, void* arg, UnkSwarmMember_l738edc* message) {
    UnkSwarmSelf_l74c7dc* self = reinterpret_cast<UnkSwarmSelf_l74c7dc*>(swarm);
    UnkSwarmGroup_l74c7dc* group = static_cast<UnkSwarmGroup_l74c7dc*>(arg);
    UnkSwarmHit_l74c7dc* hit = reinterpret_cast<UnkSwarmHit_l74c7dc*>(message);

    f32 factor = CDamageSourceFactor_GetFactorForDamageFlags(
        reinterpret_cast<UnkRobotSoldierTable_A2_b69*>(&self->settings->oDamageSourceFactor), hit->flags);
    fn_71008c1538(reinterpret_cast<UnkRequest*>(hit), factor * hit->damage);
    if (hit->flags)
        self->lastFlags = hit->flags;

    UnkBillboard_l74c7dc* billboard = FindBillboard_710074c7dc(self);
    if (!group || !group->active || !billboard || !group->alive)
        return 0xb;

    const u32 flags = hit->flags;
    if (flags & 0x800040) {
        const bool melee = (flags & 0x40) != 0;
        CVector2D center = {0.0f, 0.0f};
        f32 radius = 0.0f;
        if (UnkCollider* shape = hit->shape) {
            if (shape->dirty)
                shape->UpdateBounds();
            const CVector2D low = {shape->minX, shape->minY};
            const CVector2D high = {shape->maxX, shape->maxY};
            const CVector2D sum = {low.x + high.x, low.y + high.y};
            center = CVector2D{sum.x * 0.5f, sum.y * 0.5f};
            f32 width = high.x - low.x;
            f32 height = high.y - low.y;
            f32 half = (width > height ? width : height) * 0.5f;
            radius = (melee ? 75.0f : 25.0f) + half;
        }
        HitArea_710074c7dc(self, group, &center, hit, radius * radius);
        if (!melee && self->settings->bWeakToSpinAttack)
            return 10;
        return 6;
    }

    if (flags & 0x2018000) {
        for (u64 i = 0; i < group->count; ++i) {
            UnkSwarmMember_l74c7dc* member = group->members[i];
            if (!InUse_710074c7dc(member) || !member->state || member->IsDying())
                continue;
            HitMember_710074c7dc(self, member, hit);
        }
        return 1;
    }

    if (flags & 0x30) {
        CVector2D point;
        PlanarPosition_710074c7dc(hit->source->actor, &point);
        f32 radiusSq = 0.0f;
        UnkHitActor_l74c7dc* actor = hit->Actor();
        if (actor && actor->movement) {
            ReflectedObject* movement = actor->movement;
            if (fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100aa9174())) {
                typedef f32 (*RadiusFn)(ReflectedObject*);
                f32 radius = (*reinterpret_cast<RadiusFn**>(movement))[0x2d8 / 8](movement) + billboard->radius;
                radiusSq = radius * radius;
            }
        }
        HitArea_710074c7dc(self, group, &point, hit, radiusSq);
        return 1;
    }

    if (flags & 0x8000400) {
        f32 half = 0.0f;
        if (UnkCollider* shape = hit->shape) {
            if (shape->dirty)
                shape->UpdateBounds();
            f32 width = shape->maxX - shape->minX;
            f32 height = shape->maxY - shape->minY;
            half = (width > height ? width : height) * 0.5f;
        }
        UnkMember_l74d654* nearest = nullptr;
        Vector3 hitPoint(0.0f, 0.0f, 0.0f);
        fn_710074d654(reinterpret_cast<UnkSwarmController_l74d654*>(self), half,
                      reinterpret_cast<UnkSearcher_l74d654*>(hit), reinterpret_cast<UnkMemberList_l74d654*>(group),
                      &nearest, &hitPoint);
        if (!nearest)
            return 0xb;
        CVector2D point;
        {
            Vector3 position = fn_71007452d0(reinterpret_cast<const UnkOffsetObj_1159_l7452d0*>(nearest));
            fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
        }
        f32 reach = half + g_tunable_swarm_damage.fChargedImpactExtraRadius;
        UnkHitBound_l74c7dc bound(self, hit, &point, reach);
        f32 full = reach + AsBillboard_710074c7dc(self->ref->swarm->billboard)->radius;
        bound.reachSq = full * full;
        UnkGroupVisitor_l74c7dc visitor = {&bound, fn_710074ea28};
        fn_710074d808(reinterpret_cast<UnkSwarmNear_l74d808*>(self), reach, &point,
                      reinterpret_cast<UnkGroupCallback_l74d808*>(&visitor));
        return 1;
    }

    if (flags & 0xe) {
        CVector2D point;
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&hit->contact.point));
        const CCharClassSwarmControllerComponent* settings = self->settings;
        f32 radius = settings->fMissileRepelRadius;
        f32 ratio = settings->fMissileKillRatio;
        s32 minKills = settings->iMissileMinKills;
        s32 maxKills = settings->iMissileMaxKills;
        f32 minDistance = settings->fMissileMinRepelDistance;
        f32 maxDistance = settings->fMissileMaxRepelDistance;
        s32 kills = 0;
        for (s32 i = 0; i < self->ref->swarm->count; ++i) {
            UnkSwarmGroup_l74c7dc* other = self->ref->swarm->Get(i);
            if (!other->active)
                continue;
            kills += fn_710074d95c(reinterpret_cast<UnkSwarmController_ovb6*>(self),
                                   reinterpret_cast<UnkSwarmGroup_ovb6*>(other), &point,
                                   radius + RandomSpread_710074c7dc(), ratio, minKills - kills, maxKills - kills,
                                   minDistance, maxDistance, 3, nullptr);
        }
        return 1;
    }

    if (flags & 0x40800) {
        if (self->meleeStarted) {
            self->meleeStarted = false;
            self->meleeMinKills = self->settings->iMeleeMinKills;
            self->meleeMaxKills = self->settings->iMeleeMaxKills;
        }
        CVector2D point;
        PlanarPosition_710074c7dc(hit->source->actor, &point);
        const CCharClassSwarmControllerComponent* settings = self->settings;
        f32 ratio = settings->fMeleeKillRatio;
        CVector2D up = {0.0f, 1.0f};
        f32 radius = settings->fMeleeRepelRadius;
        f32 minDistance = settings->fMeleeMinRepelDistance;
        f32 maxDistance = settings->fMeleeMaxRepelDistance;
        s32 minKills = self->meleeMinKills;
        s32 maxKills = self->meleeMaxKills;
        s32 kills = 0;
        for (s32 i = 0; i < self->ref->swarm->count; ++i) {
            UnkSwarmGroup_l74c7dc* other = self->ref->swarm->Get(i);
            if (!other->active)
                continue;
            kills += fn_710074d95c(reinterpret_cast<UnkSwarmController_ovb6*>(self),
                                   reinterpret_cast<UnkSwarmGroup_ovb6*>(other), &point,
                                   radius + RandomSpread_710074c7dc(), ratio, minKills - kills, maxKills - kills,
                                   minDistance, maxDistance, 2, &up);
        }
        self->meleeMinKills -= kills;
        self->meleeMaxKills -= kills;
    } else if (flags & 0x5000) {
        CVector2D direction;
        fn_710007b430(&direction, &hit->direction);
        f32 sum = direction.x + direction.y;
        if (sum + 0.1f >= 0.0f && sum - 0.1f <= 0.0f)
            return 0xb;
        ReflectedObject* collision = self->owner->collision;
        if (!collision || !fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914()))
            return 0xb;
        UnkLavaDropsShape_A2_b71 circle(&hit->center, hit->radius);
        CRntVector<UnkUnit2560Element*> touching =
            fn_7100724aa8(reinterpret_cast<UnkBillboardCollision_l724aa8*>(collision),
                          reinterpret_cast<UnkBillboardItem_l724aa8*>(group),
                          reinterpret_cast<UnkShape_l724aa8*>(&circle),
                          AsTransform_710074c7dc(Identity_710074c7dc()), &direction);
        for (UnkUnit2560Element* element : touching) {
            UnkSwarmMember_l74c7dc* member = reinterpret_cast<UnkSwarmMember_l74c7dc*>(element);
            if (!InUse_710074c7dc(member) || (member->state && member->IsDying()))
                continue;
            HitMember_710074c7dc(self, member, hit);
        }
        touching.Free();
    } else {
        f32 reach = g_tunable_swarm_damage.fBeamRadius;
        UnkMember_l74d654* nearest = nullptr;
        Vector3 hitPoint(0.0f, 0.0f, 0.0f);
        fn_710074d654(reinterpret_cast<UnkSwarmController_l74d654*>(self), reach,
                      reinterpret_cast<UnkSearcher_l74d654*>(hit), reinterpret_cast<UnkMemberList_l74d654*>(group),
                      &nearest, &hitPoint);
        if (!nearest)
            return 0xb;
        const bool killed = 1.0f - hit->damage <= 0.0f;
        if (!killed) {
            StartEffect_710074c7dc(reinterpret_cast<UnkSwarmMember_l74c7dc*>(nearest), billboard);
            return 1;
        }

        f32 radius = reach + BeamExtra_710074c7dc(self, hit);
        f32 radiusSq = radius * radius;
        CVector2D point;
        UnkVec3Result position = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(nearest));
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
        HitArea_710074c7dc(self, group, &point, hit, radiusSq);
        if (!(hit->flags & 0x4000)) {
            hit->contact.SetPoint(hitPoint.x, hitPoint.y, hitPoint.z);
            return 1;
        }
    }
    return 0xb;
}
