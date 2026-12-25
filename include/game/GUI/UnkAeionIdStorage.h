#pragma once

// The storage of the HUD's list of Aeion item ids (fn_71011df1b0, GUI::CHUD's unit): an array of ids paired with
// a word, built from its elements and released by its destructor, fn_71011df574
// (src/game/GUI/CHUD/fn_71011df574.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <initializer_list>

#include "base/global/CRntVector.h"
#include "types.h"

struct UnkHudIdValue_ovb0017;
struct UnkIdWordPair;

struct UnkAeionIdStorage_l1df1b0 {
    alignas(base::global::CRntVector<UnkIdWordPair>) u8 array[sizeof(base::global::CRntVector<UnkIdWordPair>)];

    UnkAeionIdStorage_l1df1b0(std::initializer_list<UnkHudIdValue_ovb0017> items);
    ~UnkAeionIdStorage_l1df1b0() asm("fn_71011df574");
};
