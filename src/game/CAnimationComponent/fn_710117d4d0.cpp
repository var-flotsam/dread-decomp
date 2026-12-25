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

template void libcxx_adapted::__sort<UnkSortCmp, Ref*>(Ref*, Ref*, UnkSortCmp);
template unsigned std::__sort3<UnkSortCmp, Ref*>(Ref*, Ref*, Ref*, UnkSortCmp);
template unsigned std::__sort4<UnkSortCmp, Ref*>(Ref*, Ref*, Ref*, Ref*, UnkSortCmp);
template unsigned std::__sort5<UnkSortCmp, Ref*>(Ref*, Ref*, Ref*, Ref*, Ref*, UnkSortCmp);
template bool std::__insertion_sort_incomplete<UnkSortCmp, Ref*>(Ref*, Ref*, UnkSortCmp);

unsigned fn_710117d4d0(Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort3I10UnkSortCmpP19UnkAssetRef_117d4d0EEjT0_S4_S4_T_")));
unsigned fn_710117dbf0(Ref*, Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort4I10UnkSortCmpP19UnkAssetRef_117d4d0EEjT0_S4_S4_S4_T_")));
unsigned fn_710117e030(Ref*, Ref*, Ref*, Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__17__sort5I10UnkSortCmpP19UnkAssetRef_117d4d0EEjT0_S4_S4_S4_S4_T_")));
// NON_MATCHING(minor): passes the known-null handle in a register (mov x0, x21) where ours folds it
// to xzr; same behaviour.
bool fn_710117e5b0(Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteI10UnkSortCmpP19UnkAssetRef_117d4d0EEbT0_S4_T_")));
// NON_MATCHING(minor): same algorithm and operations, but the original lays the blocks out in
// another order (partition loops and handle releases) and duplicates a few (17 more instructions);
// same behaviour.
void fn_710117c430(Ref*, Ref*, UnkSortCmp)
    __attribute__((alias("_ZN14libcxx_adapted6__sortI10UnkSortCmpP19UnkAssetRef_117d4d0EEvT0_S4_T_")));
