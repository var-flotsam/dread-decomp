// build-flags: debug-info
// Unit 107 (the kd-tree builder's boxes): fn_710010d9fc builds the tree over a range of boxes, and the libc++
// std::sort helpers it uses, instantiated for the boxes through an iterator class and sorted by the centre's
// coordinate on the comparator's axis. std::__sort is the adapted copy in lib/libcxx/sort.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "../../lib/libcxx/sort.h"
#include "UnkIter.h"
#include "base/UnkNoArg.h"
#include "base/math/Vector3.h"
#include "game/UnkBoxVector_b0236.h"
#include "game/UnkTU107.h"
#include "types.h"

namespace {

struct UnkByAxis_710010e470 {
    u32 axis;
    bool operator()(const UnkBox_b0236& a, const UnkBox_b0236& b) const {
        const u32 i = axis;
        return a.Center()[i] < b.Center()[i];
    }
};

}  // namespace

using I = UnkIter<UnkBox_b0236>;
using C = UnkByAxis_710010e470;
template void libcxx_adapted::__sort<C&, I>(I, I, C&);
template unsigned std::__sort3<C&, I>(I, I, I, C&);
template unsigned std::__sort4<C&, I>(I, I, I, I, C&);
template unsigned std::__sort5<C&, I>(I, I, I, I, I, C&);
template bool std::__insertion_sort_incomplete<C&, I>(I, I, C&);

// extern "C", so the names stay plain.
extern "C" {
void fn_710010e470()
    __attribute__((alias("_ZN14libcxx_adapted6__sortIRN12_GLOBAL__N_120UnkByAxis_710010e470E7UnkIterI12UnkBox_b0236EEEvT0_S7_T_")));
void fn_710010ed20()
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_120UnkByAxis_710010e470E7UnkIterI12UnkBox_b0236EEEjT0_S7_S7_T_")));
void fn_710010efe0()
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_120UnkByAxis_710010e470E7UnkIterI12UnkBox_b0236EEEjT0_S7_S7_S7_T_")));
void fn_710010f200()
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_120UnkByAxis_710010e470E7UnkIterI12UnkBox_b0236EEEjT0_S7_S7_S7_S7_T_")));
void fn_710010f4b0()
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_120UnkByAxis_710010e470E7UnkIterI12UnkBox_b0236EEEbT0_S7_T_")));
}

void fn_710010d68c(UnkBox_b0236* box, const I& first, const I& last);

static inline void SortByAxis(I first, I last, u32 axis) {
    C by_axis{axis};
    libcxx_adapted::__sort<C&, I>(first, last, by_axis);
}

// Builds the tree over boxes [first, last): a node with the range's bounds, then either the box itself
// (a leaf) or the two halves split on the axis with the larger spread, at the split position (or at the
// middle after a sort when that leaves one side with about a third or less). An inner node's word is the
// tree's count after its subtree is built.
void fn_710010d9fc(UnkBoxVector_b0236* tree, UnkBoxVector_b0236* boxes, u32 first, u32 last) {
    ResizeBoxVector(tree, tree->count + 1);
    u32 count = tree->count;
    UnkBox_b0236* end = &tree->data[count];
    UnkBox_b0236* node = count ? end - 1 : end;
    *node = UnkBox_b0236(UnkRect_b0236(3.4028235e38f, 3.4028235e38f, -3.4028235e38f, -3.4028235e38f));
    fn_710010d68c(node, I{boxes->data + first}, I{boxes->data + last});

    u32 n = last - first;
    if (n >= 2) {
        base::math::Vector3 split = fn_710010df80(UnkNoArg(), boxes, first, last);
        base::math::Vector3 spread = ComputeBoxCentersMeanSquaredDistanceToPoint(UnkNoArg(), boxes, first, last, &split);
        u32 axis = spread.x >= spread.y ? 0 : 1;
        f32 at = (&split.x)[axis];
        I middle = std::partition(I{boxes->data + first}, I{boxes->data + last},
                                  [axis, at](const UnkBox_b0236& box) { return box.Center()[axis] < at; });
        u32 m = (u32)(middle.p - boxes->data);
        if (m <= first + n / 3 || m >= last - 1 - n / 3) {
            SortByAxis(I{boxes->data + first}, I{boxes->data + last}, axis);
            m = first + n / 2;
        }
        fn_710010d9fc(tree, boxes, first, m);
        fn_710010d9fc(tree, boxes, m, last);
        node->field_0x10 = tree->count;
    } else {
        *node = BoxAt(boxes, first);
    }
}
