// Runs the game's own test of a moving point against an edge (docs/systems/colliders.md, "Check") on a PC, with no
// game files, and fails when that table is no longer what the code gives. The command is in that page.
#include <stdio.h>

#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"

bool fn_710012bcd0(const UnkSweep2D* sweep, const UnkSegment2D* edge, UnkContact2D* out);

int main() {
    // The edge, start and end; where the point starts and how it moves; whether it hits, and the normal's y if so.
    static const struct {
        const char* name;
        float edge[4], start[2], move[2];
        bool hits;
        float normal_y;
    } cases[] = {
        {"left to right, from above", {0, 0, 100, 0}, {50, 10}, {0, -20}, true, 1},
        {"left to right, from below", {0, 0, 100, 0}, {50, -10}, {0, 20}, false, 0},
        {"right to left, from above", {100, 0, 0, 0}, {50, 10}, {0, -20}, false, 0},
        {"right to left, from below", {100, 0, 0, 0}, {50, -10}, {0, 20}, true, -1},
        {"starting on the edge, into it", {0, 0, 100, 0}, {50, 0}, {0, -20}, true, 1},
        {"along the edge", {0, 0, 100, 0}, {10, 0}, {50, 0}, false, 0},
        {"stopping short of it", {0, 0, 100, 0}, {50, 10}, {0, -5}, false, 0},
        {"past its end", {0, 0, 100, 0}, {101, 10}, {0, -20}, false, 0},
    };
    int wrong = 0;
    for (const auto& c : cases) {
        UnkSegment2D edge = {};
        edge.start.x = c.edge[0];
        edge.start.y = c.edge[1];
        edge.end.x = c.edge[2];
        edge.end.y = c.edge[3];
        UnkSweep2D sweep = {};
        sweep.start.x = c.start[0];
        sweep.start.y = c.start[1];
        sweep.delta.x = c.move[0];
        sweep.delta.y = c.move[1];
        UnkContact2D contact = {};
        bool hits = fn_710012bcd0(&sweep, &edge, &contact);
        bool ok = hits == c.hits && (!hits || contact.normal_b.y == c.normal_y);
        wrong += !ok;
        printf("%s: %s: %s\n", c.name, hits ? "hit" : "no hit", ok ? "ok" : "WRONG");
    }
    return wrong != 0;
}
