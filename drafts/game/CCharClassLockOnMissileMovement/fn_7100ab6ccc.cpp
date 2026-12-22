// CCharClassLockOnMissileMovement's unit: the movement's update. It releases the lock-on item, runs the
// state machine at +0x760 and works out the velocity since the last update. Names and layouts are placeholders.
#include <math.h>

#include "game/UnkRenderManager.h"
#include "game/UnkSmMachine_b61.h"
#include "game/UnkSmState_b61.h"
#include "base/UnkCountedArray.h"
#include "types.h"

static inline bool FindState_b61(UnkSmMachine_b61* self, u32 id, UnkSmState_b61*& out) {
    u8* storage = self->states.storage;
    // Keeps the states' address from being derived from the machine's.
    asm("" : "+r"(storage));
    UnkSmState_b61** slot;
    out = base::FindStateSlot(storage, self->states.count, id, slot) ? *slot : nullptr;
    return out != nullptr;
}

// Switches to state `id` (the b59 "apply pending" body) and clears the pending id.
template <u32 None>
static inline void SwitchState_b61(UnkSmMachine_b61* self, u32 id, UnkSmState_b61* current) {
    if (!current || current->id != id) {
        UnkSmState_b61* found;
        UnkSmState_b61* next;
        u32 enter;
        if (FindState_b61(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                goto done;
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
            typedef void (*EnteredFn)(UnkSmState_b61*, s32);
            s32 previous_id = self->previous ? self->previous->id : None;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = None;
}

template <u32 Last, u32 None>
static inline void Apply_b61(UnkSmMachine_b61* self) {
    u32 id = self->pending;
    if (id > Last)
        return;
    SwitchState_b61<None>(self, id, self->current);
}

template <u32 Last, u32 None>
static inline void Update_b61(UnkSmMachine_b61* self, f32 dt) {
    self->busy = true;
    if (self->pending != None)
        Apply_b61<Last, None>(self);
    u32 i = 0;
    while (UnkSmState_b61* current = self->current) {
        current->vf_0x20(dt);
        if (self->pending == None)
            break;
        Apply_b61<Last, None>(self);
        if (i++ > 8)
            break;
    }
    self->busy = false;
}

struct UnkLockOnItem_b61 {
    u64 field_0x0;
    u8 item[8];
};

struct UnkLockOnMovement_ovb0121;
void fn_7100ab6bb8(UnkLockOnMovement_ovb0121* self);

struct UnkVec3f_lab6ccc {
    f32 x;
    f32 y;
    f32 z;

    f32 Length() const { return sqrtf(x * x + y * y + z * z); }
};

inline UnkVec3f_lab6ccc operator-(const UnkVec3f_lab6ccc& a, const UnkVec3f_lab6ccc& b) {
    return UnkVec3f_lab6ccc{a.x - b.x, a.y - b.y, a.z - b.z};
}

inline UnkVec3f_lab6ccc operator*(const UnkVec3f_lab6ccc& v, f32 s) {
    return UnkVec3f_lab6ccc{s * v.x, s * v.y, s * v.z};
}

// A 3x4 transform; the last column is the position.
struct UnkMtx34_lab6ccc {
    f32 m[3][4];

    UnkVec3f_lab6ccc Position() const { return UnkVec3f_lab6ccc{m[0][3], m[1][3], m[2][3]}; }
};

struct UnkLockOnOwner_lab6ccc {
    u8 pad_0x0[0x38];
    UnkMtx34_lab6ccc transform;  // 0x38
};

// The movement's first base, as far as the update reads it.
struct UnkMovementBase_lab6ccc {
    virtual void vf_0x0();

    u8 pad_0x8[0x30 - 0x8];
    UnkLockOnOwner_lab6ccc* owner;  // 0x30
    u8 pad_0x38[0x9c - 0x38];
    UnkMtx34_lab6ccc last_transform;  // 0x9c
    u8 pad_0xcc[0x10c - 0xcc];
    UnkVec3f_lab6ccc velocity;  // 0x10c
    f32 speed;                  // 0x118
    u8 pad_0x11c[0x608 - 0x11c];
    bool field_0x608;
    u8 pad_0x609[0x760 - 0x609];
};

// The lock-on missile's movement: its state machine is its second base, at 0x760.
struct UnkLockOnMovement_lab6ccc : UnkMovementBase_lab6ccc, UnkSmMachine_b61 {
    u8 pad_0x810[0x858 - 0x810];
    UnkLockOnItem_b61* field_0x858;
    u8 pad_0x860[0x132f8 - 0x860];
    bool field_0x132f8;
};

// Gives the lock-on item back (to the MultiLockon ability once the target is marked) and drops it.
static inline void ReleaseItem_lab6ccc(UnkLockOnMovement_lab6ccc* self) {
    if (self->field_0x132f8)
        fn_7100ab6bb8(reinterpret_cast<UnkLockOnMovement_ovb0121*>(self));
    if (UnkLockOnItem_b61* item = self->field_0x858) {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(item->item), 0);
        self->field_0x858 = nullptr;
    }
}

void fn_7100ab6ccc(UnkLockOnMovement_lab6ccc* self, f32 dt) {
    if (self->field_0x858 && self->field_0x608)
        ReleaseItem_lab6ccc(self);
    Update_b61<2, 0x7fffffff>(static_cast<UnkSmMachine_b61*>(self), dt);
    if (dt > 0.0f) {
        UnkVec3f_lab6ccc moved = self->owner->transform.Position() - self->last_transform.Position();
        self->velocity = moved * (1.0f / dt);
        self->speed = self->velocity.Length();
    } else {
        self->velocity = UnkVec3f_lab6ccc{};
        self->speed = 0.0f;
    }
}
