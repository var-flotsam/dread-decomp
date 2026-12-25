// CAutoolAIComponent's unit (tools/tu_map.py unit 570): the AI's start. After the base's, it collects the smart
// objects its links name and where each one's axis meets the path, moves the owner to the one its spawn point names
// and plays that one's action (or sets off along the path when there is none), then switches the thrusters off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CAutoolAIComponent.h"
#include "game/CBlackboard.h"
#include "game/CCollisionComponent.h"
#include "game/CFXComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkRefl_fn_71003c4a7c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71003c4a7c>(void*);

#include "../../../src/game/CAutoolAIComponent/CAutoolAIComponent_RayHit_l3c4b58.cpp"

struct UnkUnit443Self;
struct UnkSmartObjectComponent_ovb0069;
UnkUnit443Vec3 CAISmartObjectComponent_GetUseOffsetPosition(const UnkUnit443Self* self);
Vector3 CAISmartObjectComponent_GetSpawnDirectionAngles(UnkSmartObjectComponent_ovb0069* self);

struct UnkAutoolAI_l3c4b58;
struct UnkSmartObject_l3c4b58;
Vector3 fn_71003c4b58(UnkAutoolAI_l3c4b58* self, UnkSmartObject_l3c4b58* smart_object);

struct UnkAutoolRefSlot_ovb0137;
using UnkAutoolPointArray_ovb0137 = base::global::CRntSmallDictionary<base::math::Vector3, UnkAutoolRefSlot_ovb0137>;
void fn_71003c6fa4(UnkAutoolPointArray_ovb0137* self, u32 n);

struct UnkSelf_71003c716c;
struct UnkEvent_3c716c;
bool fn_71003c716c(UnkSelf_71003c716c* self, UnkEvent_3c716c* event);

// The thrusters' colliders (names not recovered).
extern CStrId g_unk_71726be9b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726be9c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726be9c8 __attribute__((visibility("hidden")));

// A counted reference to an object's weak handle.
struct UnkAutoolHandle_l3c366c {
    WeakHandle* ptr = nullptr;

    UnkAutoolHandle_l3c366c() = default;
    explicit UnkAutoolHandle_l3c366c(UnkRefObject* handle) {
        if (handle)
            ++handle->ref_count;
        ptr = static_cast<WeakHandle*>(handle);
    }
    UnkAutoolHandle_l3c366c(const UnkAutoolHandle_l3c366c& other) { AssignRef(&ptr, other.ptr); }
    ~UnkAutoolHandle_l3c366c() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    // Refers to the handle of the object that `other` refers to.
    UnkAutoolHandle_l3c366c& operator=(const UnkRefPtr& other) {
        fn_7100234f78(reinterpret_cast<base::CountedRef*>(this), reinterpret_cast<const base::CountedRef*>(&other));
        return *this;
    }
};

// A link to an actor, resolved on first use into a reference to the actor's weak handle.
struct UnkAutoolLinkBase_l3c366c {
    void** vtable;
    OwnedErasedValueVector callbacks;  // 0x8

    UnkAutoolLinkBase_l3c366c() { vtable = &g_unk_7101a20998[2]; }
    ~UnkAutoolLinkBase_l3c366c() { vtable = &g_unk_7101a20998[2]; }
};

struct UnkAutoolLink_l3c366c : UnkAutoolLinkBase_l3c366c {
    u32 state;                       // 0x30: 1 not resolved yet, 2 resolved
    UnkAutoolHandle_l3c366c handle;  // 0x38

    UnkAutoolLink_l3c366c(const UnkAutoolLink_l3c366c& other) : state(0) {
        vtable = &g_unk_7101a20950[2];
        AssignRef(&handle.ptr, other.handle.ptr);
        state = other.state;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
    ~UnkAutoolLink_l3c366c() { vtable = &g_unk_7101a20950[2]; }

    // Resolves the link once (while its state is 1) and returns its handle.
    WeakHandle* Handle() {
        if (state == 1) {
            {
                UnkRefPtr found = fn_710023b580(&callbacks);
                handle = found;
            }
            state = 2;
        }
        return handle.ptr;
    }
    UnkWeakTarget* Target() {
        WeakHandle* resolved = Handle();
        return resolved ? resolved->target : nullptr;
    }
    bool IsValid() { return Handle() && Handle()->target; }
};
static_assert(sizeof(UnkAutoolLink_l3c366c) == 0x40, "layout");

// The smart objects by the point of the path each one is used from.
struct UnkAutoolPoints_l3c366c : base::global::CRntSmallDictionary<Vector3, UnkRefPtr> {
    void Add(const Vector3& point, UnkRefObject* object) {        if (count == capacity)
            fn_71003c6fa4(reinterpret_cast<UnkAutoolPointArray_ovb0137*>(this), count + step);
        new (&keys[count]) Vector3(point);
        AssignRef(&(new (&values[count]) UnkRefPtr())->ptr, object);
        ++count;
    }
};

// The points alone, in the order they were found.
struct UnkAutoolPositions_l3c366c : base::global::CRntVector<Vector3> {
    // PushBackCopy, declared inline: the original has it inlined at both uses.
    inline void Add(const Vector3& point) {
        u32 n = count;
        u32 old_capacity = capacity;
        u32 new_capacity = old_capacity;
        if (old_capacity <= n && step != 0)
            new_capacity = GrownCapacity(n);
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        n = count;
        new (&data[n]) Vector3(point);
        ++count;
    }
};

// The registration with the owner's animation component: the callback and its context, and the component's weak
// handle.
struct UnkAutoolAnimationLink_l3c366c {
    u8 pad_0x0[0x8];
    void* context;         // 0x8
    void (*callback)();    // 0x10
    UnkWeakRef component;  // 0x18

    void SetCallback(void* object, void (*function)()) {
        context = object;
        callback = function;
    }

    void Disconnect() {
        if (WeakHandle* handle = component.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&component.handle);
        }
    }

    void Connect(UnkWeakTarget* target) {
        fn_7100316018(target, &component);
        fn_710117b3e8(component.handle ? component.handle->target : nullptr, this);
    }
};

struct UnkAutoolState_l3c366c {
    base::global::CRntVector<UnkAutoolLink_l3c366c> links;  // 0x0: the smart objects' actors
    WeakHandle* path;                                       // 0x28
    UnkAutoolPoints_l3c366c points;                         // 0x30
    UnkAutoolPositions_l3c366c positions;                   // 0x58
    WeakHandle* smart_object;                               // 0x80
    WeakHandle* group;                                      // 0x88
    WeakHandle* spawn_point;                                // 0x90
    bool follows_path;                                      // 0x98
    u8 pad_0x99[0x27];
    UnkAutoolAnimationLink_l3c366c animation_link;  // 0xc0
};
static_assert(__builtin_offsetof(UnkAutoolState_l3c366c, animation_link) == 0xc0, "layout");

struct UnkAutoolMovement_l3c366c {
    u8 pad_0x0[0x10c];
    Vector3 velocity;  // 0x10c
    f32 speed;         // 0x118

    void SetVelocity(const Vector3& value) {
        velocity.x = value.x;
        velocity.y = value.y;
        velocity.z = value.z;
        const f32 flat = value.x * value.x + value.y * value.y;
        speed = sqrtf(value.z * value.z + flat);
    }
};

struct UnkAutoolOwner_l3c366c;

struct UnkAutoolSpawnPoint_l3c366c : UnkWeakTarget {
    u8 pad_0x8[0x28];
    UnkAutoolOwner_l3c366c* entity;  // 0x30
};

struct UnkAutoolSpawnPointRef_l3c366c {
    u8 pad_0x0[0x10];
    UnkAutoolSpawnPoint_l3c366c* spawn_point;  // 0x10
};

struct UnkAutoolOwner_l3c366c {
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
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void SetPosition(const UnkUnit443Vec3& position, bool notify);  // 0xd0
    virtual void SetAngle(const Vector3& angle, bool notify);               // 0xd8
    u8 pad_0x8[0x30];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x38 - sizeof(Matrix44)];
    UnkAutoolMovement_l3c366c* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x58];
    UnkWorld* effects;  // 0x280
    u8 pad_0x288[0x18];
    void* collision;  // 0x2a0
    u8 pad_0x2a8[0xf0];
    UnkAutoolSpawnPointRef_l3c366c* spawn_point_ref;  // 0x398
};
static_assert(__builtin_offsetof(UnkAutoolOwner_l3c366c, spawn_point_ref) == 0x398, "layout");

struct UnkAutoolSmartObject_l3c366c : UnkWeakTarget {
    u8 pad_0x8[0x50];
    bool autool_skips_spawn_anim;  // 0x58
};

struct UnkAutoolAI_l3c366c {
    u8 pad_0x0[0x30];
    UnkAutoolOwner_l3c366c* owner;  // 0x30
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;            // 0x1260
    UnkAutoolLink_l3c366c path_link;  // 0x1350: the actor whose path the AI follows
    u8 pad_0x1390[0x146d8 - 0x1390];
    UnkAutoolState_l3c366c state;  // 0x146d8
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3c366c, path_link) == 0x1350, "layout");
static_assert(__builtin_offsetof(UnkAutoolAI_l3c366c, state) == 0x146d8, "layout");

static inline UnkAutoolSmartObject_l3c366c* SmartObjectOf(void* entity) {
    return reinterpret_cast<UnkAutoolSmartObject_l3c366c*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71003c4a7c>(entity));
}

// Where the smart object's axis meets the path; the origin when it does not.
static inline Vector3 PointOnPath(UnkAutoolAI_l3c366c* self, UnkAutoolSmartObject_l3c366c* smart_object) {
    return fn_71003c4b58(reinterpret_cast<UnkAutoolAI_l3c4b58*>(self),
                         reinterpret_cast<UnkSmartObject_l3c4b58*>(smart_object));
}

static inline bool Differs(f32 a, f32 b) { return a - 0.001f > b || a + 0.001f < b; }


// Stores `*value` under `name` in the blackboard section `section` names, unless the blackboard is locked.
template <class T>
inline void SetSectionValue_l3c366c(CBlackboard* blackboard, const CStrId& section, const CStrId& name,
                                    const T* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = const_cast<T*>(value);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

static inline Vector3 Forward(UnkAutoolOwner_l3c366c* owner) {
    const Matrix44& m = fn_710002614c(&owner->transform);
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

static inline Vector3 Scaled(const Vector3& v, f32 s) { return Vector3(v.x * s, v.y * s, v.z * s); }

// The main animation track, the action a waiting smart object starts with, and the one both sides play when the
// owner takes a spawned object over (names not recovered).
static constexpr u64 kMainTrack = 0xf4061ff25a2163d6;
static constexpr u64 kWaitingAction = 0xe3d785cc963782a5;
static constexpr u64 kPairedAction = 0x8b248af7c8f3f4af;

// Stops a thruster: its collider and its two effects.
static inline void StopThruster(UnkAutoolAI_l3c366c* self, const CStrId* collider, u64 a, u64 b) {
    if (!self->owner->collision)
        return;
    u32 flags = 0x100;
    fn_7100863730(self->owner->collision, collider, &flags);
    UnkPart* first = fn_7101152b90(self->owner->effects, a);
    UnkPart* second = fn_7101152b90(self->owner->effects, b);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(first), false);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(second), false);
}

void fn_71003c366c(UnkAutoolAI_l3c366c* self) {
    fn_7100369650(reinterpret_cast<char*>(self));

    if (self->path_link.IsValid() && fn_7100382150(reinterpret_cast<UnkActor*>(self->path_link.Target()))) {
        UnkAutoolState_l3c366c& state = self->state;
        AssignRef(&state.path, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(
                                   fn_7100382150(reinterpret_cast<UnkActor*>(self->path_link.Target())))));

        for (UnkAutoolLink_l3c366c link : state.links) {
            if (UnkAutoolSmartObject_l3c366c* smart_object = SmartObjectOf(link.Target())) {
                const Vector3 point = PointOnPath(self, smart_object);
                if (Differs(point.x, 0.0f) || Differs(point.y, 0.0f) || Differs(point.z, 0.0f)) {
                    {
                        UnkRefObject* handle = GetWeakHandle(smart_object);
                        const UnkAutoolHandle_l3c366c kept(handle);
                        state.points.Add(point, handle);
                    }
                    state.positions.Add(point);
                }
            }
        }

        ResetRef(&state.smart_object);
        ResetRef(&state.group);
        UnkAutoolSpawnPointRef_l3c366c* ref = self->owner->spawn_point_ref;
        UnkAutoolSpawnPoint_l3c366c* spawn_point = ref ? ref->spawn_point : nullptr;
        if (spawn_point && spawn_point->entity) {
            CBlackboard* blackboard = &self->blackboard;
            if (UnkAutoolSmartObject_l3c366c* smart_object = SmartObjectOf(spawn_point->entity)) {
                fn_71003c4e64(reinterpret_cast<UnkSelf_71003c716c*>(self), 2);
                const Vector3 point = PointOnPath(self, smart_object);
                {
                    UnkRefObject* handle = GetWeakHandle(smart_object);
                    const UnkAutoolHandle_l3c366c kept(handle);
                    state.points.Add(point, handle);
                }
                state.positions.Add(point);
                AssignRef(&state.smart_object, GetWeakHandle(smart_object));
                AssignRef(&state.group, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(fn_71011277a4(spawn_point))));
                AssignRef(&state.spawn_point, GetWeakHandle(spawn_point));
                if (!state.follows_path) {
                    UnkWeakTarget* animation = self->owner->animation;
                    UnkWeakTarget* entity_animation = animation ? spawn_point->entity->animation : nullptr;
                    if (entity_animation) {
                        state.animation_link.SetCallback(self, reinterpret_cast<void (*)()>(fn_71003c716c));
                        UnkWeakTarget* target = self->owner->animation;
                        state.animation_link.Disconnect();
                        if (target)
                            state.animation_link.Connect(target);
                        if (smart_object->autool_skips_spawn_anim) {
                            UnkSendAction(animation, kWaitingAction, kMainTrack, 0x81, g_action_blend_time_zero,
                                          g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
                        } else {
                            UnkSendAction(animation, kPairedAction, kMainTrack, 0x81, g_action_blend_time_zero,
                                          g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
                            UnkSendAction(entity_animation, kPairedAction, kMainTrack, 1, g_action_blend_time_zero,
                                          g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
                        }
                    }
                    self->owner->SetPosition(CAISmartObjectComponent_GetUseOffsetPosition(
                                                 reinterpret_cast<const UnkUnit443Self*>(smart_object)),
                                             true);
                    self->owner->SetAngle(CAISmartObjectComponent_GetSpawnDirectionAngles(
                                              reinterpret_cast<UnkSmartObjectComponent_ovb0069*>(smart_object)),
                                          true);
                    CStrId name("v3WaypointPos", true);
                    SetSectionValue_l3c366c(blackboard, g_unk_71726b7cb8, name,
                                            reinterpret_cast<const CVector3D*>(&point));
                }
                smart_object->autool_skips_spawn_anim = false;
            } else {
                state.follows_path = true;
            }

            if (state.follows_path) {
                {
                    CStrId name("bIsFollowingPath", true);
                    bool following = true;
                    SetSectionValue_l3c366c(blackboard, g_unk_71726b7cb8, name, &following);
                }
                UnkAutoolMovement_l3c366c* movement = self->owner->movement;
                const Vector3 forward = Forward(self->owner);
                movement->SetVelocity(
                    Scaled(forward, fn_71010d0c64(reinterpret_cast<UnkMovement_l6fe9d4*>(self->owner->movement))));
            }
        }
    }

    StopThruster(self, &g_unk_71726be9b8, 0xa08f6cbc1d98f726, 0xa8b007d46b53867d);
    StopThruster(self, &g_unk_71726be9c0, 0x9fd0648f1eae4a1c, 0x97ef0fe768653b47);
    StopThruster(self, &g_unk_71726be9c8, 0xc924614080498486, 0xd45cceb79172305e);
}
