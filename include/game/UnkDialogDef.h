#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameBlackboard.h"

// A property seen as a definition whose qualified id (game/UnkGameBlackboard.h) is built on first
// use (as in src/game/CGameManager.cpp).
struct UnkDialogDef : GameBBPropDef {
    u64 field_0x8;
    CGameBBPropID qid;
};
