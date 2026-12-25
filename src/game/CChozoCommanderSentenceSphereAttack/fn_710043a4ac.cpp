// CChozoCommanderSentenceSphereAttack unit (tools/tu_map.py unit 656): spawns the sentence sphere once,
// places it at the owner's hand with a random spin, then sends it at the target (directly when the
// target is hit, otherwise towards the first wall between).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderSentenceSphereAttack.h"
#include "game/CChozoCommanderSentenceSphereMovementComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// The sphere actor's definition and the name of its collider.
extern CStrId g_unk_71726c83b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c83b8 __attribute__((visibility("hidden")));
// The hand's point on the owner's model.
extern const u64 g_unk_7101649550;

struct UnkSphereName_l43a4ac {
    u8 unk_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

struct alignas(8) UnkSphereDefType_l43a4ac {
    u32 id;
};

// A collision hit (0x48 bytes): two counted references, an id, the point, two vectors and flags.
struct UnkHitRef_l43a4ac {
    UnkRefObject* ptr;

    UnkHitRef_l43a4ac() : ptr(nullptr) {}
    ~UnkHitRef_l43a4ac() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l43a4ac {
    f32 x, y, z;
};

struct UnkCollisionHit_l43a4ac {
    UnkHitRef_l43a4ac object;
    UnkHitRef_l43a4ac field_0x8;
    s32 id;
    UnkHitVec_l43a4ac point;
    UnkHitVec_l43a4ac field_0x20;
    UnkHitVec_l43a4ac normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l43a4ac()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l43a4ac) == 0x48, "UnkCollisionHit_l43a4ac layout");

// The query's callback object: the closest hit so far and the query's origin.
struct UnkSegmentHitQuery_l43a4ac {
    void** vtable;
    UnkCollisionHit_l43a4ac hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l43a4ac(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l43a4ac() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l43a4ac {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l43a4ac(const CVector2D& s, const CVector2D& e) {
        start = s;
        end = e;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkHitExtra_l43a4ac {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;

    UnkHitExtra_l43a4ac() : field_0x0(0), field_0x4(0), field_0x8(0) {}
};

// The sphere's collider.
struct UnkSphereCollider_l43a4ac {
    void** vtable;
    u8 pad_0x8[0x150];
    void* field_0x158;

    void* vf_0x70() { return reinterpret_cast<void* (*)(UnkSphereCollider_l43a4ac*)>(vtable[0x70 / 8])(this); }
};

// What fn_710043abd8 gives for the sphere: its movement component at +0x10.
struct UnkSphereLogic_l43a4ac {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* movement;  // 0x10
    u8 pad_0x18[0x28];
    u64 field_0x40;
    u32 field_0x48;

    void vf_0x290(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkSphereLogic_l43a4ac*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkSphereLogic_l43a4ac*)>(vtable[0x2c0 / 8])(this); }
    void vf_0x328(const UnkHitVec_l43a4ac* point, UnkHitExtra_l43a4ac* extra, UnkCollisionHit_l43a4ac* hit,
                  UnkSphereCollider_l43a4ac* collider) {
        reinterpret_cast<void (*)(UnkSphereLogic_l43a4ac*, const UnkHitVec_l43a4ac*, UnkHitExtra_l43a4ac*,
                                  UnkCollisionHit_l43a4ac*, UnkSphereCollider_l43a4ac*)>(vtable[0x328 / 8])(
            this, point, extra, hit, collider);
    }
    void vf_0x330(UnkActor* target, const CVector3D& at, UnkCollisionHit_l43a4ac* hit,
                  UnkSphereCollider_l43a4ac* collider) {
        CVector3D pos;
        pos.x = at.x;
        pos.y = at.y;
        pos.z = at.z;
        UnkHitExtra_l43a4ac extra;
        reinterpret_cast<void (*)(UnkSphereLogic_l43a4ac*, UnkActor*, const CVector3D*, const UnkHitExtra_l43a4ac*,
                                  UnkCollisionHit_l43a4ac*, UnkSphereCollider_l43a4ac*)>(vtable[0x330 / 8])(
            this, target, &pos, &extra, hit, collider);
    }
};

// The owner's collision mask at +0x378.
struct UnkCommander_l43a4ac {
    u8 pad_0x0[0x378];
    u32 collision_mask;
};

struct UnkSentenceSphereAttack_l43a4ac {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    WeakHandle* sphere;  // 0x58
    bool spawned;           // 0x60
};

static inline UnkActor* Sphere(UnkSentenceSphereAttack_l43a4ac* self) {
    WeakHandle* handle = self->sphere;
    return handle ? reinterpret_cast<UnkActor*>(handle->target) : nullptr;
}

static inline void SetRotation(UnkActor* actor, const base::math::Vector3* rot, bool flag) {
    reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, rot, flag);
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 r = (rand() & 0x7fff) * (1.0 / 32767.0);
    return r * (hi - lo) + lo;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710043a4ac(UnkSentenceSphereAttack_l43a4ac* self) {
    if (UnkActor* sphere = Sphere(self)) {
        if (UnkSphereData_l45b078* data = fn_710043abd8(sphere))
            fn_710045ba68(data);
        return;
    }
    if (self->spawned)
        return;

    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkSphereName_l43a4ac* name = reinterpret_cast<UnkSphereName_l43a4ac*>(g_unk_71726c83b0.data);
    ++name->use_count;
    const char* path = name->text;
    UnkSphereDefType_l43a4ac type;
    type.id = g_unk_7172a0ba48;
    auto* entry = reinterpret_cast<UnkWeakTarget*>(fn_710119438c(
        factory, path, &g_unk_71726c83b0, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
    WeakHandle* handle = entry ? GetWeakHandle(entry) : nullptr;
    AssignRef(&self->sphere, handle);
    if (!handle || !handle->target)
        return;

    fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x2376ca3f9e17e420ull, false);
    UnkActor* owner = self->owner;
    self->spawned = true;
    base::math::Vector3 pos(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
    base::math::Matrix44 hand;
    for (int i = 0; i < 16; i++)
        hand.m[i] = 0.0f;
    hand.m[15] = 1.0f;
    hand.m[10] = 1.0f;
    hand.m[5] = 1.0f;
    hand.m[0] = 1.0f;
    if (fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_7101649550, &hand, 0)) {
        pos = base::math::Vector3(hand.m[3], hand.m[7], hand.m[11]);
        fn_7100d7c990(self->owner);
    }
    pos.z = 0.0f;
    reinterpret_cast<UnkActor*>(self->sphere->target)->vf_0xd0(&pos, true);
    f32 angle = RandomRange(0.0f, 6.2831855f);
    // Taken by reference here, as the other callers do.
    base::math::Vector3 rot = ((base::math::Vector3(*)(const base::math::Vector3&))fn_710007a7f0)(base::math::Vector3(cosf(angle), sinf(angle), 0.0f));
    SetRotation(reinterpret_cast<UnkActor*>(self->sphere->target), &rot, true);

    auto* logic = reinterpret_cast<UnkSphereLogic_l43a4ac*>(fn_710043abd8(Sphere(self)));
    if (!logic)
        return;
    ReflectedObject* movement = logic->movement;
    if (!movement || !fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100458904()))
        return;
    logic->field_0x40 = 0;
    logic->field_0x48 = 0;
    logic->vf_0x290(self->owner);
    logic->vf_0x2c0();

    void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200);
    void* container = fn_710043acb4(Sphere(self));
    if (!container)
        return;
    auto* collider = reinterpret_cast<UnkSphereCollider_l43a4ac*>(
        fn_71008640a4(static_cast<UnkCollisionContainer*>(container), &g_unk_71726c83b8));
    if (!body || !collider)
        return;

    UnkActor* sphere = reinterpret_cast<UnkActor*>(self->sphere->target);
    f32 sz = sphere->field_0x64;
    CVector2D sphere_xy = {sphere->field_0x44, sphere->field_0x54};
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkSegmentHitQuery_l43a4ac query(CVector3D{target->field_0x44, target->field_0x54, target->field_0x64});
    fn_7100d57ca0(static_cast<UnkLavaDropsShape_A2_b71*>(collider->field_0x158), collider->vf_0x70(), body, &query, 0);
    if (query.field_0x50) {
        UnkActor* to = fn_7100d7c990(self->owner);
        UnkActor* at = fn_7100d7c990(self->owner);
        logic->vf_0x330(to, CVector3D{at->field_0x44, at->field_0x54, at->field_0x64},
                        &query.hit, collider);
    } else {
        void* tracker = g_unk_7101d47310->field_0x608->field_0x820;
        UnkActor* from = self->owner;
        UnkHitSegment_l43a4ac segment(CVector2D{from->field_0x44, from->field_0x54}, sphere_xy);
        UnkSegmentHitQuery_l43a4ac wall(CVector3D{from->field_0x44, from->field_0x54, from->field_0x64});
        fn_7100d5c518(static_cast<UnkTree*>(tracker), reinterpret_cast<UnkCommander_l43a4ac*>(from)->collision_mask,
                      reinterpret_cast<const UnkBox*>(&segment), &wall, 2);
        if (wall.field_0x50) {
            const UnkHitVec_l43a4ac& p = wall.hit.point;
            if (p.x - 0.001f > sphere_xy.x || p.x + 0.001f < sphere_xy.x || p.y - 0.001f > sphere_xy.y ||
                p.y + 0.001f < sphere_xy.y ||
                p.z - 0.001f > sz || p.z + 0.001f < sz) {
                UnkHitExtra_l43a4ac extra;
                logic->vf_0x328(&wall.hit.point, &extra, &wall.hit, collider);
            }
        }
    }
}
