// CDemolitionBlockLifeComponent unit (unit 1374): picks the colour of the block's state (1 to 3) from a table;
// either restarts the colour blend from the target's colour towards it, or applies it to the target and its
// tint at once. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector4D;

// A colour as the table and the target hold it: red and green together, then blue and alpha.
struct UnkDemolitionRgba {
    CVector2D rg;
    f32 b;
    f32 a;

    UnkDemolitionRgba(const UnkDemolitionRgba& other) : rg(other.rg), b(other.b), a(other.a) {}
};

// The blend's vectors: copied member by member, assigned out of line (fn_710007b518).
struct UnkDemolitionVector : CVector4D {
    explicit UnkDemolitionVector(const UnkDemolitionRgba& colour) {
        x = colour.rg.x;
        y = colour.rg.y;
        z = colour.b;
        w = colour.a;
    }
    UnkDemolitionVector& operator=(const UnkDemolitionVector& other) asm("fn_710007b518");
};

struct UnkDemolitionColourTint {
    u8 pad_0x0[0x30];
    CVector4D* colour;  // 0x30
};

struct UnkDemolitionColourTarget {
    u8 pad_0x0[0x240];
    UnkDemolitionRgba colour;  // 0x240
    u8 pad_0x250[0x90];
    UnkDemolitionColourTint* tint;  // 0x2e0
};

struct UnkDemolitionColour {
    u8 pad_0x0[0x358];
    s32 state;                          // 0x358
    UnkDemolitionColourTarget* target;  // 0x360
    UnkDemolitionVector current;        // 0x368
    UnkDemolitionVector start;          // 0x378
    UnkDemolitionVector goal;           // 0x388
    f32 lerp;                           // 0x398
    f32 lerpHigh;                       // 0x39c
};

__attribute__((visibility("hidden"))) extern const UnkDemolitionRgba g_unk_710164b020[];

void fn_71008c6634(UnkDemolitionColour* self, bool lerp) {
    UnkDemolitionColourTarget* target = self->target;
    if (!target)
        return;
    s32 state = self->state < 3 ? self->state : 3;
    state = state > 1 ? state : 1;
    UnkDemolitionRgba colour = g_unk_710164b020[static_cast<u32>(state - 1)];
    if (lerp) {
        UnkDemolitionRgba from = target->colour;
        self->current = self->start = self->goal = reinterpret_cast<const UnkDemolitionVector&>(from);
        UnkDemolitionVector to(colour);
        self->start = self->current;
        self->goal = to;
        self->lerp = 0.5f;
        self->lerpHigh = 0.0f;
    } else {
        reinterpret_cast<UnkDemolitionVector&>(target->colour) = reinterpret_cast<const UnkDemolitionVector&>(colour);
        if (target->tint)
            *target->tint->colour = reinterpret_cast<const CVector4D&>(colour);
    }
}
