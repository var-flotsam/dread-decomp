#pragma once

// What spells CInventoryComponent's two maps as members. The first keeps the amount of each item by its id, each
// amount a number of its own on the heap (CInventoryComponent_DeleteAndClearItemAmounts deletes them); the second
// keeps, for some item ids, a flag (fn_71011415f4 fills it in, fn_7101142a28 looks it up).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
