#pragma once

// Unit 2569 of tools/tu_map.py. Declarations only; names and layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// The report board and the report's entry (src/game/UnkTU2569/fn_7100ec4454.cpp defines them).
struct UnkReporter_lec4454;
struct UnkReportEntry_lec4454;
// Sends the board a report of `kind` with two ids and the extra entries.
bool fn_7100ec4454(UnkReporter_lec4454* self, u32 kind, base::global::CStrId a, base::global::CStrId b,
                   base::global::CRntVector<UnkReportEntry_lec4454>* extra);

// The unit's 32-byte entry (src/game/UnkTU2569/UnkTU2569_Index_ovb0245.cpp defines it) and its array.
template <bool kSwapped>
struct UnkIdEntryT_ovb0245;
using UnkIdVec_ovb0245 = base::global::CRntVector<UnkIdEntryT_ovb0245<true>>;
// Shrinks the array to `n` entries.
void fn_7100ec4fd4(UnkIdVec_ovb0245* v, u32 n);
