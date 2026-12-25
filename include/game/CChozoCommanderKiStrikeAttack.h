#pragma once

// CChozoCommanderKiStrikeAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 653,
// 0x7100434e94-0x7100437208). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
extern void* g_unk_7101a35d30[];

// The attack's own steps (layout: game/CChozoCommanderKiStrikeAttackLayout.h).
struct CChozoCommanderKiStrikeAttack;
void fn_7100435da8(CChozoCommanderKiStrikeAttack* self);  // the update while charging
void fn_7100436004(CChozoCommanderKiStrikeAttack* self);  // places the target on the owner's grab bone
void fn_7100436284(CChozoCommanderKiStrikeAttack* self);  // starts the strike
f32 fn_71004367c0(CChozoCommanderKiStrikeAttack* self);   // the height gap between the grab bone and the commander
