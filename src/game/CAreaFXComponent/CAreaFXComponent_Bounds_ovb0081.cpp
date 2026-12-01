// CAreaFXComponent unit (tools/tu_map.py unit 1263): fn_71007fe090, the pair of points for two targets
// within a rectangle record: fn_71007fdd80 gives each point directly (0), says the target is inside
// (2, which sets *hit) or neither; for 0 the point comes from fn_71007fdc30 instead (the record layouts
// repeat CAreaFXComponent_Pair_A5_b66.cpp's). Names and layouts are placeholders.
#include "game/CAreaFXComponent.h"
#include "game/UnkAreaFXPoint_ovb0081.h"
#include "game/UnkAreaFXResult_A5_b66.h"
#include "types.h"

struct UnkAreaFXPointPair_ovb0081 {
    UnkAreaFXPoint_ovb0081 first;
    UnkAreaFXPoint_ovb0081 second;
};

s32 fn_71007fdd80(UnkAreaFXRecord_A5_b66 record, void* target, UnkAreaFXPoint_ovb0081* out);

UnkAreaFXPointPair_ovb0081 fn_71007fe090(UnkAreaFXRecord_A5_b66 record, void* a, void* b, void* c, bool* hit) {
    UnkAreaFXPointPair_ovb0081 out;
    s32 r = fn_71007fdd80(record, b, &out.first);
    if (r == 0)
        out.first.Set(fn_71007fdc30(record, a, b));
    else if (r == 2)
        *hit = true;
    r = fn_71007fdd80(record, c, &out.second);
    if (r == 0)
        out.second.Set(fn_71007fdc30(record, a, c));
    else if (r == 2)
        *hit = true;
    return out;
}
