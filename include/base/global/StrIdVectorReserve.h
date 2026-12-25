#pragma once

// The string-id vector's Reserve, a call in the original where CStrId's vector is copied (0x710000542c,
// defined in src/base/UnkStrIdVec.cpp on base::UnkStrIdVec, the same layout). Include this where the
// original calls it; without it the compiler makes a copy of its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base::global {
template <>
void CRntVector<CStrId>::Reserve(u32 n) asm("fn_710000542c");
}  // namespace base::global
