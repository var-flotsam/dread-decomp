// CAutclastChargeAttack (tools/tu_map.py): sets the attack's state. State 1 snaps the movement's point to the
// grid along the owner's up axis and records it with its nav cell for both sides; state 2 starts the wait;
// state 3 sends the end action and turns the movement when the target is behind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAutclastChargeAttack.h"
#include "game/UnkActionSend.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU362.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAutclastTunable_l3b5fb0 {
    u8 pad_0x0[0x28];
    f32 cooldown;  // 0x28
    u8 pad_0x2c[0x20];
    f32 wait;  // 0x4c
};

// A point of the grid, copied member by member.
struct UnkGridPoint_l3b5fb0 {
    f32 x;
    f32 y;

    UnkGridPoint_l3b5fb0(const UnkGridPoint_l3b5fb0& o) : x(o.x), y(o.y) {}
    UnkGridPoint_l3b5fb0& operator=(const UnkGridPoint_l3b5fb0& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// The movement's grid parameters (+0x8e8 of the movement, when it is the expected kind).
struct UnkAutclastMoveParams_l3b5fb0 {
    u8 pad_0x0[0x8c];
    UnkGridPoint_l3b5fb0 point;  // 0x8c
    u8 pad_0x94[0x60];
    u32 field_0xf4;
    u32 field_0xf8;
};

// Where the movement stands on the nav mesh: a cell and a side.
struct UnkNavPlace_l3b5fb0 {
    u16 cell;
    u8 side;
    u8 pad_0x3[0x9];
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
    bool set[2];   // 0x6c: whether each side's place below is filled in
    u8 pad_0x6e[0x2];
    UnkGridPoint_l3b5fb0 points[2];  // 0x70
    u16 cells[2];                    // 0x80
    u8 sides[2];                     // 0x84
    u8 pad_0x86[0x2];
    u32 field_0x88;
    u32 field_0x8c;
};
static_assert(__builtin_offsetof(UnkAutclastChargeAttack_l3b5fb0, field_0x8c) == 0x8c, "layout");

struct UnkAutclastChargeAttack_l3b6338;  // the same object as the update (fn_71003b6338) declares it

// Rounds to the hundreds toward zero, then moves half a step away from zero.
static inline f32 SnapToGrid(f32 v) {
    s32 r = static_cast<s32>(v) / 100 * 100;
    s32 sign = (r > 0) - (r < 0);
    return static_cast<f32>(r + sign * 50);
}

static inline CVector3D UpAxis(UnkActor* owner) {
    const base::math::Matrix44& m = reinterpret_cast<Transform*>(owner->field_0x38)->GetMatrix();
    return CVector3D{m.m[1], m.m[5], m.m[9]};
}

inline base::math::Vector3 Position_l3b5fb0(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_71003b5fb0(UnkAutclastChargeAttack_l3b6338* attack, u32 state) {
    auto* self = reinterpret_cast<UnkAutclastChargeAttack_l3b5fb0*>(attack);
    UnkActor* owner = self->owner;
    self->state = state;
    switch (state) {
    case 1: {
        const f32 cooldown = reinterpret_cast<UnkAutclastTunable_l3b5fb0*>(&g_tunable_char_class_autclast_ai_component)->cooldown;
        self->field_0x60 = 0;
        self->cooldown = cooldown;
        auto* movement = static_cast<UnkAutclastMovement_l3b5fb0*>(owner->field_0x218);
        UnkAutclastMoveParams_l3b5fb0* params = movement->Params();
        UnkGridPoint_l3b5fb0 point = params->point;

        {
            CVector2D up;
            CVector3D axis = UpAxis(self->owner);
            fn_710007b430(&up, &axis);
            if (__builtin_fabsf(up.x) > 0.95f)
                point.y = SnapToGrid(point.y);
            else if (__builtin_fabsf(up.y) > 0.95f)
                point.x = SnapToGrid(point.x);
        }

        u16 cell = *movement->Cell();
        u8 side = movement->Place().side;
        fn_71002afe60(fn_710027a328(self->navmesh, cell), &side);

        params = movement->Params();
        self->field_0x88 = params->field_0xf4;
        self->field_0x8c = params->field_0xf8;
        for (u32 i = 0; i < 2; ++i) {
            self->set[i] = true;
            self->points[i] = point;
            self->cells[i] = cell;
            self->sides[i] = side;
        }
        fn_71003b69b0(attack);
        break;
    }
    case 2:
        self->wait = reinterpret_cast<UnkAutclastTunable_l3b5fb0*>(&g_tunable_char_class_autclast_ai_component)->wait;
        break;
    case 3: {
        UnkSendAction(owner->field_0x220, 0xf37e3742fa8ad075, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
        UnkActor* enemy = fn_7100d7c990(self->owner);
        UnkActor* me = self->owner;
        auto* movement = static_cast<UnkAutclastMovement_l3b5fb0*>(me->field_0x218);
        const base::math::Vector3 target = Position_l3b5fb0(enemy);
        const base::math::Vector3 mine = Position_l3b5fb0(me);
        f32 dx = target.x - mine.x;
        f32 dy = target.y - mine.y;
        f32 dz = target.z - mine.z;
        base::math::Vector3 facing = movement->Facing();
        if (dx * facing.x + dy * facing.y + dz * facing.z < 0.0f)
            movement->Turn();
        break;
    }
    }
}
