// libc++ std::sort helpers instantiated for a container of object pointers (through its own
// iterator class), sorted by squared distance from a point (nearest first). The positions come
// from fn_7100745e24. std::__sort is the adapted copy in lib/libcxx/sort.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "../../../lib/libcxx/sort.h"
#include "../../game_s7/UnkIter.h"
#include "game/CBillboardComponent.h"
#include "types.h"

using P = UnkObj_710072a110*;
using I = UnkIter<P>;
using C = UnkNearer_710072a110;
template void libcxx_adapted::__sort<C&, I>(I, I, C&);
template unsigned std::__sort3<C&, I>(I, I, I, C&);
template unsigned std::__sort4<C&, I>(I, I, I, I, C&);
template unsigned std::__sort5<C&, I>(I, I, I, I, I, C&);
template bool std::__insertion_sort_incomplete<C&, I>(I, I, C&);

void fn_710072a110(I, I, C&)
    __attribute__((alias("_ZN14libcxx_adapted6__sortIR20UnkNearer_710072a1107UnkIterIP17UnkObj_710072a110EEEvT0_S7_T_")));
unsigned fn_710072aa60(I, I, I, C&)
    __attribute__((alias("_ZNSt3__17__sort3IR20UnkNearer_710072a1107UnkIterIP17UnkObj_710072a110EEEjT0_S7_S7_T_")));
unsigned fn_710072ad30(I, I, I, I, C&)
    __attribute__((alias("_ZNSt3__17__sort4IR20UnkNearer_710072a1107UnkIterIP17UnkObj_710072a110EEEjT0_S7_S7_S7_T_")));
unsigned fn_710072af70(I, I, I, I, I, C&)
    __attribute__((alias("_ZNSt3__17__sort5IR20UnkNearer_710072a1107UnkIterIP17UnkObj_710072a110EEEjT0_S7_S7_S7_S7_T_")));
bool fn_710072b250(I, I, C&)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIR20UnkNearer_710072a1107UnkIterIP17UnkObj_710072a110EEEbT0_S7_T_")));
