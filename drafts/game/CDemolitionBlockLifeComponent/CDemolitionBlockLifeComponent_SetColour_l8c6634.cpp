// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): picks the colour for the block's state (1 to 3)
// from a table; either starts a lerp from the target's current colour to it, or applies it straight away (to the
// target and the target's tint at +0x2e0). Names and layouts are placeholders.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkDemolitionColourTint {
    u8 pad_0x0[0x30];
    CVector4D* colour;  // 0x30
};

struct UnkDemolitionColourTarget {
    u8 pad_0x0[0x240];
    CVector4D colour;  // 0x240
    u8 pad_0x250[0x90];
    UnkDemolitionColourTint* field_0x2e0;
};

struct UnkDemolitionColour {
    u8 pad_0x0[0x358];
    s32 state;  // 0x358
    UnkDemolitionColourTarget* target;  // 0x360
    CVector4D current;                  // 0x368
    CVector4D start;                    // 0x378
    CVector4D goal;                     // 0x388
    f32 lerp;                           // 0x398
    f32 lerpHigh;                       // 0x39c
};

extern UnkVector4D g_unk_710164b020[] __attribute__((visibility("hidden")));

void fn_71008c6634(UnkDemolitionColour* self, bool lerp) {
    UnkDemolitionColourTarget* target = self->target;
    if (!target)
        return;
    s32 state = self->state < 3 ? self->state : 3;
    if (state <= 1)
        state = 1;
    UnkVector4D colour = g_unk_710164b020[static_cast<u32>(state - 1)];
    if (lerp) {
        UnkVector4D from = UnkVector4D(target->colour);
        Assign(self->goal, from);
        Assign(self->start, self->goal);
        Assign(self->current, self->start);
        Assign(self->start, self->current);
        UnkVector4D to = colour;
        Assign(self->goal, to);
        self->lerp = 0.5f;
        self->lerpHigh = 0.0f;
    } else {
        Assign(target->colour, colour);
        if (target->field_0x2e0)
            *target->field_0x2e0->colour = colour;
    }
}
