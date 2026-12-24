// CAbilityMultiLockon's unit (431): the ability's step: a requested shot hands the lock-on gun the aimed targets
// nearest the aim direction first (or the point aimed at), then the locked targets that no longer play their
// lock timeline are released and the state machine (+0x3f0) runs. Names and layouts are placeholders.
#include <math.h>

#include <new>

#include "base/UnkCountedArray.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU432.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkAbilityShinespark_l328f58;
struct UnkMultiLockon_ovb0092;
struct UnkStruct_71002334fc;
struct UnkWeakRefHolder_b52;
struct UnkLockOnGun_84d67c;
// The gun's own view of a target it is given.
#pragma pack(push, 4)
struct UnkLockOnTarget_84d67c {
    UnkRefObject* object = nullptr;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u16 field_0x14;

    UnkLockOnTarget_84d67c() = default;
    ~UnkLockOnTarget_84d67c() { Release(object); }

    UnkLockOnTarget_84d67c& operator=(const UnkLockOnTarget_84d67c& other) {
        UnkRefObject* held = other.object;
        if (held) {
            ++held->ref_count;
            Release(object);
            object = held;
        }
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
        return *this;
    }

    static void Release(UnkRefObject* p) {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};
#pragma pack(pop)

typedef base::UnkCountedArray<UnkLockOnTarget_84d67c, 5> UnkLockOnTargets_84d67c;
struct UnkEntry_710031e030;
struct UnkCmp_710031e030;

void fn_71002f9254(UnkAbilityShinespark_l328f58* self);
void fn_710031e030(UnkEntry_710031e030*, UnkEntry_710031e030*, UnkCmp_710031e030&);
void fn_710031965c(UnkMultiLockon_ovb0092* self, UnkStruct_71002334fc* target);
void fn_7100ab9910(UnkWeakRefHolder_b52* self, UnkWeakTarget* target);
char* fn_7100ab98ec(char* p0, char* p1);
void fn_710084d67c(UnkLockOnGun_84d67c* self, UnkLockOnTargets_84d67c* in);
void CAbilityMultiLockon_UpdateFadingObjects(UnkMultiLockon_ovb0092* self, f32 dt);

// A state of the ability's machine.
struct UnkLockonState_l318808 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20(f32 dt);        // updated
    u64 field_0x8;
    u32 id;  // 0x10
};

// The ability's state machine: states 0 to 3, kNoState for none.
struct UnkLockonMachine_l318808 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkLockonState_l318808* previous, UnkLockonState_l318808* next);
    virtual void vf_0x28(UnkLockonState_l318808* current, UnkLockonState_l318808* next);

    u64 field_0x8;
    UnkLockonState_l318808* current;   // 0x10
    UnkLockonState_l318808* previous;  // 0x18
    base::UnkCountedArray<UnkLockonState_l318808*, 16> states;  // 0x20
    u32 pending;  // 0xa4
    bool busy;    // 0xa8

    static const u32 kNoState = 0x7fffffff;
};
static_assert(__builtin_offsetof(UnkLockonMachine_l318808, pending) == 0xa4, "layout");

static inline bool FindState_l318808(UnkLockonMachine_l318808* self, u32 id, UnkLockonState_l318808*& out) {
    out = base::FindState(self->states, id);
    return out != nullptr;
}

// Moves to state `id` (none for id 0); an id that no state has changes nothing.
static inline void SwitchState_l318808(UnkLockonMachine_l318808* self, u32 id) {
    UnkLockonState_l318808* current = self->current;
    if (current && current->id == id)
        return;
    UnkLockonState_l318808* found;
    UnkLockonState_l318808* next;
    u32 enter;
    if (FindState_l318808(self, id, found)) {
        next = found;
        enter = true;
    } else {
        if (id != 0)
            return;
        enter = false;
        next = nullptr;
    }
    if (current) {
        current->vf_0x18(id);
        self->vf_0x28(self->current, next);
    }
    self->previous = self->current;
    self->current = found;
    if (enter) {
        // The entered slot is read from the stored pointer and called on `next` (the same object).
        typedef void (*EnteredFn)(UnkLockonState_l318808*, s32);
        s32 previous_id = self->previous ? self->previous->id : UnkLockonMachine_l318808::kNoState;
        EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
        entered(next, previous_id);
        self->vf_0x20(self->previous, next);
    }
}

static inline void ApplyPending_l318808(UnkLockonMachine_l318808* self) {
    u32 id = self->pending;
    if (id > 3)
        return;
    SwitchState_l318808(self, id);
    self->pending = UnkLockonMachine_l318808::kNoState;
}

static inline void Update_l318808(UnkLockonMachine_l318808* self, f32 dt) {
    self->busy = true;
    ApplyPending_l318808(self);
    u32 i = 0;
    while (UnkLockonState_l318808* state = self->current) {
        state->vf_0x20(dt);
        if (self->pending == UnkLockonMachine_l318808::kNoState)
            break;
        ApplyPending_l318808(self);
        if (++i == 10)
            break;
    }
    self->busy = false;
}

// An object a weak handle points at, as the lock-on reads it.
struct UnkLockedActor_l318808 {
    u8 pad_0x0[0x2e8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

// The weak handle of such an object (game_s2/WeakHandle.h).
struct UnkLockedHandle_l318808 : UnkRefObject {
    UnkLockedActor_l318808* target;  // 0x10
};

// A counted reference to a weak handle.
struct UnkLockedRef_l318808 {
    UnkLockedHandle_l318808* handle = nullptr;

    UnkLockedRef_l318808() = default;
    UnkLockedRef_l318808(const UnkLockedRef_l318808& other) { AssignRef(&handle, other.handle); }
    ~UnkLockedRef_l318808() {
        if (UnkLockedHandle_l318808* p = handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }

    UnkLockedActor_l318808* Get() const { return handle ? handle->target : nullptr; }
    UnkLockedActor_l318808* operator->() const { return handle->target; }
};

// The locked targets: a CRntVector whose growth is out of line (fn_710031da18).
struct UnkLockedList_l318808 : base::global::CRntVector<UnkLockedRef_l318808> {
    void Grow(u32 n) { fn_710031da18(reinterpret_cast<UnkSlotArray<UnkTag_710031da18>*>(this), n); }

    UnkLockedRef_l318808& At(u32 index) {
        if (grow_on_access && count <= index) {
            u32 cap = capacity;
            if (cap <= index && step != 0)
                cap = GrownCapacity(index);
            Grow(cap);
            const u32 n = index + 1;
            Grow(n);
            for (u32 i = count; i < n; ++i)
                new (&data[i]) UnkLockedRef_l318808();
            count = n;
        }
        return data[index];
    }
};

// Drops the reference at `index` and moves the later ones down.
static inline void EraseAt_l318808(UnkLockedList_l318808& list, u32 index) {
    if (index < list.count) {
        list.data[index].~UnkLockedRef_l318808();
        for (u64 i = index; i < list.count - 1; ++i) {
            UnkLockedRef_l318808* slot = &list.data[i];
            new (slot) UnkLockedRef_l318808(slot[1]);
            UnkLockedRef_l318808* moved = &list.data[i] + 1;
            moved->~UnkLockedRef_l318808();
        }
        list.count = list.count - 1;
    }
}

// A target being aimed at: the handles of the actor and of the collider hit, how many shots it takes and the
// angle between it and the aim.
struct UnkAimPair_l318808 {
    UnkLockedRef_l318808 actor;
    UnkLockedRef_l318808 collider;  // 0x8
    f32 time;                       // 0x10
    s32 shots;                      // 0x14
    void* mark;                     // 0x18
    u32 field_0x20;
    f32 angle;  // 0x24
    bool field_0x28;
};
static_assert(sizeof(UnkAimPair_l318808) == 0x30, "layout");

// What the gun is given to fire at: an object or a point.
struct UnkShotTarget_l318808 {
    UnkRefPtr handle;
    Vector3 pos;   // 0x8
    bool homing;   // 0x14
    bool has_pos;  // 0x15

    UnkShotTarget_l318808() : pos(0.0f, 0.0f, 0.0f), homing(true), has_pos(false) {}
    void SetObject(UnkWeakTarget* object) {
        fn_7100ab9910(reinterpret_cast<UnkWeakRefHolder_b52*>(this), object);
    }
    void SetPoint(Vector3 point) {
        fn_7100ab98ec(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&point));
    }
};
static_assert(sizeof(UnkShotTarget_l318808) == 0x18, "layout");

struct UnkShotTargets_l318808 : base::UnkCountedArray<UnkShotTarget_l318808, 5> {
    UnkShotTargets_l318808() { count = 0; }
    ~UnkShotTargets_l318808() {
        for (u64 i = 0; i < count; i++)
            begin()[i].~UnkShotTarget_l318808();
    }
    void PushBack(const UnkShotTarget_l318808& target) {
        new (&begin()[count]) UnkShotTarget_l318808(target);
        ++count;
    }
};

// A reference to a counted object (base::RefCounted), released when the count drops to zero.
template <int Slot>
struct UnkHitRef_l318808 {
    base::RefCounted* ptr;

    UnkHitRef_l318808() : ptr(nullptr) {}
    ~UnkHitRef_l318808() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A collision hit (0x48 bytes).
struct UnkCollisionHit_l318808 {
    UnkHitRef_l318808<0> object;
    UnkHitRef_l318808<1> field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l318808()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l318808) == 0x48, "layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentHitQuery_l318808 {
    void** vtable;
    UnkCollisionHit_l318808 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l318808(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l318808() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l318808 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l318808(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The owner's animation component: the bone the shot leaves from.
struct UnkSamusAnimation_l318808 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x530 - 0x8];
    u32 bone;  // 0x530
};

struct UnkAim_l318808 {
    u8 pad_0x0[0x2b8];
    f32 angle;   // 0x2b8
    f32 facing;  // 0x2bc
};

struct UnkLockonOwner_l318808 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x220 - 0x38 - sizeof(Transform)];
    base::reflection::ReflectedObject* animation;  // 0x220
    void* model;                                   // 0x228
    u8 pad_0x230[0x2a8 - 0x230];
    UnkComponent_710035131c* gun;  // 0x2a8
    UnkAim_l318808* aim;           // 0x2b0
};
static_assert(__builtin_offsetof(UnkLockonOwner_l318808, aim) == 0x2b0, "layout");

struct UnkMultiLockon_l318808 {
    u8 pad_0x0[0x3c8];
    UnkLockedList_l318808 locked;      // 0x3c8
    UnkLockonMachine_l318808 machine;  // 0x3f0
    u8 pad_0x4a0[0x5f1 - 0x4a0];
    bool fire;  // 0x5f1
    u8 pad_0x5f2[0x600 - 0x5f2];
    UnkLockonOwner_l318808* owner;  // 0x600
    u8 pad_0x608[0x4];
    base::UnkCountedArray<UnkAimPair_l318808, 5> pairs;  // 0x60c
};
static_assert(__builtin_offsetof(UnkMultiLockon_l318808, machine) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkMultiLockon_l318808, pairs) == 0x60c, "layout");

static inline f32 Dot_l318808(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// The angle between two vectors.
static inline f32 AngleBetween_l318808(const Vector3& a, const Vector3& b) {
    const f32 b_length_sq = Dot_l318808(b, b);
    const f32 dot = Dot_l318808(a, b);
    const f32 cosine = dot / (sqrtf(b_length_sq) * sqrtf(Dot_l318808(a, a)));
    if (cosine >= 1.0f)
        return 0.0f;
    if (cosine <= -1.0f)
        return 3.14159265f;
    return acosf(cosine);
}

static inline bool IsZero_l318808(f32 v) {
    return v - 1e-5f <= 0.0f && v + 1e-5f >= 0.0f;
}

// Orders the targets by their angle (std::sort's body, out of line).
struct UnkByAngle_l318808 {};
static inline void SortByAngle_l318808(UnkAimPair_l318808* first, UnkAimPair_l318808* last) {
    UnkByAngle_l318808 by_angle;
    fn_710031e030(reinterpret_cast<UnkEntry_710031e030*>(first), reinterpret_cast<UnkEntry_710031e030*>(last),
                  reinterpret_cast<UnkCmp_710031e030&>(by_angle));
}

void fn_7100318808(UnkMultiLockon_l318808* self, f32 dt) {
    fn_71002f9254(reinterpret_cast<UnkAbilityShinespark_l328f58*>(self));
    if (self->fire) {
        base::reflection::ReflectedObject* playing = self->owner->animation;
        if (playing && !fn_710117b348(reinterpret_cast<UnkAnimationComponent*>(playing), fn_7100cf0d38())) {
            self->fire = false;
            // Hand the gun what to fire at: each aimed target as many times as it takes shots, or, with none, the
            // point the aim line meets.
            Vector3 origin = self->owner->transform.GetTranslation();
            if (void* model = self->owner->model) {
                u64 id = GameManagerIdTable().field_0xd58.data->Key();
                fn_710117364c(model, &id, reinterpret_cast<UnkGrappleAnswer_b50*>(&origin));
            }
            Vector3 dir(1.0f, 0.0f, 0.0f);
            if (base::reflection::ReflectedObject* animation = self->owner->animation) {
                const u32 bone = fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0())
                                     ? static_cast<UnkSamusAnimation_l318808*>(animation)->bone
                                     : 0x7fffffff;
                fn_710034f54c(self->owner->aim, bone, reinterpret_cast<UnkBeamVec_ovb0138*>(&dir));
                if (bone == 0) {
                    origin = self->owner->transform.GetTranslation();
                    UnkAim_l318808* aim = self->owner->aim;
                    if (aim && !IsZero_l318808(aim->angle)) {
                        const f32 facing = aim->facing;
                        const Vector3 forward(facing < 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f);
                        const base::math::Matrix44 rotation = MakeRotationMatrixZ(aim->angle);
                        dir = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation),
                                                                          &forward);
                        if (facing < 0.0f)
                            dir.y = -dir.y;
                    }
                }
            }

            for (UnkAimPair_l318808& pair : self->pairs) {
                if (UnkLockedActor_l318808* collider = pair.collider.Get()) {
                    const base::math::Matrix44 xf = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
                    pair.angle = AngleBetween_l318808(Vector3(xf.m[3], xf.m[7], 0.0f) - origin, dir);
                }
            }
            SortByAngle_l318808(self->pairs.begin(), self->pairs.end());

            UnkShotTargets_l318808 targets;
            for (UnkAimPair_l318808& pair : self->pairs) {
                for (s32 i = 0; i < pair.shots; ++i) {
                    UnkShotTarget_l318808 target;
                    target.SetObject(reinterpret_cast<UnkWeakTarget*>(pair.collider.Get()));
                    targets.PushBack(target);
                }
            }
            if (targets.count == 0) {
                const Vector3 end = dir * 3000.0f + origin;
                const UnkHitSegment_l318808 segment(CVector2D{origin.x, origin.y}, CVector2D{end.x, end.y});
                UnkSegmentHitQuery_l318808 query(CVector3D{origin.x, origin.y, 0.0f});
                UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
                if (world && world->field_0x820) {
                    UnkTree* tree = static_cast<UnkTree*>(world->field_0x820);
                    if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                        UnkShotTarget_l318808 target;
                        target.SetPoint(query.hit.point - dir * 10.0f);
                        target.homing = false;
                        targets.PushBack(target);
                    } else {
                        UnkShotTarget_l318808 target;
                        target.SetPoint(end);
                        target.homing = false;
                        targets.PushBack(target);
                    }
                }
            }
            if (auto* gun = static_cast<base::reflection::ReflectedObject*>(fn_710083cd30(self->owner->gun))) {
                if (fn_710009d50c(gun->refl_GetDynamicClass(), fn_710084bb24()))
                    fn_710084d67c(reinterpret_cast<UnkLockOnGun_84d67c*>(gun),
                                  reinterpret_cast<UnkLockOnTargets_84d67c*>(&targets));
            }
        }
    }
    for (s32 i = self->locked.count - 1; i >= 0; --i) {
        if (self->locked.At(i).Get()) {
            UnkTimelineComponent* timeline = self->locked.At(i)->timeline;
            const u64 id = 0x6b9b11def52f6700;
            if (fn_7100a2be94(timeline, &id))
                continue;
        }
        fn_710031965c(reinterpret_cast<UnkMultiLockon_ovb0092*>(self),
                      reinterpret_cast<UnkStruct_71002334fc*>(self->locked.At(i).Get()));
        EraseAt_l318808(self->locked, i);
    }
    Update_l318808(&self->machine, dt);
    CAbilityMultiLockon_UpdateFadingObjects(reinterpret_cast<UnkMultiLockon_ovb0092*>(self), dt);
}
