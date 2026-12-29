// Unit 684 (tools/tu_map.py; hint CChozoRobotSoldierDisruptionFieldAttack): the attack's start test. It fails
// when fn_7100df5740 of the game manager says no, or when the owner's target (fn_7100d7c990) is farther away
// than the tunable radius at g_tunable_char_class_chozo_robot_soldier_disruption_field_attack + 0x2c; otherwise the base attack's test (fn_7100360b84) decides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAttack.h"
#include "game/CCharClassChozoRobotSoldierDisruptionFieldAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "reflected/CCharClassChozoRobotSoldierDisruptionFieldAttack/CTunableCharClassChozoRobotSoldierDisruptionFieldAttack.h"
#include "types.h"
#include "game/UnkTU2553.h"

using base::math::CVector3D;

static inline CVector3D Pos(const UnkActor* a) {
    return {a->field_0x44, a->field_0x54, a->field_0x64};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; not proved under rules 13 of tools/equiv_test.py: at the call to 0x7100360b84 the two builds may differ in v2, which that callee's bound may read and its estimate does not, so the test is inconclusive.
bool fn_710046971c(CAttack* self, void* arg, u32 mode) {
    if (!fn_7100df5740(g_unk_7101d47310))
        return false;
    UnkActor* target = fn_7100d7c990(OwnerActor(self));
    if (target) {
        CVector3D t = Pos(target);
        CVector3D p = Pos(OwnerActor(self));
        f32 dx = t.x - p.x;
        f32 dy = t.y - p.y;
        f32 dz = t.z - p.z;
        f32 dist2 = dx * dx + dy * dy + dz * dz;
        const auto& tunable = reinterpret_cast<const CCharClassChozoRobotSoldierDisruptionFieldAttack::
                                                   CTunableCharClassChozoRobotSoldierDisruptionFieldAttack&>(
            g_tunable_char_class_chozo_robot_soldier_disruption_field_attack);
        f32 radius = tunable.fExplosionRadius;
        radius *= radius;
        if (dist2 > radius)
            return false;
    }
    return fn_7100360b84(self, arg, mode);
}
