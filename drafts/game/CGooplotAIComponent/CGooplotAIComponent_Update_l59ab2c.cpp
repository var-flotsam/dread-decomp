// CGooplotAIComponent (tools/tu_map.py unit 851): the per-frame update. It keeps the movement's last non-zero
// velocity, rearms the jump once the owner leaves its area and times the active state. Names and layouts are
// placeholders.
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "game/CAttackComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGooplotAIComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIGroup_g;
struct UnkGooshockerAI2_ovb0125;
struct UnkQuetzoaArea_A3_b75;
UnkAIGroup_g* fn_71011277a4(void* src);
UnkQuetzoaArea_A3_b75* fn_7101127964(void* spawn_point);
UnkQuetzoaArea_A3_b75* fn_7101119c90(UnkAIGroup_g* group);
u8 fn_710059ad88();

struct UnkGooplotArea_l59ab2c {
    void** vtable;

    bool Contains(const CVector2D& point) {
        return reinterpret_cast<bool (*)(UnkGooplotArea_l59ab2c*, const CVector2D*)>(vtable[0x50 / 8])(this, &point);
    }
};

struct UnkGooplotMovement_l59ab2c {
    void** vtable;
    u8 pad_0x8[0x68];
    base::math::Vector3 last_velocity;  // 0x70

    base::math::Vector3 GetVelocity() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkGooplotMovement_l59ab2c*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkGooplotSpawn_l59ab2c {
    u8 pad_0x0[0x10];
    void* spawn_point;  // 0x10
};

struct UnkGooplotOwner_l59ab2c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkGooplotMovement_l59ab2c* movement;  // 0x218
    u8 pad_0x220[0x58];
    void* attack;  // 0x278
    u8 pad_0x280[0x118];
    UnkGooplotSpawn_l59ab2c* spawn;  // 0x398
};

struct UnkGooplotState_l59ab2c {
    u8 pad_0x0[0x6f0];
    u32 mode;   // 0x6f0
    f32 limit;  // 0x6f4
};

// The jump members, from +0x146d8.
struct UnkGooplotJump_l59ab2c {
    bool active;
    u8 pad_0x1[0x118 - 0x1];
    UnkGooplotState_l59ab2c* state;  // 0x118
    s32 jumps;                       // 0x120
    u8 pad_0x124[0x19b - 0x124];
    bool field_0x19b;
    u8 pad_0x19c[0x1c0 - 0x19c];
    f32 timer;  // 0x1c0
};

struct UnkGooplotSelf_l59ab2c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkGooplotOwner_l59ab2c* owner;  // 0x30
    u8 pad_0x38[0x146d8 - 0x38];
    UnkGooplotJump_l59ab2c jump;  // 0x146d8

    void vf_0x7b8() { reinterpret_cast<void (*)(UnkGooplotSelf_l59ab2c*)>(vtable[0x7b8 / 8])(this); }
};

// The area of the spawn point, or of its group when the spawn point has none.
static inline UnkQuetzoaArea_A3_b75* FindArea(void* spawn_point, UnkAIGroup_g* group) {
    UnkQuetzoaArea_A3_b75* own = fn_7101127964(spawn_point);
    return own ? own : fn_7101119c90(group);
}

// Whether the owner stands outside that area; false when there is no area at all.
static inline bool IsOutsideArea(UnkGooplotSelf_l59ab2c* self) {
    UnkGooplotSpawn_l59ab2c* spawn = self->owner->spawn;
    void* spawn_point = spawn ? spawn->spawn_point : nullptr;
    UnkAIGroup_g* group = fn_71011277a4(spawn_point);
    UnkQuetzoaArea_A3_b75* area = FindArea(spawn_point, group);
    if (!area)
        return false;
    base::math::Vector3 position = self->owner->xform.GetTranslation();
    CVector2D point;
    fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
    return !reinterpret_cast<UnkGooplotArea_l59ab2c*>(area)->Contains(point);
}

void fn_710059ab2c(UnkGooshockerAI2_ovb0125* component, f32 dt) {
    UnkGooplotSelf_l59ab2c* self = reinterpret_cast<UnkGooplotSelf_l59ab2c*>(component);
    UnkGooplotJump_l59ab2c& jump = self->jump;
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    if (self->jump.field_0x19b)
        self->vf_0x7b8();

    {
        UnkGooplotMovement_l59ab2c* movement = self->owner->movement;
        base::math::Vector3 velocity = movement->GetVelocity();
        if (!(IsNear(velocity.x, 0.0f) && IsNear(velocity.y, 0.0f) && IsNear(velocity.z, 0.0f)))
            movement->last_velocity = velocity;
    }

    if (IsOutsideArea(self)) {
        jump.jumps = 0;
        UnkGooplotOwner_l59ab2c* owner = self->owner;
        if (owner && owner->attack) {
            UnkGooplotMovement_l59ab2c* movement = owner->movement;
            bool attacking = fn_7101136308(owner->attack);
            if (movement && !attacking && fn_71010cc3a4(movement) != 3) {
                if (jump.state->mode == 0 && (fn_710059ad88() & 1))
                    jump.active = true;
                else
                    fn_710059aa2c(reinterpret_cast<UnkGooplotAI*>(self));
            }
        }
    }

    if (jump.active) {
        jump.timer += dt;
        if (jump.timer >= jump.state->limit)
            fn_710059aa2c(reinterpret_cast<UnkGooplotAI*>(self));
    }
}
