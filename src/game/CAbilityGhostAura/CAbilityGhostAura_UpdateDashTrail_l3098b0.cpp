// CAbilityGhostAura's unit: the ability's per-frame update. Switches to the state asked for, opens the shield door
// that the dash trail runs into and closes it again once the owner is clear of it, starts the aura when it can and
// counts the retry delay down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbility.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCollisionComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a22d68[];  // the ray query's vtable

struct UnkAbilityShinespark_l328f58;
struct UnkForcedAreaEmmy_ovb0124;
struct UnkGhostAura_b0040;
struct UnkGhostAura_l30ba88;
void fn_71002f9254(UnkAbilityShinespark_l328f58* self);
void fn_71007ebd0c(UnkDoorLifeShield_b56* shield);
void fn_71007ec21c(UnkForcedAreaEmmy_ovb0124* self);
bool fn_7100309204(UnkGhostAura_b0040* self);
void fn_710030a8fc(UnkGhostAura_l30ba88* self);
bool fn_710030b448(UnkGhostAura_b0040* self, s32 state, bool flag);
bool fn_710117ad58(UnkAnimationComponent* self);

// The bounds of the actor's collision, returned in memory.
struct UnkSonarBounds_la0fbd8 {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkSonarBounds_la0fbd8(const UnkSonarBounds_la0fbd8& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkTrailSource_l3098b0 {
    u8 pad_0x0[0x9ec];
    Vector3 pos;  // 0x9ec
};

struct UnkTrailActor_l3098b0 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1d8 - 0x94];
    UnkTrailSource_l3098b0* source;  // 0x1d8
    u8 pad_0x1e0[0x40];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x78];
    void* collision;  // 0x2a0
};

struct UnkTrailLink_l3098b0 {
    u8 pad_0x0[0x30];
    UnkTrailActor_l3098b0* actor;
};

struct UnkTrailAura_l3098b0 {
    u8 pad_0x0[0xc0];
    UnkTrailLink_l3098b0* link;  // 0xc0
    u8 pad_0xc8[0x3fc - 0xc8];
    Vector3 last;  // 0x3fc
    u8 pad_0x408[0x42c - 0x408];
    Vector3 source_pos;  // 0x42c
    u8 pad_0x438[8];
    WeakHandle* door;  // 0x440
    s32 state;         // 0x448
    s32 next_state;    // 0x44c
    u8 pad_0x450[0x28];
    f32 field_0x478;
    u8 pad_0x47c[8];
    f32 retry_timer;  // 0x484
    u8 pad_0x488[0x12];
    bool field_0x49a;
    u8 pad_0x49b[6];
    bool door_open;  // 0x4a1
};
static_assert(__builtin_offsetof(UnkTrailAura_l3098b0, door_open) == 0x4a1, "layout");

struct UnkTrailSubArea_l3098b0 {
    u8 pad_0x0[0x110];
    s32 field_0x110;
};

struct UnkTrailComponent_l3098b0 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkDoorLifeOwner_b56* owner;  // 0x30
};

struct UnkTrailShapeOwner_l3098b0 {
    void** vtable;

    bool vf_0x50(const CVector2D& point) {
        return reinterpret_cast<bool (*)(UnkTrailShapeOwner_l3098b0*, const CVector2D*)>(vtable[0x50 / 8])(this, &point);
    }
};

// A collider, which the ability's handle refers to.
struct UnkTrailCollider_l3098b0 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkTrailShapeOwner_l3098b0* owner;  // 0x158
};

struct UnkTrailHitRef_l3098b0 {
    WeakHandle* ptr;

    UnkTrailHitRef_l3098b0() : ptr(nullptr) {}
    ~UnkTrailHitRef_l3098b0() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkTrailHit_l3098b0 {
    UnkTrailHitRef_l3098b0 object;
    UnkTrailHitRef_l3098b0 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkTrailHit_l3098b0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkTrailRay_l3098b0 {
    bool field_0x0;
    u8 pad_0x1[7];
    Vector3 origin;      // 0x8
    const Vector3* dir;  // 0x18
    u32 mask;            // 0x20

    UnkTrailRay_l3098b0(const Vector3& o, const Vector3* d) : field_0x0(false), origin(o), dir(d), mask(0x20000000) {}
};

// A query's nearest hit along a ray; the vtable is the derived query's.
struct UnkTrailRayHit_l3098b0 {
    void** vtable;
    UnkTrailHit_l3098b0 hit;  // 0x8
    UnkTrailRay_l3098b0 ray;  // 0x50

    UnkTrailRayHit_l3098b0(const Vector3& from, const Vector3* dir) : ray(from, dir) {
        vtable = g_unk_7101a22d68 + 2;
    }
    ~UnkTrailRayHit_l3098b0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The query, with a second copy of the ray.
struct UnkTrailQuery_l3098b0 : UnkTrailRayHit_l3098b0 {
    UnkTrailRay_l3098b0 field_0x78;

    UnkTrailQuery_l3098b0(Vector3 from, const Vector3* dir) : UnkTrailRayHit_l3098b0(from, dir), field_0x78(from, dir) {}
};

struct UnkTrailSegment_l3098b0 {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;

    UnkTrailSegment_l3098b0(const UnkVec2Result& s, const UnkVec2Result& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// The contact a shape test reports.
struct UnkTrailContact_l3098b0 {
    void** vtable;
    s32 field_0x8;
    f32 point[3];  // 0xc
    f32 field_0x18[3];
    f32 field_0x24[3];
    u32 field_0x30;
    u32 field_0x34;

    UnkTrailContact_l3098b0()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, field_0x18{}, field_0x24{}, field_0x30(0),
          field_0x34(0) {}
};

// A box shape: its transform follows the vtable.
struct UnkTrailBoxShape_l3098b0 {
    void* vtable;
    Matrix44 transform;
    u8 pad_0x48[0x78];

    explicit UnkTrailBoxShape_l3098b0(const UnkSonarBounds_la0fbd8& bounds) {
        fn_7100d5e1f8(reinterpret_cast<UnkCollisionShape*>(this), reinterpret_cast<const UnkBox2D*>(&bounds));
    }
    ~UnkTrailBoxShape_l3098b0() { fn_7100d5e2c8(reinterpret_cast<UnkCollisionShape*>(this)); }
};

static inline UnkTrailSubArea_l3098b0* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkTrailSubArea_l3098b0*>(manager);
}

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline UnkTree* CollisionTree() {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    return sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
}

static inline bool IsNearZero(f32 v) {
    return v - 0.1f <= 0.0f && v + 0.1f >= 0.0f;
}

// Whether the owner plays a dash trail track, outside the states 0 and 2.
static inline bool IsDashTrail(UnkTrailAura_l3098b0* self) {
    if (self->state == 0 || self->state == 2)
        return false;
    if (self->link == nullptr || self->link->actor == nullptr)
        return false;
    UnkAnimationComponent* animation = self->link->actor->animation;
    return animation != nullptr && fn_710117b348(animation, fn_7100cfde48());
}

static inline UnkTrailCollider_l3098b0* Target(WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkTrailCollider_l3098b0*>(handle->target) : nullptr;
}

// The shield of the door that a collider belongs to, if it is one's.
static inline UnkDoorLifeShield_b56* DoorShield(UnkTrailCollider_l3098b0* collider) {
    base::reflection::ReflectedObject* component = collider->component;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71010c23d0())) {
        if (UnkDoorLifeOwner_b56* owner = static_cast<UnkTrailComponent_l3098b0*>(component)->owner)
            return fn_710030a820(owner);
    }
    return nullptr;
}

static inline UnkColliderResult TestShapes(UnkShapeTester_A5_b68* tester, void* shape, const Matrix44& transform,
                                           void* other, const Matrix44& other_transform,
                                           UnkTrailContact_l3098b0* contact) {
    return fn_7100d51368(tester, shape, const_cast<Matrix44*>(&transform), other, other_transform,
                         reinterpret_cast<UnkShapeFilter_ovb0107*>(contact), 0);
}

inline UnkVec2Result Flat_l3098b0(const Vector3& v) {
    return UnkVec2Result(v.x, v.y);
}

// Whether `pos` is inside the door's trigger, which its collider belongs to.
static inline bool IsInDoor(UnkTrailShapeOwner_l3098b0* owner, UnkTrailCollider_l3098b0* door, const Vector3& pos) {
    const Matrix44 transform = fn_7100d36a2c(reinterpret_cast<UnkShape*>(door));
    const CVector3D from_door = {pos.x - transform.m[3], pos.y - transform.m[7], pos.z - transform.m[11]};
    CVector2D offset;
    fn_710007b430(&offset, &from_door);
    return owner->vf_0x50(offset);
}

// NON_MATCHING(minor): the x and y of `moved` are kept in each other's callee-saved float register.
void fn_71003098b0(UnkTrailAura_l3098b0* self, f32 dt) {
    fn_71002f9254(reinterpret_cast<UnkAbilityShinespark_l328f58*>(self));
    if (self->state != self->next_state)
        fn_7100309fd8(reinterpret_cast<UnkGhostAura_A2_b70*>(self), self->next_state, 1);

    UnkTrailActor_l3098b0* actor = self->link ? self->link->actor : nullptr;
    if (actor) {
        if (!self->field_0x49a && SubAreaManager()->field_0x110 == 0 && actor->source &&
            IsNearZero(actor->source->pos.x)) {
            self->field_0x49a = true;
            fn_71002f9460(reinterpret_cast<UnkSelf_710030c0c0*>(self), false);
            if (self->state == 1)
                self->next_state = 0;
            self->retry_timer = 0.0f;
        }

        const Vector3 pos = actor->transform.GetTranslation();
        if (IsDashTrail(self) || self->door_open) {
            UnkTree* tree = CollisionTree();
            const Vector3 moved = pos - self->last;
            const f32 distance = Length(moved);
            if (self->door_open) {
                UnkTrailCollider_l3098b0* door = Target(self->door);
                if (door) {
                    if (UnkTrailShapeOwner_l3098b0* owner = door->owner) {
                        if (!IsInDoor(owner, door, pos) && actor->collision) {
                            const UnkSonarBounds_la0fbd8 bounds = fn_71008653c0(actor->collision, 0x10010, 0x20000000);
                            UnkTrailBoxShape_l3098b0 shape(bounds);
                            UnkTrailContact_l3098b0 contact;
                            UnkShapeTester_A5_b68* tester = Tester();
                            UnkTrailCollider_l3098b0* target = Target(self->door);
                            UnkColliderResult result =
                                TestShapes(tester, target->owner, fn_7100d36a2c(reinterpret_cast<UnkShape*>(target)),
                                           &shape, shape.transform, &contact);
                            if (!(result.bits & 1)) {
                                if (UnkDoorLifeShield_b56* shield = DoorShield(
                                        reinterpret_cast<UnkTrailCollider_l3098b0*>(self->door->target)))
                                    fn_71007ebd0c(shield);
                                self->door_open = false;
                                ResetRef(&self->door);
                            }
                        }
                    }
                } else {
                    self->door_open = false;
                }
            } else {
                UnkTrailSegment_l3098b0 segment(Flat_l3098b0(self->last), Flat_l3098b0(pos));
                const Vector3 back = -(moved * (1.0f / (distance + 0.0001f)));
                UnkTrailQuery_l3098b0 query(self->last, &back);
                if (tree && fn_7100d5c518(tree, 0x409, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                    if (UnkTrailCollider_l3098b0* collider = Target(query.hit.object.ptr)) {
                        if (UnkDoorLifeShield_b56* shield = DoorShield(collider)) {
                            fn_71007ec21c(reinterpret_cast<UnkForcedAreaEmmy_ovb0124*>(shield));
                            self->door_open = true;
                            AssignRef(&self->door, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(collider)));
                        }
                    }
                }
            }
        }
        self->last = pos;
    }

    if (fn_7100309204(reinterpret_cast<UnkGhostAura_b0040*>(self))) {
        if (self->link && self->link->actor && self->link->actor->source)
            self->source_pos = self->link->actor->source->pos;
        self->field_0x478 = 0.0f;
        fn_710030a8fc(reinterpret_cast<UnkGhostAura_l30ba88*>(self));
    }

    if (self->state == 0 && self->link && self->link->actor) {
        UnkTrailActor_l3098b0* owner = self->link->actor;
        UnkAnimationComponent* animation = owner->animation;
        if (animation && fn_710117b348(animation, fn_7100cfd938()) && fn_710117ad58(animation)) {
            Vector3 pos = owner->transform.GetTranslation();
            bool blocked = fn_710030b8b4(reinterpret_cast<UnkSelf_710030c0c0*>(self), &pos, nullptr);
            fn_710030b448(reinterpret_cast<UnkGhostAura_b0040*>(self), 6, blocked);
        }
    }
    if (self->retry_timer > 0.0f)
        self->retry_timer -= dt;
}
