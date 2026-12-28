// From unit 108 of tools/tu_map.py: forwards a query to fn_7100118124 and, when an output distance
// is asked for, turns the squared distance it wrote into a distance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "types.h"

bool FindNearestPolygonEdgeAndAdjacentEdgeAtVertex(void* p0, void* p1, void* p2, void* p3, void* p4, f32* outDistance, void* p6, void* p7);

// `p6` and `p7` (x6, x7) reach the query untouched in the original (tools/forwarded_args.py).
bool fn_7100118274(void* p0, void* p1, void* p2, void* p3, void* p4, f32* outDistance, void* p6, void* p7) {
    bool r = FindNearestPolygonEdgeAndAdjacentEdgeAtVertex(p0, p1, p2, p3, p4, outDistance, p6, p7);
    if (outDistance)
        *outDistance = sqrtf(*outDistance);
    return r;
}
