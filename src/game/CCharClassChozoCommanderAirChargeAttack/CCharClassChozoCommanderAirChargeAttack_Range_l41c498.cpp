// CCharClassChozoCommanderAirChargeAttack's unit: the attack's range (+0x40), or -1 when the actor's
// CChozoCommanderAIComponent puts it within half its reach plus 10 of the wall behind it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkAirChargeWalls_l41c498 {
    f32 left;
    f32 field_0x4;
    f32 right;
};

struct UnkAirChargeCommander_l41c498 {
    u8 pad_0x0[0x15d1c];
    f32 field_0x15d1c;  // the first of UnkAirChargeWalls_l41c498

    const UnkAirChargeWalls_l41c498* Walls() const {
        return reinterpret_cast<const UnkAirChargeWalls_l41c498*>(&field_0x15d1c);
    }
};

struct UnkAirChargeAttack_l41c498 {
    u8 pad_0x0[0x40];
    f32 range;  // 0x40
};

static inline const UnkAirChargeWalls_l41c498* FindWalls(base::reflection::ReflectedObject* component) {
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()))
        return reinterpret_cast<UnkAirChargeCommander_l41c498*>(component)->Walls();
    return nullptr;
}

f32 fn_710041c498(UnkAirChargeAttack_l41c498* self, UnkActor* actor) {
    f32 range = self->range;
    if (actor) {
        const UnkAirChargeWalls_l41c498* walls = FindWalls(static_cast<base::reflection::ReflectedObject*>(actor->field_0x240));
        if (walls) {
            void* tracked = actor->field_0x1f8;
            if (tracked) {
                const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
                const bool left = !(m.m[2] >= 0.0f);
                const f32& end = walls->right;
                const f32& mid = actor->field_0x44;
                const f32& low = left ? mid : walls->left;
                const f32& high = left ? end : mid;
                const f32 dist = high - low;
                const UnkAIReach reach = fn_7100977b90(tracked);
                if (dist <= reach.radius * 0.5f + 10.0f)
                    range = -1.0f;
            }
        }
    }
    return range;
}
