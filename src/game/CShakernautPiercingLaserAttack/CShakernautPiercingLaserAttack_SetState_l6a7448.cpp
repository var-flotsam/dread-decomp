// CShakernautPiercingLaserAttack unit (tools/tu_map.py unit 1042): switches the attack to a state and plays the
// state's animation. State 5 fires the laser (its effect, turned along the laser, and the scaled part of the owner),
// 3 and 6 switch the laser's collision on and off, and 7, on a walking enemy, turns the navigation and flips the
// direction the AI faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CEnemyMovement.h"
#include "game/CFXComponent.h"
#include "game/UnkActor.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkScaledRecord.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU308.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

extern CStrId g_unk_7172705c80 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705c88 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705c90 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705c98 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705ca0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705ca8 __attribute__((visibility("hidden")));
// The path of the laser's effect.
extern base::UnkStrIdMemberOf<g_file_path_pool> g_unk_7172705cf8 __attribute__((visibility("hidden")));

struct UnkShakernautLaserState_ovb0037;
struct UnkShakernautAttack_b65a4;
void fn_71006a7afc(UnkShakernautLaserState_ovb0037* self, CStrId id, bool flag);
bool fn_71006a7dc8(UnkShakernautAttack_b65a4* self);
void fn_7100209394(UnkXformNode* self, const UnkScaledRecord* record);

// The laser's collider.
struct UnkLaserCollider_l6a7448 {
    void** vtable;

    void SetMask(u32 mask) {
        reinterpret_cast<void (*)(UnkLaserCollider_l6a7448*, u32)>(vtable[0x60 / 8])(this, mask);
    }
};

struct UnkLaserAttack_l6a7448 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    s32 state;  // 0x30
    u8 pad_0x34[0x74 - 0x34];
    Vector3 center;      // 0x74
    Vector3 origin;      // 0x80
    Vector3 direction;   // 0x8c
    f32 length;          // 0x98
    u8 pad_0x9c[0xb8 - 0x9c];
    UnkLaserCollider_l6a7448* collider;  // 0xb8
};
static_assert(__builtin_offsetof(UnkLaserAttack_l6a7448, collider) == 0xb8, "layout");

struct UnkMovement_l6a7448 : ReflectedObject {
    u8 pad_0x8[0x971 - 0x8];
    u8 turned;  // 0x971
    u8 pad_0x972[0x9a0 - 0x972];
    CVector2D ground_start;  // 0x9a0
    CVector2D ground_end;    // 0x9a8
    u8 pad_0x9b0[0xa0c - 0x9b0];
    u8 inverted;  // 0xa0c
};
static_assert(__builtin_offsetof(UnkMovement_l6a7448, inverted) == 0xa0c, "layout");

struct UnkShakernautAI_l6a7448 : ReflectedObject {
    u8 pad_0x8[0x14810 - 0x8];
    CVector2D facing;  // 0x14810
};

// The kind-5 parameter block with its direction set.
struct UnkTurnParams_l6a7448 {
    void** vtable;
    Vector3 dir;   // 0x8
    bool has_dir;  // 0x14
    u32 field_0x18;
    bool field_0x1c;
    void* field_0x20;
    void* field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34
    bool field_0x38;
    bool field_0x39;
    bool field_0x3a;
    bool field_0x3b;
    bool field_0x3c;
    bool field_0x3d;

    explicit UnkTurnParams_l6a7448(const Vector3& direction) {
        field_0x1c = false;
        field_0x20 = nullptr;
        field_0x28 = nullptr;
        field_0x30 = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
        dir = direction;
        has_dir = true;
    }
};

template <class T, const CClass* (*Class)()>
static inline T* CastTo(void* object) {
    auto* reflected = static_cast<ReflectedObject*>(object);
    return fn_710009d50c(reflected->refl_GetDynamicClass(), Class()) ? static_cast<T*>(reflected) : nullptr;
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Spawns the looping, reversed effect of `path`.
static inline UnkFxObject_ovb0041* SpawnFx(UnkModelManager* manager, const void* path, Vector3 position,
                                           Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

// The unit direction of the ground under the enemy.
static inline Vector3 GroundDirection(UnkMovement_l6a7448* movement) {
    CVector2D along = movement->ground_end - movement->ground_start;
    f32 length = Length(along);
    if (length != 0.0f)
        along = along * (1.0f / length);
    return Vector3(along.x, along.y, 0.0f);
}

// The direction the enemy moves in: along the ground, or against it.
static inline Vector3 MoveDirection(UnkMovement_l6a7448* movement) {
    bool reversed = (movement->inverted != 0) ^ (movement->turned != 0);
    if (reversed)
        return -GroundDirection(movement);
    return GroundDirection(movement);
}

void fn_71006a7448(UnkShakernautLaserState_ovb0037* attack, s32 state) {
    auto* self = reinterpret_cast<UnkLaserAttack_l6a7448*>(attack);
    if (self->state == state)
        return;
    self->state = state;
    switch (state) {
    case 3:
        if (self->collider)
            self->collider->SetMask(0x8000000);
        fn_71006a7afc(attack, g_unk_7172705c80, false);
        break;
    case 4:
        fn_71006a7afc(attack, g_unk_7172705c88, false);
        break;
    case 5: {
        fn_71006a7afc(attack, g_unk_7172705c90, false);
        f32 angle = atan2f(self->direction.y, self->direction.x);
        UnkFxObject_ovb0041* laser = SpawnFx(ModelManager(), &g_unk_7172705cf8, self->origin,
                                             Vector3(0.0f, 0.0f, angle), Vector3(1.0f, 1.0f, 1.0f));
        if (!laser)
            break;
        {
            UnkScaledRecord bounds;
            fn_710021688c(20000.0f, &bounds, reinterpret_cast<const u32*>(&self->center));
            fn_7100209394(&laser->field_0x28, &bounds);
            fn_7100216934(reinterpret_cast<char*>(&bounds));
        }
        if (void* parts = self->owner->field_0x280) {
            auto* beam = reinterpret_cast<UnkFxObject_ovb0041*>(
                fn_7101152b90(static_cast<UnkWorld*>(parts), 0xf582daca4f5ac14c));
            Vector3 scale(self->length / 100.0f, 1.0f, 1.0f);
            beam->vtable->set_scale(beam, &scale);
        }
        break;
    }
    case 6:
        if (self->collider)
            self->collider->SetMask(0);
        fn_71006a7afc(attack, g_unk_7172705ca8, false);
        break;
    case 7: {
        if (fn_71006a7dc8(reinterpret_cast<UnkShakernautAttack_b65a4*>(attack))) {
            fn_71006a7afc(attack, g_unk_7172705c98, false);
            break;
        }
        fn_71006a7afc(attack, g_unk_7172705ca0, false);
        UnkMovement_l6a7448* movement = nullptr;
        if (self->owner->field_0x1f0)
            movement = CastTo<UnkMovement_l6a7448, fn_71010c74e0>(self->owner->field_0x1f0);
        if (fn_71010cc3a4(movement) != 1)
            break;
        Vector3 direction = MoveDirection(movement);
        if (void* navigation = self->owner->field_0x298) {
            UnkTurnParams_l6a7448 params(direction);
            fn_71006f4b0c(navigation, &params, 1);
        }
        auto* ai = CastTo<UnkShakernautAI_l6a7448, fn_71006ad0a4>(self->owner->field_0x240);
        ai->facing.x = -ai->facing.x;
        ai->facing.y = -ai->facing.y;
        break;
    }
    }
}
