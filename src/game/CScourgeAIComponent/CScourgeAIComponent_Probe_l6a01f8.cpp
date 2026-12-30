// CScourgeAIComponent's unit: runs the AI's sweep (fn_710069fe28) with the owner's movement collision mask
// and says whether it hit; the closest distance goes to `distance` (FLT_MAX when nothing is hit).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/Vector3.h"
#include "game/CAbilityShinespark.h"
#include "game/CScourgeAIComponent.h"
#include "game/UnkCollisionHitAssign.h"
#include "game/UnkTU365.h"
#include "types.h"

// The hit query the sweep fills.
struct UnkProbeQuery_l6a01f8 {
    void** vtable;
    UnkCollisionHit_7101a20ed8 hit;
    bool field_0x50;

    UnkProbeQuery_l6a01f8() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkProbeQuery_l6a01f8() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkProbeMovement_l6a01f8 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkProbeActor_l6a01f8 {
    u8 pad_0x0[0x218];
    UnkProbeMovement_l6a01f8* movement;  // 0x218
};

struct UnkScourgeAI_ovb0115;

struct UnkProbeAI_l6a01f8 {
    u8 pad_0x0[0x30];
    UnkProbeActor_l6a01f8* actor;  // 0x30
};

bool fn_71006a01f8(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const base::math::Vector3* pos,
                   const base::math::Vector3* forward, const base::math::Vector3* up, f32* distance, bool flag) {
    *distance = 3.40282347e+38f;
    UnkCollisionHit_7101a20ed8 hit;
    UnkProbeMovement_l6a01f8* movement = reinterpret_cast<UnkProbeAI_l6a01f8*>(self)->actor->movement;
    if (!movement)
        return false;
    u32 mask = movement->mask;
    UnkProbeQuery_l6a01f8 query;
    bool found = false;
    if (fn_710069fe28(self, angle, range, width, pos, forward, up, mask, &query, distance, false)) {
        AssignCollisionHit(&hit, &query.hit);
        found = true;
    }
    return found;
}
