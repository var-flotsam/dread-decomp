// build-flags: debug-info
// libc++ std::sort helpers instantiated for a list of counted resource references (through its own iterator
// class), sorted by the u32 at +0x60 in descending order. The comparator takes its arguments by value, so every
// comparison copies (and releases) both references. The comparator has internal linkage, so every instantiation is
// internal and std::__sort inlines __insertion_sort_3 as the game's copy does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "../../game_s7/UnkIter.h"
#include "game/UnkAssetRef_117d4d0.h"
#include "types.h"

using Ref = UnkAssetRef_117d4d0;
using I = UnkIter<Ref>;

namespace {
// File-local, so that the helpers are as well.
struct UnkSortCmp_l17d4d0 : UnkSortCmp {};
}  // namespace

using C = UnkSortCmp_l17d4d0;
template void std::__sort<C, I>(I, I, C);
template unsigned std::__sort3<C, I>(I, I, I, C);
template unsigned std::__sort4<C, I>(I, I, I, I, C);
template unsigned std::__sort5<C, I>(I, I, I, I, I, C);
template bool std::__insertion_sort_incomplete<C, I>(I, I, C);

// extern "C", so the names stay plain.
extern "C" {
unsigned fn_710117d4d0(Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort3IN12_GLOBAL__N_118UnkSortCmp_l17d4d0E7UnkIterI19UnkAssetRef_117d4d0EEEjT0_S6_S6_T_")));
unsigned fn_710117dbf0(Ref*, Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort4IN12_GLOBAL__N_118UnkSortCmp_l17d4d0E7UnkIterI19UnkAssetRef_117d4d0EEEjT0_S6_S6_S6_T_")));
unsigned fn_710117e030(Ref*, Ref*, Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort5IN12_GLOBAL__N_118UnkSortCmp_l17d4d0E7UnkIterI19UnkAssetRef_117d4d0EEEjT0_S6_S6_S6_S6_T_")));
bool fn_710117e5b0(Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIN12_GLOBAL__N_118UnkSortCmp_l17d4d0E7UnkIterI19UnkAssetRef_117d4d0EEEbT0_S6_T_")));
}
void fn_710117c430(Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__16__sortIN12_GLOBAL__N_118UnkSortCmp_l17d4d0E7UnkIterI19UnkAssetRef_117d4d0EEEvT0_S6_T_")));
