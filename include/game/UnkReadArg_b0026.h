#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

// A typed pointer to a value the reader fills (a CName id here).
struct UnkReadArg_b0026 {
    const base::reflection::CType* type;
    u64* value;
};
