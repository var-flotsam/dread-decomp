#pragma once

// CChozoCommanderKiStrikeAttack's layout (tools/tu_map.py unit 653), as far as the sources that include this
// know it (the unit header game/CChozoCommanderKiStrikeAttack.h stays declarations only). The class and its
// base are from reflection (src/reflection/CChozoCommanderKiStrikeAttack.cpp); the members' names are
// inferred.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderGroundAttack.h"
#include "reflected/CCharClassChozoCommanderKiStrikeAttack.h"
#include "types.h"

struct CChozoCommanderKiStrikeAttack : CChozoCommanderGroundAttack {
    ~CChozoCommanderKiStrikeAttack() override;
    // The attack's character class as its own type: the charging times, the slow motion and the distance
    // the strike covers are read from it.
    CCharClassChozoCommanderKiStrikeAttack* strike_char_class;  // 0x50
    s32 phase;     // 0x58: 0 while charging, then 1 (far) or 2 (near) once the strike starts
    f32 time;      // 0x5c: how long the attack has been charging
    bool started;  // 0x60: set once the target took the opening action
    u8 pad_0x61[0x23];
    bool active;  // 0x84
};
static_assert(__builtin_offsetof(CChozoCommanderKiStrikeAttack, strike_char_class) == 0x50, "strike_char_class");
static_assert(__builtin_offsetof(CChozoCommanderKiStrikeAttack, started) == 0x60, "started");
static_assert(__builtin_offsetof(CChozoCommanderKiStrikeAttack, active) == 0x84, "active");
