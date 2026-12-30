// Runs the game's own code for how much of a magnet edge Samus can hold (docs/systems/spider-magnet.md,
// "Reach along an edge") on a PC, with no game files, and fails when a number in that table is no longer what
// the code gives. The command is in that page, "Check".
#include <math.h>
#include <new>
#include <stdio.h>

#include "base/UnkNoArg.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"

using base::math::CVector2D;

struct UnkStruct_0x48;
typedef UnkSegment2D Fit(UnkNoArg, const UnkSegment2D* seg, const UnkStruct_0x48* polygon, u32 index,
                         const CVector2D* dir);
Fit fn_71009a79dc;  // a wall
Fit fn_71009a7fdc;  // a flat ceiling
Fit fn_71009a8378;  // a 45 degree ceiling

// The two things the sources above take from elsewhere: the segment's constructor (generated in src/lifted/),
// and the direction "up", as the original has it at this address.
UnkSegment2D::UnkSegment2D(const CVector2D& s, const CVector2D& e) : start(s), end(e), field_0x10(-1.0f) {}
extern CVector2D g_unk_710164b3c0;
CVector2D g_unk_710164b3c0 = {0.0f, 1.0f};

static int failures;

// Fits the middle one of three edges, given as four points with the solid on the right of the way they run, and
// compares how far the hold starts from the edge's start and stops from its end, both along the edge.
static void Check(const char* what, Fit* fit, const CVector2D (&points)[4], float at_start, float at_end) {
    UnkPolygonVertex vertices[4] = {};
    for (int i = 0; i < 4; ++i)
        vertices[i].pos = points[i];
    UnkPolygon2D polygon = {};
    polygon.vertices = vertices;
    polygon.count = 4;
    UnkSegment2D edge(points[1], points[2]);
    const float length = hypotf(edge.end.x - edge.start.x, edge.end.y - edge.start.y);
    const CVector2D dir = {(edge.end.x - edge.start.x) / length, (edge.end.y - edge.start.y) / length};
    const UnkSegment2D hold = fit(UnkNoArg(), &edge, reinterpret_cast<const UnkStruct_0x48*>(&polygon), 1, &dir);
    const float start = (hold.start.x - edge.start.x) * dir.x + (hold.start.y - edge.start.y) * dir.y;
    const float end = (edge.end.x - hold.end.x) * dir.x + (edge.end.y - hold.end.y) * dir.y;
    const bool ok = fabsf(start - at_start) < 0.01f && fabsf(end - at_end) < 0.01f;
    failures += !ok;
    printf("%-4s %-46s %6.1f %6.1f\n", ok ? "ok" : "FAIL", what, start, end);
}

int main() {
    // Left side of a solid: the edge runs up, so its start is the wall's bottom and its end the top.
    Check("wall: floor above, ceiling below", fn_71009a79dc, {{400, 0}, {0, 0}, {0, 400}, {400, 400}}, 36.5f, 63.5f);
    Check("wall: flat ceiling at the top", fn_71009a79dc, {{400, 0}, {0, 0}, {0, 400}, {-400, 400}}, 36.5f, 100.0f);
    Check("wall: 45 degree ceiling at the top", fn_71009a79dc, {{400, 0}, {0, 0}, {0, 400}, {-300, 700}}, 36.5f, 58.0f);
    // Right side of a solid: the edge runs down, so its start is the wall's top.
    Check("wall, right side: flat ceiling at the top", fn_71009a79dc, {{800, 400}, {400, 400}, {400, 0}, {0, 0}},
          100.0f, 36.5f);
    // A ceiling runs to the left.
    Check("ceiling between two walls", fn_71009a7fdc, {{400, 0}, {400, 400}, {0, 400}, {0, 0}}, 42.0f, 42.0f);
    Check("ceiling of 100 between two walls", fn_71009a7fdc, {{100, 0}, {100, 400}, {0, 400}, {0, 0}}, 42.0f, 42.0f);
    Check("ceiling of 100 between two ceilings", fn_71009a7fdc, {{300, 400}, {100, 400}, {0, 400}, {-300, 400}},
          50.0f, 50.0f);
    Check("45 degree ceiling", fn_71009a8378, {{700, 400}, {300, 400}, {0, 100}, {0, 0}}, 42.0f * sqrtf(2.0f),
          42.0f * sqrtf(2.0f));
    return failures != 0;
}
