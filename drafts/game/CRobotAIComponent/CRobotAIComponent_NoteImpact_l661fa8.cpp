// CRobotAIComponent's unit: after the base step, when the player lies in front of the owner (positive dot
// product of the owner's direction at +0x218 and the vector to the player), stores true under "bImpacted"
// in the owner's blackboard section g_unk_71726fd2f8 unless the blackboard is locked. The base step gets the hit's arguments.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTUProperty.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::global::CStrId;
using base::math::CVector3D;

extern CStrId g_unk_71726fd2f8;

struct UnkChozoWarriorAI_l499f78;
struct UnkChozoWarriorHitTarget_b67a2;
void fn_71011088e4(UnkChozoWarriorAI_l499f78* self, void* arg, UnkChozoWarriorHitTarget_b67a2** hit);

struct UnkRobotBlackboardOwner_l661fa8 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;
};

struct UnkRobotFacing_l661fa8 {
    u8 pad_0x0[0x10c];
    f32 x, y, z;

    CVector3D Direction() const { return {x, y, z}; }
};

struct UnkRobotActor_l661fa8 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];
    u8 pad_0x68[0x218 - 0x68];
    UnkRobotFacing_l661fa8* facing;
    u8 pad_0x220[0x240 - 0x220];
    UnkRobotBlackboardOwner_l661fa8* field_0x240;

    CVector3D Position() const { return {transform[0][3], transform[1][3], transform[2][3]}; }
};

struct UnkRobotAI_l661fa8 {
    u8 pad_0x0[0x30];
    UnkRobotActor_l661fa8* owner;
};

// Whether `target` lies on the side `actor` faces.
static inline bool IsFacing(const UnkRobotActor_l661fa8* actor, const UnkRobotActor_l661fa8* target) {
    const UnkRobotFacing_l661fa8* facing = actor->facing;
    if (!actor || !facing)
        return false;
    return Dot(facing->Direction(), target->Position() - actor->Position()) > 0.0f;
}

void fn_7100661fa8(UnkRobotAI_l661fa8* self, void* arg, UnkChozoWarriorHitTarget_b67a2** hit) {
    fn_71011088e4(reinterpret_cast<UnkChozoWarriorAI_l499f78*>(self), arg, hit);
    auto* player = reinterpret_cast<UnkRobotActor_l661fa8*>(fn_7100dec788(g_unk_7101d47310));
    UnkRobotActor_l661fa8* actor = self->owner;
    if (!IsFacing(actor, player))
        return;
    UnkRobotBlackboardOwner_l661fa8* o = actor->field_0x240;
    if (!o)
        return;
    CBlackboard* blackboard = &o->blackboard;
    static CStrId s_name("bImpacted", true);
    bool value = true;
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, g_unk_71726fd2f8)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&s_name), &v);
        }
    }
}
