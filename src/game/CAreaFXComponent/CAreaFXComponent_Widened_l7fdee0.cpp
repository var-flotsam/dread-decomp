// CAreaFXComponent unit (tools/tu_map.py unit 1263): fn_71007fdee0, the pair of points for two targets
// against a rectangle record widened by a small margin (fn_71007fdd80, else fn_71007fdc30 for each).
// Names and layouts are placeholders.
#include "game/CAreaFXComponent.h"
#include "game/UnkAreaFXPoint_ovb0081.h"
#include "game/UnkAreaFXResult_A5_b66.h"
#include "types.h"

struct UnkAreaFXPointPair_l7fdee0 {
    UnkAreaFXPoint_ovb0081 first;
    UnkAreaFXPoint_ovb0081 second;
};

s32 fn_71007fdd80(UnkAreaFXRecord_A5_b66 record, void* target, UnkAreaFXPoint_ovb0081* out);

UnkAreaFXPointPair_l7fdee0 fn_71007fdee0(const UnkAreaFXRecord_A5_b66& rect, void* a, void* b, void* c) {
    UnkAreaFXRecord_A5_b66 grown(rect);
    UnkAreaFXPointPair_l7fdee0 out;
    f32 y = rect.field_0x4;
    f32 w = rect.field_0xc;
    f32 x = rect.field_0x0;
    grown.field_0x8 = rect.field_0x8 + 0.001f;
    grown.field_0xc = 90.001f + w;
    grown.field_0x0 = x + -0.001f;
    grown.field_0x4 = -0.001f + y;
    if (fn_71007fdd80(grown, b, &out.first) == 0)
        out.first.Set(fn_71007fdc30(grown, a, b));
    if (fn_71007fdd80(grown, c, &out.second) == 0)
        out.second.Set(fn_71007fdc30(grown, a, c));
    return out;
}
