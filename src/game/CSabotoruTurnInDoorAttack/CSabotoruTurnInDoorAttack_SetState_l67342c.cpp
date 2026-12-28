// CSabotoruTurnInDoorAttack's unit: fn_710067342c switches the attack to a state. State 1 goes to 3 when the
// Sabotoru AI's point lies in front of the owner, else to 2; state 3 ends the attack (state 4) once the door
// lock reached from the spawn point has its flag set, otherwise gives the movement its parameter blocks and
// picks the turn animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CSabotoruTurnInDoorAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU367.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::CClass;

struct UnkSabotoruAttack_ovb0118;
struct UnkSabotoruAI_l67a1f8;
void fn_710067a1f8(UnkSabotoruAI_l67a1f8* self);
void CSabotoruTurnInDoorAttack_SelectIdByOwnerOrientation(UnkSabotoruAttack_ovb0118* self);

struct UnkObject_l67342c {
    void** vtable;

    const CClass* GetClass() { return reinterpret_cast<const CClass* (*)(UnkObject_l67342c*)>(vtable[0])(this); }
};

template <const CClass* (*Class)()>
static inline bool IsKindOf(UnkObject_l67342c* object) {
    return fn_710009d50c(object->GetClass(), Class());
}

struct UnkVec3_l67342c {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkSabotoruAI_l67342c : UnkObject_l67342c {
    u8 pad_0x8[0x146e4];
    UnkVec3_l67342c point;  // 0x146ec
};

struct UnkSpawnPoint_l67342c : UnkObject_l67342c {
    u8 pad_0x8[0x3b0];
    u8 door_link[0x8];  // 0x3b8
};

struct UnkSpawnHolder_l67342c {
    u8 pad_0x0[0x10];
    UnkSpawnPoint_l67342c* spawn_point;
};

struct UnkLinkTarget_l67342c {
    u8 pad_0x0[0x10];
    UnkWeakTarget* door;
};

struct UnkMovement_l67342c : UnkObject_l67342c {
    u8 pad_0x8[0xf1];
    bool field_0xf9;

    void SetField_0xf9(bool value) {
        if (field_0xf9 != value) {
            field_0xf9 = value;
            reinterpret_cast<void (*)(UnkMovement_l67342c*)>(vtable[0x260 / 8])(this);
        }
    }
};

struct UnkOwner_l67342c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x178];
    UnkMovement_l67342c* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkSabotoruAI_l67342c* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* field_0x298;
    u8 pad_0x2a0[0xf8];
    UnkSpawnHolder_l67342c* spawn_point;  // 0x398
};
static_assert(__builtin_offsetof(UnkOwner_l67342c, ai) == 0x240, "layout");
static_assert(__builtin_offsetof(UnkOwner_l67342c, spawn_point) == 0x398, "layout");

struct UnkAttack_l67342c {
    u8 pad_0x0[0x8];
    UnkOwner_l67342c* owner;  // 0x8
    u8 pad_0x10[0x20];
    s32 state;  // 0x30
    u8 pad_0x34[0x24];
    UnkActorTarget* anim;  // 0x58
};
static_assert(__builtin_offsetof(UnkAttack_l67342c, anim) == 0x58, "layout");

struct UnkDoorLockFlags_l67342c {
    u8 pad_0x0[0xaee];
    u8 flag;
};

struct UnkMovementParams_l67342c {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    bool field_0x24;
    u8 pad_0x25[3];
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 field_0x3c;
    u8 field_0x3d;
};

// The door the spawn point's link holds, if any.
static inline UnkWeakTarget* LinkedDoor(UnkSpawnPoint_l67342c* spawn_point) {
    UnkLinkTarget_l67342c* target = *reinterpret_cast<UnkLinkTarget_l67342c**>(
        fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(spawn_point->door_link)));
    return target ? target->door : nullptr;
}

void fn_710067342c(UnkSabotoruAttack_A3_b73* attack, s32 state) {
    UnkAttack_l67342c* self = reinterpret_cast<UnkAttack_l67342c*>(attack);
    if (self->state == state)
        return;
    self->state = state;
    switch (state) {
    case 1: {
        UnkSabotoruAI_l67342c* owned_ai = self->owner->ai;
        UnkSabotoruAI_l67342c* ai = IsKindOf<fn_7100677dd4>(owned_ai) ? owned_ai : nullptr;
        UnkVec3_l67342c point = ai->point;
        f32 pos_x = self->owner->transform.m[3];
        f32 pos_y = self->owner->transform.m[7];
        f32 pos_z = self->owner->transform.m[11];
        f32 dx = point.x - pos_x;
        f32 dy = point.y - pos_y;
        f32 dz = point.z - pos_z;
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        auto tmp2 = m.m[2];
        auto tmp1 = -m.m[6];
        auto tmp4 = -m.m[10];
        if (0.0f < dx * tmp2 - tmp1 * dy + -dz * tmp4)
            return fn_710067342c(attack, 3);
        return fn_710067342c(attack, 2);
    }
    case 2:
        return fn_71006737fc(reinterpret_cast<UnkSabotoruAttack_ovb0118*>(self), 0x46df135dc0645df0);
    case 3: {
        UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
        if (fn_71010d7a6c(target->field_0x200) && self->owner->spawn_point) {
            UnkSpawnPoint_l67342c* spawn_point = self->owner->spawn_point->spawn_point;
            if (spawn_point && IsKindOf<fn_7100a1b7b4>(spawn_point) && LinkedDoor(spawn_point)) {
                UnkDoorLock* lock = fn_71002af860(LinkedDoor(spawn_point));
                if (reinterpret_cast<UnkDoorLockFlags_l67342c*>(lock)->flag && fn_71008d5e08(lock)) {
                    fn_7101178e08(self->anim, 6, 0, 0, -1.0f);
                    fn_7101178e08(self->anim, 0xb, 0, 0, -1.0f);
                    fn_710117662c(self->anim, 0xc, 0, false, false, -1.0f);
                    return fn_710067342c(attack, 4);
                }
            }
        }

        UnkMovement_l67342c* movement = self->owner->movement;
        if (movement && IsKindOf<fn_71010c74e0>(movement)) {
            if (void* nav = self->owner->field_0x298) {
                UnkParams params;
                params.field_0x1c = 0;
                __builtin_memset(params.field_0x20, 0, 16);
                params.field_0x30 = 0;
                params.vtable = g_unk_7101a25b10 + 2;
                __builtin_memset(params.field_0x8, 0, 13);
                params.field_0x39 = 0;
                params.field_0x3b = 0;
                params.field_0x3d = 0;
                params.field_0x34 = 5;
                fn_71006f4b0c(nav, &params, 1);
            }
            UnkMovementParams_l67342c params;
            params.field_0xc = 0;
            params.field_0x14 = 0;
            params.field_0x18 = {};
            params.field_0x24 = false;
            params.field_0x28 = {};
            params.field_0x34 = false;
            params.vtable = g_unk_7101a2e208 + 2;
            params.field_0x38 = 3;
            params.field_0x3c = 0;
            params.field_0x3d = 1;
            fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &params, 1);
            movement->SetField_0xf9(true);
        }
        UnkSabotoruAI_l67342c* ai = self->owner->ai;
        fn_710067a1f8(reinterpret_cast<UnkSabotoruAI_l67a1f8*>(ai && IsKindOf<fn_7100677dd4>(ai) ? ai : nullptr));
        return CSabotoruTurnInDoorAttack_SelectIdByOwnerOrientation(reinterpret_cast<UnkSabotoruAttack_ovb0118*>(self));
    }
    case 4:
        return fn_71006737fc(reinterpret_cast<UnkSabotoruAttack_ovb0118*>(self), 0xf3714ec0d2522f3b);
    }
}
