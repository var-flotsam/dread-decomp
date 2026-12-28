// CCharClassLockOnMissileMovement's unit (tools/tu_map.py unit 1616): the movement's update. It releases the
// lock-on item, updates the state machine at +0x760 (at most ten times while a state asks for another) and works
// out the velocity since the last update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkUpdatedStateMachine.h"
#include "game/UnkRenderManager.h"
#include "types.h"

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 2, 0x7fffffff> UnkLockOnStates_lab6ccc;

struct UnkLockOnItem_b61 {
    u64 field_0x0;
    u8 item[8];
};

struct UnkLockOnSm_b61;
void fn_7100ab6bb8(UnkLockOnSm_b61* self);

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

// The lock-on missile's movement, as far as the update reads it.
struct UnkLockOnMovement_lab6ccc {
    u8 pad_0x0[0x30];
    UnkLockOnOwner_lab6ccc* owner;  // 0x30
    u8 pad_0x38[0x9c - 0x38];
    UnkMtx34_lab6ccc last_transform;  // 0x9c
    u8 pad_0xcc[0x10c - 0xcc];
    UnkVec3f_lab6ccc velocity;  // 0x10c
    f32 speed;                  // 0x118
    u8 pad_0x11c[0x608 - 0x11c];
    bool field_0x608;
    u8 pad_0x609[0x760 - 0x609];
    UnkLockOnStates_lab6ccc states;  // 0x760
    u8 pad_0x810[0x858 - 0x810];
    UnkLockOnItem_b61* field_0x858;
    u8 pad_0x860[0x132f8 - 0x860];
    bool field_0x132f8;
};

// Gives the lock-on item back (to the MultiLockon ability once the target is marked) and drops it.
static inline void ReleaseItem_lab6ccc(UnkLockOnMovement_lab6ccc* self) {
    if (self->field_0x132f8)
        fn_7100ab6bb8(reinterpret_cast<UnkLockOnSm_b61*>(self));
    if (UnkLockOnItem_b61* item = self->field_0x858) {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(item->item), 0);
        self->field_0x858 = nullptr;
    }
}

void fn_7100ab6ccc(UnkLockOnSm_b61* movement, f32 dt) {
    UnkLockOnMovement_lab6ccc* self = reinterpret_cast<UnkLockOnMovement_lab6ccc*>(movement);
    if (self->field_0x858 && self->field_0x608)
        ReleaseItem_lab6ccc(self);
    UnkLockOnStates_lab6ccc* states = &self->states;
    states->busy = true;
    states->ApplyPending();
    u32 repeats = 0;
    while (states->current) {
        if (!states->UpdateCurrent(dt) || repeats++ > states->kLastRepeat)
            break;
    }
    states->busy = false;
    if (dt > 0.0f) {
        UnkVec3f_lab6ccc moved = self->owner->transform.Position() - self->last_transform.Position();
        self->velocity = moved * (1.0f / dt);
        self->speed = self->velocity.Length();
    } else {
        self->velocity = UnkVec3f_lab6ccc{};
        self->speed = 0.0f;
    }
}
