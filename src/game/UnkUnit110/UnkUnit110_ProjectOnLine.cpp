// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkUnit110Vec2.h"
#include "types.h"

struct UnkUnit110Segment {
    UnkUnit110Vec2 start;
    UnkUnit110Vec2 end;
};

UnkUnit110Vec2 fn_71001261e8(const UnkUnit110Segment* seg, const UnkUnit110Vec2* p) {
    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 lenSq = dx * dx + dy * dy;
    f32 t = (dx * (p->x - seg->start.x) + dy * (p->y - seg->start.y)) / lenSq;
    return UnkUnit110Vec2(seg->start.x + dx * t, seg->start.y + dy * t);
}
