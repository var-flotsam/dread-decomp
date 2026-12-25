// CEnemyMovement unit: the reset, over the base class's: asks the animation state machine for the definition's
// initial state, asks for path or free movement and settles how the movement stands on its navigable path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkWeakRefAt.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassAIComponent.h"
#include "reflected/CCharClassEnemyMovement.h"
#include "reflected/CSideEnemyMovement.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkCharacterMovementReset;
void CCharacterMovement_Reset(UnkCharacterMovementReset* self, bool flag);
void fn_71006f4d5c(char* p0);

struct UnkResetRef_l0c8694 {
    UnkRefObject* ptr;

    UnkResetRef_l0c8694() : ptr(nullptr) {}
    ~UnkResetRef_l0c8694() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The collision hit fn_7100977e50 fills in (0x48 bytes).
struct UnkResetHit_l0c8694 {
    UnkResetRef_l0c8694 object;
    UnkResetRef_l0c8694 field_0x8;
    s32 id;
    Vector3 point;       // 0x14
    Vector3 field_0x20;
    Vector3 field_0x2c;
    f32 field_0x38;
    u32 flags;  // 0x3c
    u32 field_0x40;

    UnkResetHit_l0c8694()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), field_0x2c(0.0f, 0.0f, 0.0f),
          field_0x38(0.0f), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkResetHit_l0c8694) == 0x48, "layout");

struct UnkOptBool_l0c8694 {
    bool value;
    bool set;

    UnkOptBool_l0c8694() : set(false) {}
};

struct UnkOptVec3Data_l0c8694 {
    Vector3 value;
    bool set;
};

// A vector that may be unset: constructing it clears the value and the flag.
struct UnkOptVec3_l0c8694 : UnkOptVec3Data_l0c8694 {
    UnkOptVec3_l0c8694() : UnkOptVec3Data_l0c8694() {}
    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
};

// The requests fn_71010c7e6c takes; the vtable and `kind` (the movement state asked for) tell them apart.
struct UnkMoveRequest_l0c8694 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    f32 field_0x10;
    bool field_0x14;
    UnkOptVec3_l0c8694 field_0x18;
    UnkOptVec3_l0c8694 direction;  // 0x28
    u32 kind;                      // 0x38

    explicit UnkMoveRequest_l0c8694(void** table) : field_0xc(false), field_0x14(false) { vtable = table; }
};

struct UnkFreeMoveRequest_l0c8694 : UnkMoveRequest_l0c8694 {
    UnkOptBool_l0c8694 field_0x3c;

    UnkFreeMoveRequest_l0c8694() : UnkMoveRequest_l0c8694(g_unk_7101a2e208 + 2) { kind = 3; }
};

// The second flag stands right behind the vector's own.
struct UnkOptVec3AndBool_l0c8694 {
    Vector3 value;
    bool set;
    UnkOptBool_l0c8694 field_0xd;

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        set = false;
    }
};

struct UnkPathMoveRequest_l0c8694 : UnkMoveRequest_l0c8694 {
    UnkOptBool_l0c8694 field_0x3c;
    UnkOptBool_l0c8694 field_0x3e;
    UnkOptBool_l0c8694 field_0x40;
    UnkOptVec3AndBool_l0c8694 field_0x44;

    UnkPathMoveRequest_l0c8694() : UnkMoveRequest_l0c8694(g_unk_7101a24db8 + 2) {
        field_0x44.Clear();
        kind = 1;
    }
};
static_assert(__builtin_offsetof(UnkPathMoveRequest_l0c8694, field_0x44.field_0xd) == 0x51, "layout");

struct UnkAnimState_l0c8694 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual const base::global::CStrId& vf_0x68(s32 kind);  // the action for a kind of movement
    u64 field_0x8;
    u32 id;
};

using UnkAnimMachine_l0c8694 = base::UnkUpdatedStateMachine<UnkAnimState_l0c8694, 6, 0x7fffffff>;

// A movement as its animation state machine is reached: the machine is addressed from the movement.
struct UnkAnimated_l0c8694 {
    u8 pad_0x0[0x700];
    UnkAnimMachine_l0c8694 machine;  // 0x700
};

// Leaves the current state for state `id`, as UnkUpdatedStateMachine::SwitchState does.
static inline void SwitchState(UnkAnimated_l0c8694* self, u32 id) {
    UnkAnimMachine_l0c8694* machine = &self->machine;
    UnkAnimState_l0c8694* old = machine->current;
    if (old && old->id == id)
        return;
    UnkAnimState_l0c8694* found;
    UnkAnimState_l0c8694* next;
    bool enter;
    if (machine->Find(id, found)) {
        next = found;
        enter = true;
    } else {
        if (id != 0)
            return;
        next = nullptr;
        enter = false;
    }
    if (old) {
        old->vf_0x18(id);
        machine->vf_0x28(machine->current, next);
    }
    machine->previous = machine->current;
    machine->current = found;
    if (enter) {
        typedef void (*EnteredFn)(UnkAnimState_l0c8694*, s32);
        s32 previous_id = machine->previous ? machine->previous->id : 0x7fffffff;
        EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
        entered(next, previous_id);
        machine->vf_0x20(machine->previous, next);
    }
}

// Asks for the state and changes to it unless the machine is busy.
static inline void RequestState(UnkAnimated_l0c8694* self, UnkAnimMachine_l0c8694* machine, EAIAnimationStates state) {
    machine->pending = static_cast<u32>(state);
    if (!machine->busy && machine->pending <= 6) {
        SwitchState(self, machine->pending);
        self->machine.pending = 0x7fffffff;
    }
}

struct UnkMoveState_l0c8694 {
    void** vtable;
    void vf_0x70(bool flag) { reinterpret_cast<void (*)(UnkMoveState_l0c8694*, bool)>(vtable[0x70 / 8])(this, flag); }
};

struct UnkResetAI_l0c8694 {
    void** vtable;
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* definition;  // 0x10
    u8 pad_0x18[0x70 - 0x18];
    s32 field_0x70;
    u8 pad_0x74[0x94 - 0x74];
    bool field_0x94;

    void vf_0x1a0(bool* path) { reinterpret_cast<void (*)(UnkResetAI_l0c8694*, bool*)>(vtable[0x1a0 / 8])(this, path); }
    void vf_0x1a8(EAIAnimationStates* state) {
        reinterpret_cast<void (*)(UnkResetAI_l0c8694*, EAIAnimationStates*)>(vtable[0x1a8 / 8])(this, state);
    }
    void vf_0x3d8() { reinterpret_cast<void (*)(UnkResetAI_l0c8694*)>(vtable[0x3d8 / 8])(this); }

    const CCharClassAIComponent* Definition() const {
        base::reflection::ReflectedObject* object = definition;
        return static_cast<const CCharClassAIComponent*>(static_cast<const void*>(
            fn_710009d50c(object->refl_GetDynamicClass(), CCharClassAIComponent::refl_GetClass()) ? object : nullptr));
    }
};

struct UnkResetActor_l0c8694 {
    void** vtable;
    u8 pad_0x8[0x38 - 0x8];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    void* movement;   // 0x218
    void* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkResetAI_l0c8694* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    char* field_0x298;

    void vf_0xd8(const Vector3& angles, bool flag) {
        reinterpret_cast<void (*)(UnkResetActor_l0c8694*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angles, flag);
    }
    Vector3 Position() const { return Vector3(transform.m[3], transform.m[7], transform.m[11]); }
    // Where the transform turns the y and the z axis to.
    Vector3 Up() const {
        const Matrix44& m = fn_710002614c(&transform);
        return Vector3(m.m[1], m.m[5], m.m[9]);
    }
    Vector3 Down() const {
        const Matrix44& m = fn_710002614c(&transform);
        return Vector3(-m.m[1], -m.m[5], -m.m[9]);
    }
    Vector3 Forward() const {
        const Matrix44& m = fn_710002614c(&transform);
        return Vector3(m.m[2], m.m[6], m.m[10]);
    }
};

// The members of CEnemyMovement used here; the reflected class has only padding for them.
struct UnkResetMovement_l0c8694 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkResetActor_l0c8694* actor;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool falling;  // 0xf9
    u8 pad_0xfa[0x3a8 - 0xfa];
    bool ignore_relocate;  // 0x3a8
    u8 pad_0x3a9[0x3d0 - 0x3a9];
    u32 mask;  // 0x3d0
    u8 pad_0x3d4[0x6f8 - 0x3d4];
    s32 action_kind;  // 0x6f8
    u8 pad_0x6fc[0x700 - 0x6fc];
    u64 animation[sizeof(UnkAnimMachine_l0c8694) / 8];  // 0x700: the animation state machine (Animated)
    u8 pad_0x7b0[0x848 - 0x7b0];
    UnkMoveState_l0c8694* state;  // 0x848
    u8 pad_0x850[0x19f8 - 0x850];
    bool field_0x19f8;
    bool field_0x19f9;
    u8 pad_0x19fa[0x1c11 - 0x19fa];
    bool field_0x1c11;
    bool field_0x1c12;
    u8 pad_0x1c13[0x1c18 - 0x1c13];
    CCharClassEnemyMovement* definition;  // 0x1c18

    UnkAnimated_l0c8694* Animated() { return reinterpret_cast<UnkAnimated_l0c8694*>(this); }

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkResetMovement_l0c8694*)>(vtable[0])(this);
    }
    bool vf_0x170() { return reinterpret_cast<bool (*)(UnkResetMovement_l0c8694*)>(vtable[0x170 / 8])(this); }
    void vf_0x218(UnkResetHit_l0c8694* hit) {
        reinterpret_cast<void (*)(UnkResetMovement_l0c8694*, UnkResetHit_l0c8694*)>(vtable[0x218 / 8])(this, hit);
    }
    void vf_0x260() { reinterpret_cast<void (*)(UnkResetMovement_l0c8694*)>(vtable[0x260 / 8])(this); }
    UnkCharacterMovement* vf_0x2a8() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkResetMovement_l0c8694*)>(vtable[0x2a8 / 8])(this);
    }
    void vf_0x2b8() { reinterpret_cast<void (*)(UnkResetMovement_l0c8694*)>(vtable[0x2b8 / 8])(this); }
    Vector3 vf_0x360() { return reinterpret_cast<Vector3 (*)(UnkResetMovement_l0c8694*)>(vtable[0x360 / 8])(this); }

    void SetFalling(bool value) {
        if (falling != value) {
            falling = value;
            vf_0x260();
        }
    }
    void SetIgnoreRelocate(bool value) {
        if (ignore_relocate != value) {
            ignore_relocate = value;
            vf_0x2b8();
        }
    }
    void Send(void* request) { fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(this), request, 1); }
};
static_assert(__builtin_offsetof(UnkResetMovement_l0c8694, state) == 0x848, "layout");
static_assert(__builtin_offsetof(UnkAnimMachine_l0c8694, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkResetMovement_l0c8694, definition) == 0x1c18, "layout");

static inline Vector3 MovedBack(const Vector3& point, const Vector3& dir, f32 distance) {
    return Vector3(point.x - dir.x * distance, point.y - dir.y * distance, point.z - dir.z * distance);
}

// Whether there is ground within 50 units of `pos` along `dir`.
static inline bool Probe(UnkCharacterMovement* character, u32 mask, const Vector3& pos, const Vector3& dir,
                         UnkResetHit_l0c8694* hit) {
    return fn_7100977e50(character, 1.0f, 50.0f, 3.4028235e38f, 0.0f, mask, reinterpret_cast<const CVector3D*>(&pos),
                         nullptr, reinterpret_cast<UnkCollisionHit*>(hit), reinterpret_cast<const CVector3D*>(&dir));
}

// Whether the definition, or the AI over it, has the movement follow a path.
static inline bool InPathMode(UnkResetMovement_l0c8694* self, UnkResetAI_l0c8694* ai) {
    bool path = self->definition->bInPathMode;
    ai->vf_0x1a0(&path);
    return path;
}

void fn_71010c8694(UnkResetMovement_l0c8694* self, bool flag) {
    CCharacterMovement_Reset(reinterpret_cast<UnkCharacterMovementReset*>(self), flag);
    if (self->definition) {
        EAIAnimationStates initial;
        {
            // The AI may change it.
            EAIAnimationStates state = self->definition->eInitialState;
            if (UnkResetAI_l0c8694* ai = self->actor->ai)
                ai->vf_0x1a8(&state);
            initial = state;
        }
        switch (initial) {
        case EAIAnimationStates::Walking:
        case EAIAnimationStates::Flying:
        case EAIAnimationStates::Side:
            RequestState(self->Animated(), &self->Animated()->machine, initial);
            break;
        case EAIAnimationStates::None:
            if (fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self)))
                RequestState(self->Animated(), &self->Animated()->machine, EAIAnimationStates::Flying);
            else if (fn_710009d50c(self->vf_0x0(), CSideEnemyMovement::refl_GetClass()))
                RequestState(self->Animated(), &self->Animated()->machine, EAIAnimationStates::Side);
            else
                RequestState(self->Animated(), &self->Animated()->machine, EAIAnimationStates::Walking);
            break;
        default:
            break;
        }

        if (flag && self->Animated()->machine.current) {
            const u64 action = self->Animated()->machine.current->vf_0x68(self->action_kind).data->Key();
            if (action != static_cast<u64>(-1) && self->actor->animation)
                UnkSendAction(self->actor->animation, action, 0xf4061ff25a2163d6, 2, g_action_blend_time_zero,
                              g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
        }

        if (UnkResetAI_l0c8694* ai = self->actor->ai) {
            if (InPathMode(self, ai)) {
                UnkPathMoveRequest_l0c8694 request;
                self->Send(&request);
                UnkResetHit_l0c8694 hit;
                if (!Probe(self->vf_0x2a8(), self->mask, self->actor->Position(), self->actor->Down(), &hit)) {
                    // Nothing there: the owner's own shape at its feet.
                    UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(self->actor->movement));
                    SetWeakRefAt0ToObjectHandle(reinterpret_cast<UnkWeakRefAt<0>*>(&hit),
                                                reinterpret_cast<UnkWeakTarget*>(shape));
                    const Vector3 center = self->actor->Position();
                    const Vector3 up = self->actor->Up();
                    const Vector3 feet = MovedBack(center, up, fn_7100977b20(self->actor->movement));
                    const Vector3 normal = self->actor->Up();
                    const Vector3 down = self->actor->Down();
                    hit.id = -1;
                    hit.point = feet;
                    hit.field_0x20 = down;
                    hit.field_0x2c = normal;
                    hit.field_0x38 = 0.0f;
                    hit.flags = 0x38;
                }
                self->vf_0x218(&hit);
                ai->vf_0x3d8();
                if (ai->field_0x70 != (!ai->field_0x94 && ai->field_0x70 != 0)) {
                    request.direction.Set(self->actor->Forward());
                    self->Send(&request);
                }
            } else {
                UnkFreeMoveRequest_l0c8694 request;
                self->Send(&request);
            }

            self->field_0x19f9 = false;
            if (self->state)
                self->state->vf_0x70(flag);
            if (self->actor->ai->Definition()->eNavigablePathType == ENavigablePathType::STICKY) {
                self->field_0x19f8 = false;
                self->SetFalling(false);
                self->vf_0x260();
                self->SetIgnoreRelocate(true);
                if (!self->vf_0x170()) {
                    if (self->field_0x1c11) {
                        const Vector3 angles = self->vf_0x360();
                        self->actor->vf_0xd8(angles, true);
                    } else {
                        self->field_0x1c12 = true;
                    }
                }
            } else {
                self->field_0x1c12 = true;
            }
        }
    }
    if (self->actor->field_0x298)
        fn_71006f4d5c(self->actor->field_0x298);
}
