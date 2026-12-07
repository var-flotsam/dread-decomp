// CEmmyGrabSamusAttack's unit: the attack's update. Base update, the grab state machine stepped with the time
// scaled by the owner's rate, the owner and the player pulled towards the grab point, and the grab effect kept
// on the model's point while the player's flag holds. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkSpitAttack.h"
#include "reflected/CCharClassGrabInterpolateActorPositionsTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkFactorEntity;
struct UnkAnimTiming;
f32 fn_7100d7ce40(UnkFactorEntity* self);
f32 fn_7100b8af0c(f32 frames, const UnkAnimTiming* timing);

extern CStrId g_unk_71726de5b8 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101649d68;

struct UnkGrabFlags_l509960 {
    u8 pad_0x0[0x114];
    bool field_0x114;
};

struct UnkGrabModelData_l509960 {
    u8 pad_0x0[0x50];
    UnkGrabFlags_l509960* field_0x50;
};

struct UnkGrabActor_l509960 {
    void** vtable;
    u8 pad_0x8[0x30];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1a8];
    UnkAnimationComponent* field_0x220;
    UnkGrabModelData_l509960* field_0x228;
    u8 pad_0x230[0x180];
    bool field_0x3b0;

    void Commit() {
        u32 flags = 1;
        typedef void (*Fn)(UnkGrabActor_l509960*, base::math::Matrix44*, u32*);
        reinterpret_cast<Fn>(vtable[0x118 / 8])(this, &transform, &flags);
        field_0x3b0 = true;
    }
};
static_assert(__builtin_offsetof(UnkGrabActor_l509960, field_0x3b0) == 0x3b0, "layout");

struct UnkGrabEffect_l509960 {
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
    virtual void SetPosition(const base::math::CVector3D& position, bool now);  // 0xd0
    virtual void SetRotation(const base::math::CVector3D& angles, bool now);    // 0xd8
    virtual void Release();                                        // 0xe0
};

struct UnkGrabState_l509960 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(u32 previous);  // 0x10
    virtual void Leave(u32 next);      // 0x18
    virtual void Update(f32 dt);       // 0x20
    u64 field_0x8;
    u32 id;
};

typedef UnkGrabState_l509960* __attribute__((aligned(4))) UnkGrabStatePtr_l509960;

struct UnkGrabMachine_l509960 {
    static const u32 kLast = 13;
    static const u32 kNone = 14;

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkGrabState_l509960* previous, UnkGrabState_l509960* next);  // 0x20
    virtual void OnLeft(UnkGrabState_l509960* current, UnkGrabState_l509960* next);      // 0x28

    u64 field_0x8;
    UnkGrabState_l509960* current;
    UnkGrabState_l509960* previous;
    u32 count;
    UnkGrabStatePtr_l509960 states[16];
    u32 pending;
    bool busy;

};
static_assert(__builtin_offsetof(UnkGrabMachine_l509960, pending) == 0xa4, "layout");

static inline bool FindState(UnkGrabMachine_l509960* self, u32 id, UnkGrabState_l509960*& out) {
    out = FindStateById(self->states, self->count, id);
    return out != nullptr;
}

// Switches to state `id` and clears the pending id.
static inline void SwitchState(UnkGrabMachine_l509960* self, u32 id, UnkGrabState_l509960* current) {
    if (!current || current->id != id) {
        UnkGrabState_l509960* found;
        UnkGrabState_l509960* next;
        u32 enter;
        if (FindState(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                goto done;
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->Leave(id);
            self->OnLeft(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            typedef void (*EnteredFn)(UnkGrabState_l509960*, u32);
            u32 previous_id = self->previous ? self->previous->id : UnkGrabMachine_l509960::kNone;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->OnEntered(self->previous, next);
        }
    }
done:
    self->pending = UnkGrabMachine_l509960::kNone;
}

static inline void ApplyPending(UnkGrabMachine_l509960* self) {
    u32 id = self->pending;
    if (id > UnkGrabMachine_l509960::kLast)
        return;
    SwitchState(self, id, self->current);
}

static inline void UpdateMachine(UnkGrabMachine_l509960* self, f32 dt) {
    self->busy = true;
    if (self->pending != UnkGrabMachine_l509960::kNone)
        ApplyPending(self);
    u32 i = 0;
    while (UnkGrabState_l509960* current = self->current) {
        current->Update(dt);
        if (self->pending == UnkGrabMachine_l509960::kNone)
            break;
        ApplyPending(self);
        if (i++ > 8)
            break;
    }
    self->busy = false;
}

struct UnkGrabAttack_l509960 {
    void** vtable;
    UnkGrabActor_l509960* owner;
    u8 pad_0x10[0x18];
    UnkGrabMachine_l509960 machine;  // 0x28
    u8 pad_0xd8[0x6b2 - 0xd8];
    bool interpolating;  // 0x6b2
    u8 pad_0x6b3[0x6d8 - 0x6b3];
    f32 remaining_x;  // 0x6d8
    f32 remaining_y;
    f32 remaining_z;
    f32 velocity_x;  // 0x6e4
    f32 velocity_y;
    f32 velocity_z;
    u8 pad_0x6f0[0x10];
    bool field_0x700;
    bool field_0x701;
    u8 pad_0x702;
    bool field_0x703;
    u8 pad_0x704[0x74c - 0x704];
    f32 target_x;  // 0x74c
    f32 target_y;
    f32 target_z;
    u8 pad_0x758[0x7a8 - 0x758];
    UnkGrabEffect_l509960* effect;  // 0x7a8
};
static_assert(__builtin_offsetof(UnkGrabAttack_l509960, effect) == 0x7a8, "layout");

struct alignas(8) UnkGrabEffectType_l509960 {
    u32 id;
};

struct UnkGrabEffectName_l509960 {
    u8 unk_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

// Moves an actor by (x, y, z) and commits its transform.
static inline void Move(UnkGrabActor_l509960* actor, f32 x, f32 y, f32 z) {
    f32 nx = x + actor->transform.m[3];
    f32 ny = y + actor->transform.m[7];
    f32 nz = z + actor->transform.m[11];
    actor->transform.m[3] = nx;
    actor->transform.m[7] = ny;
    actor->transform.m[11] = nz;
    actor->Commit();
}

// Moves an actor by what is left of the attack's interpolation and commits its transform.
static inline void Shift(UnkGrabActor_l509960* actor, const UnkGrabAttack_l509960* attack) {
    f32 nx = actor->transform.m[3];
    nx += attack->remaining_x;
    f32 ny = actor->transform.m[7];
    ny += attack->remaining_y;
    f32 nz = actor->transform.m[11];
    nz += attack->remaining_z;
    actor->transform.m[3] = nx;
    actor->transform.m[7] = ny;
    actor->transform.m[11] = nz;
    actor->Commit();
}

// Keeps the grab effect on the model's point while the player's flag holds.
static inline void UpdateEffect(UnkGrabAttack_l509960* self) {
    UnkGrabActor_l509960* holder = reinterpret_cast<UnkGrabActor_l509960*>(fn_7100defcd4(g_unk_7101d47310));
    UnkGrabEffect_l509960* effect = self->effect;
    bool shown = holder->field_0x228->field_0x50->field_0x114;
    UnkGrabEffectType_l509960 type;
    if (effect) {
        if (!shown) {
            effect->Release();
            self->effect = nullptr;
            return;
        }
    } else {
        if (!shown)
            return;
        UnkActorDefFactory* factory = g_unk_71726a0220;
        UnkGrabEffectName_l509960* name = reinterpret_cast<UnkGrabEffectName_l509960*>(g_unk_71726de5b8.data);
        ++name->use_count;
        const char* path = name->text;
        type.id = g_unk_7172a0ba48;
        self->effect = reinterpret_cast<UnkGrabEffect_l509960*>(fn_710119438c(
            factory, path, &g_unk_71726de5b8, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
        if (!self->effect)
            return;
    }

    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    if (!fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_7101649d68, &m, 0))
        return;
    self->effect->SetPosition(base::math::CVector3D(m.m[3], m.m[7], m.m[11]), true);
    self->effect->SetRotation(fn_7100076acc(reinterpret_cast<const Transform*>(&m)), true);
}

void fn_7100509960(UnkGrabAttack_l509960* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkGrabMachine_l509960* machine = &self->machine;
    f32 step = dt;
    if (fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(self->owner)) > 0.0f)
        step = dt / fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(self->owner));
    UpdateMachine(machine, step);

    UnkGrabActor_l509960* player = reinterpret_cast<UnkGrabActor_l509960*>(fn_7100dec788(g_unk_7101d47310));
    if (self->field_0x700 && !self->field_0x701 &&
        fn_710117b348(self->owner->field_0x220, CCharClassGrabInterpolateActorPositionsTrack::refl_GetClass())) {
        if (!self->interpolating) {
            UnkTrackQuery query;
            query.cls = CCharClassGrabInterpolateActorPositionsTrack::refl_GetClass();
            query.result = nullptr;
            query.value = -1.0f;
            fn_710117b08c(self->owner->field_0x220, &query);
            const UnkAnimTiming* timing =
                static_cast<const UnkAnimTiming*>(fn_7101177d2c(self->owner->field_0x220, 0xf4061ff25a2163d6));
            f32 duration = fn_7100b8af0c(query.result->end - query.result->start, timing);
            f32 inverse = 1.0f / (duration * fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(self->owner)));
            UnkGrabActor_l509960* owner = self->owner;
            f32 rx = self->target_x - owner->transform.m[3];
            f32 ry = self->target_y - owner->transform.m[7];
            f32 rz = self->target_z - owner->transform.m[11];
            self->remaining_y = ry;
            self->remaining_x = rx;
            self->remaining_z = rz;
            f32 vx = inverse * rx;
            f32 vy = inverse * ry;
            f32 vz = inverse * rz;
            self->velocity_y = vy;
            self->velocity_x = vx;
            self->velocity_z = vz;
            self->interpolating = true;
        }
        f32 dx = self->velocity_x * dt;
        f32 dy = self->velocity_y * dt;
        f32 dz = self->velocity_z * dt;
        self->remaining_y -= dy;
        self->remaining_x -= dx;
        self->remaining_z -= dz;
        Move(self->owner, dx, dy, dz);
        Move(player, dx, dy, dz);
    } else if (self->interpolating) {
        Shift(self->owner, self);
        Shift(player, self);
        self->interpolating = false;
    }

    if (self->field_0x703)
        UpdateEffect(self);
}
