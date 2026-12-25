#pragma once

// CChozoCommanderGroundAttack: functions of this translation unit that other files call (tools/tu_map.py unit 648,
// 0x710042b828-0x710042bee0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHypersparkAttack3_ovb0023;
struct UnkOut_42bb48;
struct UnkHypersparkAttack_b46a1;
struct UnkSelf;
struct UnkSelf_7100438b48;
struct UnkSelf_710042bb48;
void fn_710042bb3c(UnkSelf_7100438b48* self);
void fn_710042baa8(UnkHypersparkAttack_b46a1* self);
void fn_710042bb40(UnkSelf* self);
bool fn_710042bb38(UnkHypersparkAttack3_ovb0023* self);
bool CChozoCommanderGroundAttack_ComputeDesiredAttackPos(UnkSelf_710042bb48* self, UnkOut_42bb48* out);

// CChozoCommanderGroundAttack's vtable (stored after CChozoCommanderAttack's by the copy constructors
// of the ground attacks).
extern void* g_unk_7101a356c8[];
