#pragma once

// Static arrays of string ids, destroyed by functions their static initialisers register with
// atexit: the elements are released last to first, each only while the pool exists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

namespace base {

// A string id whose release decrements and tests the count in two steps (UnkTwoStepStrId).
template <global::StringPool** Pool>
using UnkStaticStrId = ::UnkTwoStepStrId<Pool>;
using UnkStaticPathId = UnkStaticStrId<&g_file_path_pool>;
using UnkStaticId = UnkStaticStrId<&g_string_pool>;

template <class T, int N, T (&Array)[N]>
__attribute__((always_inline)) inline void DestroyArray() {
    for (int i = N; i-- > 0;)
        Array[i].~T();
}

}  // namespace base

// The array's destructor, fn_<addr>; GOT_ARRAY_DTOR for arrays reached through the GOT.
#define ARRAY_DTOR(addr, T, n, array)                                                          \
    extern T array[n] __attribute__((visibility("hidden")));                                   \
    void fn_##addr() { base::DestroyArray<T, n, array>(); }

#define GOT_ARRAY_DTOR(addr, T, n, array)                                                      \
    extern T array[n];                                                                         \
    void fn_##addr() { base::DestroyArray<T, n, array>(); }
