// CChozoRobotSoldierCannonShotAttack's unit: whether the cannon shot may start. The base check must pass, a
// robot soldier must not be cooling down or held back by the others in the list, and the line of fire from
// the owner's position must be free.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAttack.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/CChozoRobotSoldierCannonShotPattern.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkRobotSoldierAI_b49;
struct UnkRobotSoldierAI_ovb0002;
bool fn_7100474ae0(UnkRobotSoldierAI_ovb0002* self);
bool fn_7100474b20(UnkRobotSoldierAI_ovb0002* self);
f32 fn_71004738b8(UnkRobotSoldierAI_ovb0002* self);

struct UnkLineOfFire_l477e48;

struct UnkCannonShotTunable_l464a50 {
    u8 pad_0x0[0x30];
    f32 field_0x30;
};

struct UnkCannonShotAttacks_l464a50 {
    u8 pad_0x0[0x1a0];
    CAttack* current;  // 0x1a0
};

struct UnkCannonShotOwner_l464a50 {
    u8 pad_0x0[0x38];
    f32 placement[16];  // 0x38
    u8 pad_0x78[0x240 - 0x78];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x278 - 0x248];
    UnkCannonShotAttacks_l464a50* attacks;  // 0x278
};

struct UnkCannonShotAI_l464a50 {
    u8 pad_0x0[0x30];
    UnkCannonShotOwner_l464a50* owner;  // 0x30
};

struct UnkCannonShotListEntry_l464a50 {
    u8 pad_0x0[0x10];
    UnkCannonShotAI_l464a50* ai;  // 0x10
};

struct UnkCannonShotList_l464a50 {
    UnkCannonShotListEntry_l464a50** data;
    u32 count;

    UnkCannonShotListEntry_l464a50** begin() const { return data; }
    UnkCannonShotListEntry_l464a50** end() const { return data + count; }
};

struct UnkCannonShot_l464a50 {
    void** vtable;
    UnkCannonShotOwner_l464a50* owner;  // 0x8
};

inline UnkRobotSoldierAI_ovb0002* AsAI(void* ai) {
    return static_cast<UnkRobotSoldierAI_ovb0002*>(ai);
}

// Whether the other soldier's current attack is this one (by name).
inline bool RunsSameAttack(UnkCannonShotAI_l464a50* other, UnkCannonShot_l464a50* self) {
    UnkCannonShotAttacks_l464a50* attacks = other->owner->attacks;
    if (!attacks || !attacks->current)
        return false;
    const auto& theirs = *fn_7100360890(attacks->current);
    const auto& ours = *fn_7100360890(reinterpret_cast<CAttack*>(self));
    return theirs == ours;
}

bool fn_7100464a50(UnkCannonShot_l464a50* self, void* arg, u32 mode) {
    if (!fn_7100360b84(reinterpret_cast<CAttack*>(self), arg, mode))
        return false;
    ReflectedObject* ai = self->owner->ai;
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710046ea2c())) {
        if (fn_71004718fc(reinterpret_cast<UnkRobotSoldierAI_b49*>(ai)) &&
            !(fn_71004738b8(AsAI(ai)) >= reinterpret_cast<const UnkCannonShotTunable_l464a50*>(&g_tunable_char_class_chozo_robot_soldier_cannon_shot_attack)->field_0x30))
            return false;
        const bool held = fn_7100474b20(AsAI(ai));
        u32 free = !held;
        if (!held && !fn_7100474ae0(AsAI(ai))) {
            for (UnkCannonShotListEntry_l464a50* entry : *reinterpret_cast<const UnkCannonShotList_l464a50*>(fn_710046eee4())) {
                UnkCannonShotAI_l464a50* other = entry ? entry->ai : nullptr;
                if (other == reinterpret_cast<UnkCannonShotAI_l464a50*>(ai))
                    continue;
                free = !fn_7100472fa4(reinterpret_cast<UnkRobotSoldierAI_b49*>(other)) &&
                       !fn_71004718fc(reinterpret_cast<UnkRobotSoldierAI_b49*>(other)) && !RunsSameAttack(other, self);
                if (!free)
                    break;
            }
        }
        if (!(free & 1))
            return false;
    }
    const f32* placement = self->owner->placement;
    const base::math::Vector3 pos(placement[3], placement[7], placement[11]);
    return fn_7100464be8(reinterpret_cast<UnkLineOfFire_l477e48*>(self), &pos, nullptr, 0);
}
