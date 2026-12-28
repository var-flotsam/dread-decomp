// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): picks the colour of the block's state (1 to 3)
// from a table; either starts a half-second blend from the node's colour towards it, or gives it to the node
// (and to the node's tint) at once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "game/CDemolitionBlockLifeComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector4D;

// A colour (red and green are copied together), assigned out of line as a CVector4D is.
struct UnkDemolitionColour_l8c6634 {
    CVector2D rg;
    f32 b;
    f32 a;

    UnkDemolitionColour_l8c6634() = default;
    UnkDemolitionColour_l8c6634(const CVector2D& rg_, f32 b_, f32 a_) : rg(rg_), b(b_), a(a_) {}
    UnkDemolitionColour_l8c6634(const UnkDemolitionColour_l8c6634& other) : rg(other.rg), b(other.b), a(other.a) {}
    UnkDemolitionColour_l8c6634& operator=(const UnkDemolitionColour_l8c6634& other) asm("fn_710007b518");
};

struct UnkDemolitionTint_l8c6634 {
    u8 pad_0x0[0x30];
    CVector4D* colour;  // 0x30
};

struct UnkDemolitionNode_l8c6634 {
    u8 pad_0x0[0x240];
    UnkDemolitionColour_l8c6634 colour;  // 0x240
    u8 pad_0x250[0x90];
    UnkDemolitionTint_l8c6634* tint;  // 0x2e0
};

// The colour blend fn_71008c6b0c steps.
struct UnkDemolitionBlend_l8c6634 {
    UnkDemolitionColour_l8c6634 current;  // 0x0
    UnkDemolitionColour_l8c6634 start;    // 0x10
    UnkDemolitionColour_l8c6634 goal;     // 0x20
    f32 duration;                         // 0x30
    f32 elapsed;                          // 0x34
};

struct UnkDemolitionLife_l8c6634 {
    u8 pad_0x0[0x358];
    s32 state;                         // 0x358
    UnkDemolitionNode_l8c6634* node;   // 0x360
    UnkDemolitionBlend_l8c6634 blend;  // 0x368
};
static_assert(__builtin_offsetof(UnkDemolitionLife_l8c6634, blend) == 0x368, "");

void fn_71008c6634(UnkDemolitionLife_l8c6634* self, bool blend) {
    UnkDemolitionNode_l8c6634* node = self->node;
    if (!node)
        return;
    s32 state = self->state < 3 ? self->state : 3;
    state = state > 1 ? state : 1;
    UnkDemolitionColour_l8c6634 colour =
        reinterpret_cast<const UnkDemolitionColour_l8c6634&>(g_unk_710164b020[static_cast<u32>(state - 1)]);
    UnkDemolitionColour_l8c6634& nodeColour = node->colour;
    if (blend) {
        CVector2D rg = nodeColour.rg;
        UnkDemolitionColour_l8c6634 from(rg, nodeColour.b, nodeColour.a);
        self->blend.current = self->blend.start = self->blend.goal = from;
        UnkDemolitionColour_l8c6634 to;
        to.rg.x = colour.rg.x;
        to.rg.y = colour.rg.y;
        to.b = colour.b;
        to.a = colour.a;
        self->blend.start = self->blend.current;
        self->blend.goal = to;
        self->blend.duration = 0.5f;
        self->blend.elapsed = 0.0f;
    } else {
        nodeColour = colour;
        if (node->tint)
            *node->tint->colour = reinterpret_cast<const CVector4D&>(colour);
    }
}
