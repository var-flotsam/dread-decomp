// CAbilityMultiLockon's unit (431): one step of aiming at a target. A target not aimed at yet gets a pair (its
// handle, the collider the aim line meets and a mark placed on it); one aimed at long enough gets another pair
// for a collider still free. The marks turn to "full" when nothing more can be aimed at. Placeholder names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <new>

#include "base/CountedRef.h"
#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityMultiLockon.h"
#include "game/CCollisionComponent.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "game/UnkTU365.h"
#include "game/UnkTimelineComponent.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkMultiLockon_l31a958;
struct UnkMultiLockon_l31ce68;
struct UnkMultiLockon_ovb0092;
struct UnkLockonTarget_l31ce68;
struct UnkMissileBaseGun_b45a2;
struct UnkStruct_71002334fc;
struct UnkBillboardCollision_ovb0137;
struct UnkEntry;
struct UnkCollisionContainer_l864654;
struct UnkCollisionShape_l864654;
struct UnkBillboardCollision_l725d74;

bool fn_710031c8c8(UnkMultiLockon_l31a958* self, const UnkRefPtr* target);
s32 fn_710084f828(UnkMissileBaseGun_b45a2* self);
UnkLockonTarget_l31ce68* fn_710031ce68(UnkMultiLockon_l31ce68* self);
void fn_710031965c(UnkMultiLockon_ovb0092* self, UnkStruct_71002334fc* target);
UnkWeakTarget* fn_7100725d74(UnkBillboardCollision_l725d74* self, const CVector3D* pos);
void CBillboardCollisionComponent_RemoveEntry(UnkBillboardCollision_ovb0137* self, UnkEntry* entry);
void CCollisionComponent_CollectObjectsByMask(UnkCollisionContainer_l864654* self, u32 mask,
                                              base::global::CRntVector<UnkCollisionShape_l864654*>* out, bool all);

struct UnkRefl_fn_710031cd8c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(void*);

// The timelines the ability plays: the owner's by the number of targets, and the marks'.
extern const u64 g_unk_7101648dd0[];
extern const u64 g_unk_7101648df8;
extern const u64 g_unk_7101648e00;
extern const u64 g_unk_7101648e08;
extern const u64 g_unk_7101648e10;

struct UnkAimShape_l31acdc {
    u8 pad_0x0[0x8];
    Matrix44 transform;  // 0x8
};

// A collider an aim can hold.
struct UnkAimCollider_l31acdc {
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
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const Matrix44& vf_0x70();  // the transform
    u8 pad_0x8[0x158 - 0x8];
    UnkAimShape_l31acdc* shape;  // 0x158
};

struct UnkAimRecord_l31acdc {
    u8 pad_0x0[0x28];
    UnkAimCollider_l31acdc* collider;  // 0x28
};

// The mark drawn over a target.
struct UnkAimMark_l31acdc {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x3b0 - 0x68];
    bool placed;  // 0x3b0

    void PlaceAt(const Matrix44& m) {
        const Vector3 pos(m.m[3], m.m[7], m.m[11]);
        x = pos.x;
        y = pos.y;
        z = pos.z;
        placed = true;
    }
    void Play(const u64& timeline) { fn_7100d7c828(reinterpret_cast<UnkActor*>(this), &timeline, false); }
    void Stop(const u64& timeline) { fn_7100d7c94c(reinterpret_cast<UnkActor*>(this), &timeline); }
};

// The weak handle of an object (game_s2/WeakHandle.h), and a counted reference to one.
template <class T>
struct UnkHandleOf_l31acdc : UnkRefObject {
    T* target;
};

template <class T>
struct UnkRefOf_l31acdc {
    UnkHandleOf_l31acdc<T>* handle = nullptr;

    UnkRefOf_l31acdc() = default;
    UnkRefOf_l31acdc(const UnkRefOf_l31acdc& other) { AssignRef(&handle, other.handle); }
    ~UnkRefOf_l31acdc() {
        if (UnkHandleOf_l31acdc<T>* p = handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }

    T* Get() const { return handle ? handle->target : nullptr; }
    T* operator->() const { return handle->target; }

    WeakHandle** Slot() { return reinterpret_cast<WeakHandle**>(&handle); }
};
using UnkActorRef_l31acdc = UnkRefOf_l31acdc<UnkActor>;
using UnkColliderRef_l31acdc = UnkRefOf_l31acdc<UnkAimCollider_l31acdc>;

struct UnkAimPair_l31acdc {
    UnkActorRef_l31acdc actor;
    UnkColliderRef_l31acdc collider;  // 0x8
    f32 time;                         // 0x10
    s32 shots;                        // 0x14
    UnkAimMark_l31acdc* mark;         // 0x18
    u64 field_0x20;
    bool full;  // 0x28

    void SetActor(const UnkActorRef_l31acdc& target) {
        fn_710031d208(reinterpret_cast<base::CountedRef*>(&actor), reinterpret_cast<const base::CountedRef*>(&target));
    }
};
static_assert(sizeof(UnkAimPair_l31acdc) == 0x30, "layout");

struct UnkAimPairs_l31acdc : base::UnkCountedArray<UnkAimPair_l31acdc, 5> {
    UnkAimPair_l31acdc* begin() { return reinterpret_cast<UnkAimPair_l31acdc*>(&storage); }
    UnkAimPair_l31acdc* end() { return begin() + count; }

    UnkAimPair_l31acdc& Add() {
        const u32 n = count;
        UnkAimPair_l31acdc* added = new (&begin()[n]) UnkAimPair_l31acdc();
        count = n + 1;
        return *added;
    }

    // Growing starts from an empty array here: the only call passes count - 1, above count when it is 0.
    void Resize(u64 n) {
        if (n > count) {
            __builtin_memset(storage, 0, n * sizeof(UnkAimPair_l31acdc));
        } else {
            for (u64 i = n; i < count; ++i)
                begin()[i].~UnkAimPair_l31acdc();
        }
        count = n;
    }

    void RemoveLast() { Resize(count - 1); }

    // Whether a pair is on the target, and which.
    bool Find(const UnkActorRef_l31acdc& target, UnkAimPair_l31acdc*& found) {
        for (UnkAimPair_l31acdc& pair : *this) {
            if (pair.actor.Get() == target.Get()) {
                found = &pair;
                return true;
            }
        }
        return false;
    }

    // Whether a pair holds the collider.
    bool Holds(const UnkAimCollider_l31acdc* collider) {
        bool held = false;
        bool same = false;
        for (UnkAimPair_l31acdc *pair = begin(), *last = end(); pair != last && !same; ++pair) {
            same = pair->collider.Get() == collider;
            held |= same;
        }
        return held;
    }

    // Turns the marks of a target's pairs (every pair, for no target) to "full".
    void MarkFull(UnkActorRef_l31acdc target) {
        for (UnkAimPair_l31acdc& pair : *this) {
            const UnkActor* wanted = target.Get();
            const UnkActor* actor = pair.actor.Get();
            if ((!wanted || actor == wanted) && !pair.full) {
                pair.full = true;
                pair.mark->Stop(g_unk_7101648e08);
                pair.mark->Play(g_unk_7101648e00);
            }
        }
    }
};

struct UnkAim_l31acdc {
    u8 pad_0x0[0x4f8];
    CVector3D from;  // 0x4f8
    CVector3D to;    // 0x504
};

struct UnkMultiLockon_l31acdc {
    u8 pad_0x0[0x390];
    s32 locked;  // 0x390
    u8 pad_0x394[0x600 - 0x394];
    UnkActor* owner;  // 0x600
    u8 pad_0x608[0x4];
    UnkAimPairs_l31acdc pairs;  // 0x60c

    // The missiles the locked targets take, two of them spare.
    s32 MissilesNeeded() const { return locked * 3 + 2; }
    const UnkAim_l31acdc* Aim() const { return static_cast<const UnkAim_l31acdc*>(owner->field_0x2b0); }
    void PlayLock() { fn_7100d7c828(owner, &g_unk_7101648dd0[locked], false); }
    UnkAimMark_l31acdc* TakeMark() {
        return reinterpret_cast<UnkAimMark_l31acdc*>(fn_710031ce68(reinterpret_cast<UnkMultiLockon_l31ce68*>(this)));
    }
};
static_assert(__builtin_offsetof(UnkMultiLockon_l31acdc, pairs) == 0x60c, "layout");

struct UnkLockonTuning_l31acdc {
    u8 pad_0x0[0x68];
    f32 relock_time;  // 0x68
};

// A short-lived list, freed at the end of its scope.
template <class T>
struct UnkTempList_l31acdc : base::global::CRntVector<T*> {
    UnkTempList_l31acdc() : base::global::CRntVector<T*>(0xf) {}
    ~UnkTempList_l31acdc() { this->Free(); }
};

struct UnkHitVec_l31acdc {
    f32 x, y, z;
    UnkHitVec_l31acdc(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l31acdc {
    s32 id;
    UnkHitVec_l31acdc point;
    UnkHitVec_l31acdc field_0x10;
    UnkHitVec_l31acdc normal;
    u32 field_0x28;
    u32 flags;

    UnkCollisionHit_l31acdc()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};

// The query's result: the nearest hit from the origin, when one is found.
struct UnkSegmentHitQuery_l31acdc {
    void** vtable;
    UnkCollisionHit_l31acdc hit;
    bool found;  // 0x38
    u32 field_0x3c;
    Vector3 origin;  // 0x40
    u64 field_0x50;

    explicit UnkSegmentHitQuery_l31acdc(Vector3 from) {
        vtable = g_unk_7101a23080 + 2;
        found = false;
        origin = from;
        field_0x50 = 0;
    }
};
static_assert(__builtin_offsetof(UnkSegmentHitQuery_l31acdc, origin) == 0x40, "layout");

struct UnkHitSegment_l31acdc {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l31acdc(const CVector2D& s, const CVector2D& e) {
        end.x = e.x;
        end.y = e.y;
        start.x = s.x;
        start.y = s.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

static inline UnkShapeTester_A5_b68* Tester_l31acdc() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline f32 Length_l31acdc(const CVector2D& v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

static inline CVector2D Normalized_l31acdc(const CVector2D& v) {
    CVector2D out = v;
    const f32 length = Length_l31acdc(v);
    if (length != 0.0f) {
        const f32 inv = 1.0f / length;
        out.x *= inv;
        out.y *= inv;
    }
    return out;
}

static inline bool IsBillboard_l31acdc(base::reflection::ReflectedObject* part) {
    return fn_710009d50c(part->refl_GetDynamicClass(), fn_7100723914());
}

static inline base::reflection::ReflectedObject* CollisionOf_l31acdc(const UnkActorRef_l31acdc& target) {
    return reinterpret_cast<base::reflection::ReflectedObject*>(target->field_0x2a0);
}

static inline void CollectColliders_l31acdc(base::reflection::ReflectedObject* part,
                                            UnkTempList_l31acdc<UnkAimCollider_l31acdc>* out) {
    CCollisionComponent_CollectObjectsByMask(
        reinterpret_cast<UnkCollisionContainer_l864654*>(part), 0x800000,
        reinterpret_cast<base::global::CRntVector<UnkCollisionShape_l864654*>*>(out), false);
}

void fn_710031acdc(UnkMultiLockon_l31a958* ability, UnkRefPtr actor, f32 dt) {
    // The check is given a reference of its own.
    struct PassedRef {
        UnkRefObject* ptr = nullptr;
    } passed;
    UnkRefObject* held = actor.ptr;
    if (held) {
        ++held->ref_count;
        passed.ptr = held;
    }
    const bool can_aim = fn_710031c8c8(ability, reinterpret_cast<const UnkRefPtr*>(&passed));
    if (held && --held->ref_count == 0)
        held->vf_0x10();
    if (!can_aim)
        return;

    UnkMultiLockon_l31acdc* self = reinterpret_cast<UnkMultiLockon_l31acdc*>(ability);
    const UnkActorRef_l31acdc& target = reinterpret_cast<const UnkActorRef_l31acdc&>(actor);

    auto* controller = static_cast<base::reflection::ReflectedObject*>(
        fn_710083cd30(static_cast<UnkComponent_710035131c*>(self->owner->field_0x2a8)));
    if (!controller || !fn_710009d50c(controller->refl_GetDynamicClass(), fn_710084bb24()))
        return;
    UnkMissileBaseGun_b45a2* gun = reinterpret_cast<UnkMissileBaseGun_b45a2*>(controller);
    if (fn_710084f828(gun) <= self->MissilesNeeded())
        return;

    UnkAimPair_l31acdc* aimed;
    if (!self->pairs.Find(target, aimed)) {
        UnkAimPair_l31acdc& pair = self->pairs.Add();
        pair.SetActor(target);
        base::reflection::ReflectedObject* part = CollisionOf_l31acdc(target);
        base::reflection::ReflectedObject* billboard = part && IsBillboard_l31acdc(part) ? part : nullptr;

        CVector2D to;
        fn_710007b430(&to, &self->Aim()->to);
        CVector2D from;
        fn_710007b430(&from, &self->Aim()->from);
        const CVector2D delta = {to.x - from.x, to.y - from.y};
        const CVector2D dir = Normalized_l31acdc(delta);
        const UnkHitSegment_l31acdc segment(from, from + dir * (Length_l31acdc(delta) + 5.0f));

        bool full = false;
        if (billboard) {
            const CVector3D pos = {to.x, to.y, 0.0f};
            UnkWeakTarget* collider =
                fn_7100725d74(reinterpret_cast<UnkBillboardCollision_l725d74*>(billboard), &pos);
            WeakHandle* handle = collider ? GetWeakHandle(collider) : nullptr;
            AssignRef(pair.collider.Slot(), handle);
            full = true;
        } else if (part) {
            {
                UnkTempList_l31acdc<UnkAimCollider_l31acdc> hits;
                if (base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(target.Get())) {
                    UnkTempList_l31acdc<UnkAimRecord_l31acdc> records;
                    {
                        const base::global::CStrId kind("HIT", true);
                        CCollisionComponent_CollectRecordsBySecondaryId(
                            reinterpret_cast<UnkStruct_71008651c8*>(part), reinterpret_cast<void* const*>(&kind),
                            reinterpret_cast<UnkOut_71008651c8*>(&records));
                    }
                    for (UnkAimRecord_l31acdc*& record : records) {
                        if (!record || !record->collider || !record->collider->shape)
                            continue;
                        UnkSegmentHitQuery_l31acdc query(Vector3(from.x, from.y, 0.0f));
                        fn_7100d56604(reinterpret_cast<UnkWorld*>(Tester_l31acdc()),
                                      reinterpret_cast<const UnkQueryBox*>(&segment),
                                      reinterpret_cast<UnkShape_7100d56604*>(record->collider->shape),
                                      reinterpret_cast<const UnkMtx34*>(static_cast<const Matrix44*>(
                                          &static_cast<const Matrix44&>(fn_71000127c8(
                                              record->collider->vf_0x70(), record->collider->shape->transform)))),
                                      &query, 0);
                        if (query.found) {
                            UnkAimCollider_l31acdc* collider = record->collider;
                            hits.PushBack(collider);
                        }
                    }
                    if (hits.count == 0) {
                        self->pairs.RemoveLast();
                        return;
                    }
                } else {
                    CollectColliders_l31acdc(part, &hits);
                }
                UnkWeakTarget* first = hits.count ? reinterpret_cast<UnkWeakTarget*>(hits.data[0]) : nullptr;
                if (!first) {
                    first = reinterpret_cast<UnkWeakTarget*>(
                        fn_710086420c(reinterpret_cast<UnkPowerBombColliders_ovb0127*>(part), 0));
                    full = true;
                }
                WeakHandle* handle = first ? GetWeakHandle(first) : nullptr;
                AssignRef(pair.collider.Slot(), handle);
                for (UnkAimCollider_l31acdc* collider : hits) {
                    full = false;
                    bool same = false;
                    for (UnkAimPair_l31acdc *held = self->pairs.begin(), *last = self->pairs.end();
                         held != last && !same; ++held) {
                        same = held->collider.Get() == collider;
                        if (same)
                            full = true;
                    }
                }
            }
        }

        pair.time = 0.0f;
        pair.shots = 1;
        pair.mark = self->TakeMark();
        if (pair.mark && pair.collider.Get()) {
            self->PlayLock();
            self->locked++;
            pair.mark->PlaceAt(pair.collider->vf_0x70());
            fn_7100232864(reinterpret_cast<UnkEntityState*>(pair.mark), true);
            if (full) {
                self->pairs.MarkFull(target);
            } else {
                pair.mark->Play(g_unk_7101648df8);
                pair.mark->Play(g_unk_7101648e08);
            }
        } else {
            if (pair.mark)
                fn_710031965c(reinterpret_cast<UnkMultiLockon_ovb0092*>(self),
                              reinterpret_cast<UnkStruct_71002334fc*>(pair.mark));
            self->pairs.RemoveLast();
            if (billboard) {
                if (UnkAimCollider_l31acdc* collider = pair.collider.Get())
                    CBillboardCollisionComponent_RemoveEntry(reinterpret_cast<UnkBillboardCollision_ovb0137*>(billboard),
                                                             reinterpret_cast<UnkEntry*>(collider));
            }
        }
    } else {
        aimed->time += dt;
        if (aimed->time >=
            reinterpret_cast<const UnkLockonTuning_l31acdc&>(g_tunable_ability_multi_lockon).relock_time) {
            UnkTempList_l31acdc<UnkAimCollider_l31acdc> colliders;
            if (base::reflection::ReflectedObject* part = CollisionOf_l31acdc(target)) {
                if (IsBillboard_l31acdc(part)) {
                    if (UnkWeakTarget* collider = fn_7100725d74(
                            reinterpret_cast<UnkBillboardCollision_l725d74*>(part), &self->Aim()->to)) {
                        if (UnkAimMark_l31acdc* mark = self->TakeMark()) {
                            aimed->time = 0.0f;
                            self->PlayLock();
                            UnkAimPair_l31acdc& pair = self->pairs.Add();
                            pair.SetActor(target);
                            WeakHandle* handle = GetWeakHandle(collider);
                            AssignRef(pair.collider.Slot(), handle);
                            pair.time = 0.0f;
                            pair.shots = 1;
                            pair.mark = mark;
                            pair.mark->PlaceAt(pair.collider->vf_0x70());
                            fn_7100232864(reinterpret_cast<UnkEntityState*>(pair.mark), true);
                            self->locked++;
                            pair.mark->Play(g_unk_7101648df8);
                            pair.mark->Play(g_unk_7101648e00);
                        }
                    } else {
                        self->pairs.MarkFull(target);
                    }
                } else {
                    CollectColliders_l31acdc(part, &colliders);
                    if (colliders.count) {
                        for (UnkAimCollider_l31acdc* collider : colliders) {
                            if (self->pairs.Holds(collider))
                                continue;
                            aimed->time = 0.0f;
                            self->PlayLock();
                            UnkAimPair_l31acdc& pair = self->pairs.Add();
                            pair.SetActor(target);
                            WeakHandle* handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(collider));
                            AssignRef(pair.collider.Slot(), handle);
                            pair.time = 0.0f;
                            pair.shots = 1;
                            pair.mark = self->TakeMark();
                            if (pair.mark) {
                                pair.mark->PlaceAt(pair.collider->vf_0x70());
                                fn_7100232864(reinterpret_cast<UnkEntityState*>(pair.mark), true);
                                self->locked++;
                                if (colliders.count == 1) {
                                    self->pairs.MarkFull(target);
                                } else {
                                    pair.mark->Play(g_unk_7101648df8);
                                    pair.mark->Play(g_unk_7101648e08);
                                }
                            } else {
                                self->pairs.RemoveLast();
                            }
                            break;
                        }
                        bool all_held = false;
                        for (UnkAimCollider_l31acdc* collider : colliders) {
                            all_held = self->pairs.Holds(collider);
                            if (!all_held)
                                break;
                        }
                        if (all_held)
                            self->pairs.MarkFull(target);
                    }
                }
            }
        }
    }
    if (self->locked > 4 || self->MissilesNeeded() >= fn_710084f828(gun))
        fn_7100d7c828(self->owner, &g_unk_7101648e10, false);
}
