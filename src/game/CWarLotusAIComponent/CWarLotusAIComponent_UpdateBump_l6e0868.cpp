// CWarLotusAIComponent unit: after the base update, refreshes the bump tuning from the parameters and, once
// the bump timer runs out, relaxes the impact factor towards zero and reports it to the property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>
#include <algorithm>
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;

struct UnkWarLotusBumpParams_l6e0868 {
    u8 pad_0x0[0x50c];
    f32 field_0x50c;
    f32 field_0x510;
    f32 field_0x514;
    f32 field_0x518;
};

struct UnkWarLotusBump_l6e0868 {
    UnkWarLotusBumpParams_l6e0868* params;  // 0x0
    f32 field_0x8;
    f32 field_0xc;
    f32 relax_rate;  // 0x10
    f32 field_0x14;
    f32 field_0x18;
    f32 timer;          // 0x1c
    f32 impact_factor;  // 0x20
    bool relaxing;      // 0x24
};

struct UnkWarLotusBagOwner_l6e0868 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkWarLotusOwner_l6e0868 {
    u8 pad_0x0[0x220];
    UnkWarLotusBagOwner_l6e0868* bag_owner;  // 0x220
};

struct UnkWarLotusAI_l6e0868 {
    u8 pad_0x0[0x30];
    UnkWarLotusOwner_l6e0868* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkWarLotusBump_l6e0868 bump;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkWarLotusAI_l6e0868, bump) == 0x146c8, "layout");

static inline bool IsNearZero(const f32& value) {
    return fabsf(value) <= FLT_EPSILON;
}

// Starts relaxing when there is an impact factor left to relax.
static inline bool StartRelaxing(UnkWarLotusBump_l6e0868* bump) {
    if (IsNearZero(bump->impact_factor))
        return false;
    bump->relaxing = true;
    return true;
}

static inline f32 RelaxTowardsZero(f32 value, f32 step) {
    if (value < 0.0f)
        return std::min(value + step, 0.0f);
    return std::max(value - step, 0.0f);
}

void fn_71006e0868(UnkWarLotusAI_l6e0868* self, f32 dt) {
    UnkWarLotusBump_l6e0868* bump = &self->bump;
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    if (UnkWarLotusBumpParams_l6e0868* params = bump->params) {
        bump->field_0x8 = 1.0f / params->field_0x50c;
        bump->field_0xc = 1.0f / params->field_0x510;
        bump->field_0x14 = params->field_0x514;
        bump->field_0x18 = params->field_0x518;
    }
    if (!(bump->timer > 0.0f) && !bump->relaxing)
        return;
    bump->timer -= dt;
    if (!(bump->timer < 0.0f))
        return;
    if (bump->relaxing || StartRelaxing(bump)) {
        bump->impact_factor = RelaxTowardsZero(bump->impact_factor, bump->relax_rate * dt);
        if (UnkWarLotusBagOwner_l6e0868* bag_owner = self->owner->bag_owner)
            fn_710033187c(&bag_owner->bag, CStrId("BumpToRelaxToImpactFactor", true), bump->impact_factor);
        if (IsNearZero(bump->impact_factor))
            bump->relaxing = false;
    }
}
