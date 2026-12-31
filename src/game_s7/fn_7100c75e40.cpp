// Unit 2177: libc++ std::sort helpers instantiated for the search's nodes: by the value at 0xc, and on equal
// values nearest first by the squared 2D distance from the comparator's point. The comparison itself has
// external linkage; the comparator is local to the file, so the helpers are too.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/math/CVector.h"
#include "game/UnkTU2177.h"
#include "types.h"

struct UnkCmp_7100c75e40 {
    base::math::CVector2D center;

    f32 DistSq(const UnkNode_lc75684& e) const {
        return (e.pos.x - center.x) * (e.pos.x - center.x) + (e.pos.y - center.y) * (e.pos.y - center.y);
    }
    bool operator()(const UnkNode_lc75684& a, const UnkNode_lc75684& b) const {
        if (a.layer == b.layer)
            return DistSq(a) < DistSq(b);
        return a.layer < b.layer;
    }
};

namespace {
struct UnkOrder_7100c75e40 : UnkCmp_7100c75e40 {};
}  // namespace

using E = UnkNode_lc75684;
using C = UnkOrder_7100c75e40;
template void std::__sort<C&, E*>(E*, E*, C&);
template unsigned std::__sort3<C&, E*>(E*, E*, E*, C&);
template unsigned std::__sort4<C&, E*>(E*, E*, E*, E*, C&);
template unsigned std::__sort5<C&, E*>(E*, E*, E*, E*, E*, C&);
template void std::__insertion_sort_3<C&, E*>(E*, E*, C&);
template bool std::__insertion_sort_incomplete<C&, E*>(E*, E*, C&);

// extern "C", so the names stay plain.
extern "C" {
void fn_7100c75e40()
    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_119UnkOrder_7100c75e40EP15UnkNode_lc75684EEvT0_S6_T_")));
void fn_7100c76750()
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_119UnkOrder_7100c75e40EP15UnkNode_lc75684EEjT0_S6_S6_T_")));
void fn_7100c76b20()
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_119UnkOrder_7100c75e40EP15UnkNode_lc75684EEjT0_S6_S6_S6_T_")));
void fn_7100c76e10()
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_119UnkOrder_7100c75e40EP15UnkNode_lc75684EEjT0_S6_S6_S6_S6_T_")));
void fn_7100c771e0()
    __attribute__((alias("_ZNSt3__118__insertion_sort_3IRN12_GLOBAL__N_119UnkOrder_7100c75e40EP15UnkNode_lc75684EEvT0_S6_T_")));
void fn_7100c77460()
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_119UnkOrder_7100c75e40EP15UnkNode_lc75684EEbT0_S6_T_")));
}
