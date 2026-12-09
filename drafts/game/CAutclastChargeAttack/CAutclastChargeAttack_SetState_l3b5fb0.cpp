// CAutclastChargeAttack (tools/tu_map.py): sets the attack's state. State 1 snaps the movement's point to the
// grid along the owner's up axis, records it and its nav cell for both sides and picks; state 2 starts the
// wait; state 3 sends the end action and turns the movement when the target is behind. Names and layouts
// are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU362.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAutclastTunable_l3b5fb0 {
    u8 pad_0x0[0x28];
    f32 cooldown;  // 0x28
    u8 pad_0x2c[0x20];
    f32 wait;  // 0x4c
};

// The movement's grid parameters (+0x8e8 of the movement, when it is the expected kind).
struct UnkAutclastMoveParams_l3b5fb0 {
    u8 pad_0x0[0x8c];
    CVector2D point;  // 0x8c
    u8 pad_0x94[0x60];
    u32 field_0xf4;
    u32 field_0xf8;
};

// Where the movement stands on the nav mesh: a cell and a side.
struct UnkNavPlace_l3b5fb0 {
    u16 cell;
    u8 side;
    u8 pad_0x3[0xd];
    ~UnkNavPlace_l3b5fb0() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
};

struct UnkAutclastMovement_l3b5fb0 {
    void** vtable;
    u8 pad_0x8[0x8e0];
    UnkAutclastMoveParams_l3b5fb0 params;  // 0x8e8

    UnkAutclastMoveParams_l3b5fb0* Params() { return fn_71010cc3a4(this) == 1 ? &params : nullptr; }
    const u16* Cell() { return reinterpret_cast<const u16* (*)(UnkAutclastMovement_l3b5fb0*)>(vtable[0x2d0 / 8])(this); }
    UnkNavPlace_l3b5fb0 Place() {
        return reinterpret_cast<UnkNavPlace_l3b5fb0 (*)(UnkAutclastMovement_l3b5fb0*)>(vtable[0x2d8 / 8])(this);
    }
    void Turn() { reinterpret_cast<void (*)(UnkAutclastMovement_l3b5fb0*)>(vtable[0x348 / 8])(this); }
    base::math::Vector3 Facing() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkAutclastMovement_l3b5fb0*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkAutclastChargeAttack_l3b5fb0 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    u32 state;  // 0x30
    u8 pad_0x34[0x24];
    UnkNavMesh* navmesh;  // 0x58
    u32 field_0x60;
    f32 cooldown;  // 0x64
    f32 wait;      // 0x68
    bool field_0x6c;
    bool field_0x6d;
    u8 pad_0x6e[0x2];
    CVector2D points[2];  // 0x70
    u16 cells[2];         // 0x80
    u8 sides[2];          // 0x84
    u8 pad_0x86[0x2];
    u32 field_0x88;
    u32 field_0x8c;
};
static_assert(__builtin_offsetof(UnkAutclastChargeAttack_l3b5fb0, field_0x8c) == 0x8c, "layout");

void fn_71003b69b0(UnkAutclastChargeAttack_l3b5fb0* self);

// Rounds to the hundreds toward zero, then moves half a step away from zero.
static inline f32 SnapToGrid(f32 v) {
    s32 r = (s32)v / 100 * 100;
    s32 sign = r > 0 ? 1 : (r >> 31);
    return (f32)(r + sign * 50);
}

void fn_71003b5fb0(UnkAutclastChargeAttack_l3b5fb0* self, u32 state) {
    UnkActor* owner = self->owner;
    self->state = state;
    switch (state) {
    case 1: {
        f32 cooldown = reinterpret_cast<UnkAutclastTunable_l3b5fb0*>(&g_unk_71726bd2c8)->cooldown;
        self->field_0x60 = 0;
        self->cooldown = cooldown;
        auto* movement = static_cast<UnkAutclastMovement_l3b5fb0*>(owner->field_0x218);
        UnkAutclastMoveParams_l3b5fb0* params = movement->Params();
        CVector2D point = params->point;

        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        CVector3D axis = {m.m[1], m.m[5], m.m[9]};
        CVector2D up;
        fn_710007b430(&up, &axis);
        if (__builtin_fabsf(up.x) > 0.95f)
            point.y = SnapToGrid(point.y);
        else if (__builtin_fabsf(up.y) > 0.95f)
            point.x = SnapToGrid(point.x);

        u16 cell = *movement->Cell();
        u8 side;
        {
            UnkNavPlace_l3b5fb0 place = movement->Place();
            side = place.side;
        }
        fn_71002afe60(fn_710027a328(self->navmesh, cell), &side);

        params = movement->Params();
        self->field_0x88 = params->field_0xf4;
        self->field_0x8c = params->field_0xf8;
        self->field_0x6c = true;
        self->field_0x6d = true;
        self->points[0] = point;
        self->cells[0] = cell;
        self->points[1] = point;
        self->cells[1] = cell;
        self->sides[0] = side;
        self->sides[1] = side;
        fn_71003b69b0(self);
        break;
    }
    case 2:
        self->wait = reinterpret_cast<UnkAutclastTunable_l3b5fb0*>(&g_unk_71726bd2c8)->wait;
        break;
    case 3: {
        void* target = owner->field_0x220;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(target, 0xf37e3742fa8ad075, 0xf4061ff25a2163d6, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
        UnkActor* enemy = fn_7100d7c990(self->owner);
        UnkActor* me = self->owner;
        auto* movement = static_cast<UnkAutclastMovement_l3b5fb0*>(me->field_0x218);
        f32 dx = enemy->field_0x44 - me->field_0x44;
        f32 dy = enemy->field_0x54 - me->field_0x54;
        f32 dz = enemy->field_0x64 - me->field_0x64;
        base::math::Vector3 facing = movement->Facing();
        if (dx * facing.x + dy * facing.y + dz * facing.z < 0.0f)
            movement->Turn();
        break;
    }
    }
}
