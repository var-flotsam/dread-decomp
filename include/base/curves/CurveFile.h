#pragma once

// base::curves::CurveFile: the start of a curve file (.bcurv) as it is held in memory: a header, then the offsets of
// its curves, then the curves. The type name and the member names are inferred: no reflection entry, RTTI or
// string names them, and mercury-engine-data-structures (docs/references.md) has no reader for the format.
//
// base::curves::CCurveResource keeps the file's contents as one of these (its `curves`). A curve starts with a
// word whose low four bits pick how it is evaluated; fn_7100027910 evaluates one at a value (through the table of
// evaluators at 0x7101d4ee20). The readers:
// - the fifteen samplers of unit 2181's records (fn_7100c79a80 and its siblings, src/game_aca57c/
//   fn_7100c79a80.cpp) evaluate every curve at one value, through the resource a record keeps at its +0x58
//   (set by fn_7100c7ab58);
// - CScorpiusAIComponent's fn_7100695900 evaluates the first curve and, when there are at least two, the second.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

namespace base::curves {

struct CurveFile {
    // Documented unknown: the files in the game's packs hold 1 here. No reader was found
    // (data/documented_unknowns.csv).
    u32 field_0x0;
    // Documented unknown: the files in the game's packs hold a mask with one bit per curve here (0x7f with seven
    // curves, 0x1f with five). No reader was found (data/documented_unknowns.csv).
    u32 field_0x4;
    u32 curve_count;  // 0x8
    // Where each curve starts, counted in bytes from curve_offsets[0].
    u32 curve_offsets[1];  // 0xc, curve_count of them

    // The curve at `index`, for fn_7100027910.
    const void* Curve(u32 index) const {
        return reinterpret_cast<const u8*>(curve_offsets) + curve_offsets[index];
    }
};
static_assert(__builtin_offsetof(CurveFile, curve_offsets) == 0xc, "base::curves::CurveFile layout");

}  // namespace base::curves
