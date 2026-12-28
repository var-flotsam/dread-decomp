// CAbilityShinespark unit: the shinespark hits a surface. Sends the reversed direction, pushes the mover off
// a wall it faces unless the surface is a 45-degree slope, records the surface angle in degrees, then asks
// the ability's state machine (+0x6a0) for state 5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec.h"
#include "types.h"

#include <math.h>

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b09b8;
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b09c0;

struct UnkShinesparkVec_l32d2bc {
    f32 x, y, z;

    UnkShinesparkVec_l32d2bc operator-() const { return {-x, -y, -z}; }
};

struct UnkShinesparkContact_l32d2bc {
    u8 pad_0x0[0x2c];
    UnkShinesparkVec_l32d2bc normal;  // 0x2c
};

struct UnkShinesparkMover_l32d2bc {
    void** vtable;
    u8 pad_0x8[0x58 - 0x8];
    UnkShinesparkVec_l32d2bc direction;  // 0x58

    void Push(const UnkShinesparkVec_l32d2bc* velocity) {
        typedef void (*PushFn)(UnkShinesparkMover_l32d2bc*, const UnkShinesparkVec_l32d2bc*);
        reinterpret_cast<PushFn>(vtable[0x208 / 8])(this, velocity);
    }
};

struct UnkShinesparkBody_l32d2bc {
    u8 pad_0x0[0x58];
    UnkShinesparkVec_l32d2bc direction;  // 0x58
    u8 pad_0x64[0x2325 - 0x64];
    bool field_0x2325;
};

struct UnkShinesparkProps_l32d2bc {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkShinesparkActor_l32d2bc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f8 - 0x78];
    UnkShinesparkMover_l32d2bc* mover;  // 0x1f8
    u8 pad_0x200[0x8];
    UnkShinesparkBody_l32d2bc* body;  // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkShinesparkProps_l32d2bc* props;  // 0x220
};

struct UnkShinesparkOwner_l32d2bc {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l32d2bc* actor;  // 0x30
};

struct UnkShinesparkState_l32d2bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};

typedef UnkShinesparkState_l32d2bc* __attribute__((aligned(4))) UnkShinesparkStatePtr_l32d2bc;

struct UnkShinesparkMachine_l32d2bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkShinesparkState_l32d2bc* previous, UnkShinesparkState_l32d2bc* next);
    virtual void vf_0x28(UnkShinesparkState_l32d2bc* current, UnkShinesparkState_l32d2bc* next);

    u64 owner;
    UnkShinesparkState_l32d2bc* current;
    UnkShinesparkState_l32d2bc* previous;
    u32 count;
    UnkShinesparkStatePtr_l32d2bc states[16];
    u32 pending;
    bool busy;

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        UnkShinesparkState_l32d2bc* old = current;
        if (!old || old->id != id) {
            if (UnkShinesparkState_l32d2bc* next = FindStateById(states, count, id)) {
                if (old) {
                    old->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : 6);
                vf_0x20(previous, next);
            }
        }
        pending = 6;
    }
};

struct UnkShinespark_l32d2bc {
    u8 pad_0x0[0xc0];
    UnkShinesparkOwner_l32d2bc* owner;  // 0xc0
    u8 pad_0xc8[0x3ac - 0xc8];
    UnkShinesparkVec_l32d2bc velocity;  // 0x3ac
    u8 pad_0x3b8[0x6a0 - 0x3b8];
    UnkShinesparkMachine_l32d2bc machine;  // 0x6a0
};
static_assert(__builtin_offsetof(UnkShinespark_l32d2bc, machine) == 0x6a0, "layout");
static_assert(__builtin_offsetof(UnkShinesparkMachine_l32d2bc, pending) == 0xa4, "layout");

// Where the actor faces: the mover's direction without a body, the body's own unless it is held, else the
// transform's forward axis.
static inline UnkShinesparkVec_l32d2bc Facing(UnkShinesparkActor_l32d2bc* actor, UnkShinesparkMover_l32d2bc* mover) {
    UnkShinesparkBody_l32d2bc* body = actor->body;
    if (!body)
        return mover->direction;
    if (!body->field_0x2325 && !fn_71009e1310(body))
        return body->direction;
    const base::math::Matrix44& m = fn_710002614c(&actor->transform);
    return {m.m[2], m.m[6], m.m[10]};
}

inline f32 Dot(const UnkShinesparkVec_l32d2bc& a, const UnkShinesparkVec_l32d2bc& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline bool NearlyEqual(f32 value, f32 target) {
    return value + 0.001f >= target && value - 0.001f <= target;
}

void fn_710032d2bc(UnkShinespark_l32d2bc* self, UnkShinesparkContact_l32d2bc* contact) {
    {
        UnkShinesparkVec_l32d2bc back = -self->velocity;
        fn_7100e038b0(g_unk_7101d47310, &g_unk_71726b09b8, reinterpret_cast<UnkVec*>(&back), 0);
    }

    UnkShinesparkActor_l32d2bc* actor = self->owner->actor;
    if (UnkShinesparkMover_l32d2bc* mover = actor->mover) {
        UnkShinesparkVec_l32d2bc normal = contact->normal;
        UnkShinesparkVec_l32d2bc away = {-normal.x, -normal.y, -normal.z};
        UnkShinesparkVec_l32d2bc facing = Facing(actor, mover);
        if (Dot(facing, away) < -0.001f) {
            const UnkShinesparkVec_l32d2bc& n = contact->normal;
            if (!(n.y > 0.0f) || NearlyEqual(acosf(n.x * 0.0f + n.y + n.z * 0.0f), 0.7853982f)) {
                f32 side = static_cast<f32>((normal.x < 0.0f) - (normal.x > 0.0f));
                UnkShinesparkVec_l32d2bc push = {side, side * 0.0f, side * 0.0f};
                mover->Push(&push);
            }
        }
        f32 angle = atan2f(away.y, fabsf(away.x));
        fn_710033187c(&actor->props->bag, g_unk_71726b09c0, static_cast<f32>(angle * 180.0f / 3.141592653589793));
    }

    self->machine.Request(5);
}
