// Runs the game's own code that pulls a path taut (fn_7100285a58) through one opening with a corner to turn
// (docs/systems/navmesh.md, "Check") on a PC, with no game files. The command is in that page. The function takes no
// size: fn_71002853a4 draws an opening in first, so each case gives how far its ends are moved in.
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "types.h"

struct UnkObject_0x100;
struct UnkPortalList_l285a58;
void fn_7100285a58(void* self, UnkPortalList_l285a58* list);
void fn_71002b57bc(UnkObject_0x100*) {}  // builds a portal's payload; only runs when the list grows, which it doesn't here

struct Portal {
    u32 type;
    u8 pad_0x4[4];
    f32 left[2], right[2];
    u8 pad_0x18[0x100];
    f32 point[2];
    bool on_path;
    u8 pad_0x121[7];
};
static_assert(sizeof(Portal) == 0x128, "layout");
#pragma pack(push, 4)
struct List {
    u32 count;
    Portal portals[3];
};
#pragma pack(pop)

int main() {
    // From (0, 0) through an upright opening at x = 500, y from 300 to 700, to (1000, 0).
    static const struct { f32 margin; f32 turn_y; } cases[] = {{0, 300}, {50, 350}, {100, 400}, {200, 500}};
    int failed = 0;
    for (const auto& c : cases) {
        List list;
        memset(&list, 0, sizeof(list));
        list.count = 3;
        Portal* p = list.portals;
        p[2].left[0] = p[2].right[0] = 1000.0f;
        p[1].left[0] = p[1].right[0] = 500.0f;
        p[1].left[1] = 700.0f - c.margin;
        p[1].right[1] = 300.0f + c.margin;
        fn_7100285a58(nullptr, reinterpret_cast<UnkPortalList_l285a58*>(&list));
        bool ok = p[0].on_path && p[1].on_path && p[2].on_path && p[1].point[0] == 500.0f && p[1].point[1] == c.turn_y;
        failed += !ok;
        printf("ends moved in %g: turns at (%g, %g), length %.1f: %s\n", c.margin, p[1].point[0], p[1].point[1],
               2 * hypotf(p[1].point[0], p[1].point[1]), ok ? "ok" : "WRONG");
    }
    return failed != 0;
}
