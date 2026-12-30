// In CAIComponent's unit (unit 2702 of tools/tu_map.py): the first and the last leg of an AI path
// (its points at +0x68, 12 bytes each, the count at +0x70; +0x94 set when the path is a loop). A
// path that is not a loop has one leg fewer than points. Each builds the leg's segment
// (base/math/UnkSegment2D.h) and hands back one word of it: the first leg its first word, the last
// leg its third.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkTU2702.h"

struct UnkAIPath_010fc31c {
    u8 pad_0x0[0x68];
    UnkPolygonVertex* points;
    u32 count;  // 0x70
    u8 pad_0x74[0x20];
    u8 loop;  // 0x94, a byte flag
};

// Whether the path is open (not a loop, and not empty): computed without branching, the flag first.
static inline u32 IsOpen(const UnkAIPath_010fc31c* self, u32 n) {
    return (u32)(self->loop == 0) & (u32)(n != 0);
}

bool CAIComponent_GetPathFirstLegStartX(UnkAIPath_010fc31c* self, u32* out) {
    u32 n = self->count;
    if (n == IsOpen(self, n))
        return false;
    const UnkPolygonVertex* a = self->points;
    const UnkPolygonVertex* b = n != 1 ? a + 1 : a;
    UnkSegment2D seg(a->pos, b->pos);
    *out = *reinterpret_cast<const u32*>(&seg);
    return true;
}

bool fn_71010fc284(UnkAIPath_010fc31c* self, u32* out) {
    u32 n = self->count;
    bool is_open = self->loop == 0;
    u32 open = (n != 0) & is_open;
    if (n == open)
        return false;
    u32 legs = n - open;
    u32 value = 0;
    if (legs != 0) {
        const u32 last = legs - 1;
        const UnkPolygonVertex* points = self->points;
        UnkSegment2D seg(points[last].pos, (open ? &points[legs] : &points[0])->pos);
        value = *reinterpret_cast<const u32*>(&seg.end);
    }
    *out = value;
    return true;
}
