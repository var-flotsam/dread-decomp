#pragma once

// CChozoCommanderAttack, the base of the Chozo commander attack states (the unit that tools/tu_map.py
// puts fn_7100426b54 in): the owner actor sits at +0x8. The derived states pass themselves to the
// functions of the base unit. Only the members those functions touch are spelled out; the name and
// the layout are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/UnkActor.h"
#include "types.h"

struct UnkChozoCommanderAttack {
    u8 pad_0x0[0x8];
    UnkActor* field_0x8;  // the owner
};
static_assert(__builtin_offsetof(UnkChozoCommanderAttack, field_0x8) == 0x8, "UnkChozoCommanderAttack placeholder layout");

// When the owner has the sub-object at +0x220, sends it a request under the ids `id` and
// 0x71b15e29dc542a11 with the mode 2 when `flag` is set, else 0. Defined in
// src/game/CChozoCommanderAttack/fn_7100426b54.cpp.
void fn_7100426b54(UnkChozoCommanderAttack* self, u64 id, bool flag);

// The base update of the attacks, with the step (s0), which the derived updates pass on.
void fn_7100424b5c(UnkChozoCommanderAttack* self, f32 dt);

// The attack's reset: the base reset (fn_71003609b8), then, when the owner's AI component is a
// CChozoCommanderAIComponent, a request by the owner's current animation (fn_7100426b54).
void fn_71004269a4(UnkChozoCommanderAttack* self);
