// libc++ std::sort helpers instantiated for a list of counted resource references, sorted by the
// u32 at +0x60 in descending order. The comparator takes its arguments by value, so every
// comparison copies (and releases) both references. std::__sort itself (fn_710117c430) differs from
// libc++ 9.0.1, so its body is the adapted copy in lib/libcxx/sort.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "../../../lib/libcxx/sort.h"
#include "game/UnkAssetRef_117d4d0.h"
#include "types.h"

using Ref = UnkAssetRef_117d4d0;

namespace {
// File-local, so that the helpers are as well.
struct UnkSortCmp_l17d4d0 : UnkSortCmp {};
}  // namespace

template void libcxx_adapted::__sort<UnkSortCmp_l17d4d0, Ref*>(Ref*, Ref*, UnkSortCmp_l17d4d0);
template unsigned std::__sort3<UnkSortCmp_l17d4d0, Ref*>(Ref*, Ref*, Ref*, UnkSortCmp_l17d4d0);
template unsigned std::__sort4<UnkSortCmp_l17d4d0, Ref*>(Ref*, Ref*, Ref*, Ref*, UnkSortCmp_l17d4d0);
template unsigned std::__sort5<UnkSortCmp_l17d4d0, Ref*>(Ref*, Ref*, Ref*, Ref*, Ref*, UnkSortCmp_l17d4d0);
template bool std::__insertion_sort_incomplete<UnkSortCmp_l17d4d0, Ref*>(Ref*, Ref*, UnkSortCmp_l17d4d0);

// extern "C", so the names stay plain.
extern "C" {
unsigned fn_710117d4d0(Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort3IN12_GLOBAL__N_118UnkSortCmp_l17d4d0EP19UnkAssetRef_117d4d0EEjT0_S5_S5_T_")));
unsigned fn_710117dbf0(Ref*, Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort4IN12_GLOBAL__N_118UnkSortCmp_l17d4d0EP19UnkAssetRef_117d4d0EEjT0_S5_S5_S5_T_")));
unsigned fn_710117e030(Ref*, Ref*, Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort5IN12_GLOBAL__N_118UnkSortCmp_l17d4d0EP19UnkAssetRef_117d4d0EEjT0_S5_S5_S5_S5_T_")));
bool fn_710117e5b0(Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIN12_GLOBAL__N_118UnkSortCmp_l17d4d0EP19UnkAssetRef_117d4d0EEbT0_S5_T_")));
}
// NON_MATCHING(minor): same algorithm and operations, but the original lays the blocks out in
// another order (partition loops and handle releases); same behaviour.
void fn_710117c430(Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZN14libcxx_adapted6__sortIN12_GLOBAL__N_118UnkSortCmp_l17d4d0EP19UnkAssetRef_117d4d0EEvT0_S5_T_")));
