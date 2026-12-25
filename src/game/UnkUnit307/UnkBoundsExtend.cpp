// From unit 307 of tools/tu_map.py (0x7100215dac-0x710021685c, no reflected class): grows a box
// (three min/max ranges at +0x8) to contain a point. A range whose minimum is not at most its maximum is
// empty and becomes the point. Called by fn_7100212040 (src/game_s1/fn_7100212040.cpp), which
// passes its own second argument through.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRange.h"
#include "game/UnkTU307.h"
#include "types.h"

struct UnkBox_215f60 {
    u8 pad_0x0[0x8];
    UnkRange x;
    UnkRange y;
    UnkRange z;
};

struct UnkPoint3 {
    f32 x, y, z;
};

static inline void ExtendRange(UnkRange& r, f32 v) {
    if (!(r.min <= r.max)) {
        r.min = v;
        r.max = v;
    } else if (r.min > v) {
        r.min = v;
    } else if (r.max < v) {
        r.max = v;
    }
}

void ExtendBoundingBoxToContainPoint(UnkBox_215f60* self, const UnkPoint3& point) {
    ExtendRange(self->x, point.x);
    ExtendRange(self->y, point.y);
    ExtendRange(self->z, point.z);
}
