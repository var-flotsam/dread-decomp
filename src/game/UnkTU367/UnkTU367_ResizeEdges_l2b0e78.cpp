// Unit 367: resizes a navigation-mesh cell's edge table, constructing the new records as unset edges.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkNavEdgeRecord.h"
#include "types.h"

void fn_71002b0e78(UnkNavEdgeVector* v, u32 n) {
    v->Reserve(n);
    for (u32 i = v->count; i < n; ++i)
        new (&v->data[i]) UnkNavEdgeRecord();
    v->count = n;
}
