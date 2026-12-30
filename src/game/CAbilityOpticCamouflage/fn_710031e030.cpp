// libc++ std::sort helpers instantiated for 0x30-byte entries holding two handles and plain data, sorted by
// the float at +0x24 in ascending order. The first handle is assigned out of line by fn_710031d208, the
// second by fn_71002a5d1c; the plain members are copied as one block, as an implicit copy does. The entry
// and its handle are local to the file: with std::swap internal too, Clang leaves the entry's copies out of
// it and inlines it at every call, as in the game.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "base/RefCounted.h"
#include "types.h"

namespace {

// A handle: assigned out of line (fn_710031d208), copied by assigning to an empty one.
struct UnkHandleA_710031e030 {
    base::RefCounted* ptr;

    UnkHandleA_710031e030(const UnkHandleA_710031e030& o) {
        ptr = nullptr;
        base::RefCounted* p = o.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
    UnkHandleA_710031e030& operator=(const UnkHandleA_710031e030& o) asm("fn_710031d208");
    ~UnkHandleA_710031e030() {
        base::RefCounted* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

// The same, assigned by fn_71002a5d1c.
struct UnkHandleB_710031e030 {
    base::RefCounted* ptr;

    UnkHandleB_710031e030(const UnkHandleB_710031e030& o) {
        ptr = nullptr;
        base::RefCounted* p = o.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
    UnkHandleB_710031e030& operator=(const UnkHandleB_710031e030& o) asm("fn_71002a5d1c");
    ~UnkHandleB_710031e030() {
        base::RefCounted* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

struct UnkEntry_710031e030 {
    UnkHandleA_710031e030 a;
    UnkHandleB_710031e030 b;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
    f32 key;
    bool field_0x28;
};

struct UnkCmp_710031e030 {
    bool operator()(const UnkEntry_710031e030& x, const UnkEntry_710031e030& y) const {
        return x.key < y.key;
    }
};

}  // namespace

using E = UnkEntry_710031e030;
using C = UnkCmp_710031e030;
template void std::__sort<C&, E*>(E*, E*, C&);
template unsigned std::__sort3<C&, E*>(E*, E*, E*, C&);
template unsigned std::__sort4<C&, E*>(E*, E*, E*, E*, C&);
template unsigned std::__sort5<C&, E*>(E*, E*, E*, E*, E*, C&);
template bool std::__insertion_sort_incomplete<C&, E*>(E*, E*, C&);
template void std::__insertion_sort_3<C&, E*>(E*, E*, C&);

extern "C" {
void fn_710031e030(E*, E*, C&)
    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_117UnkCmp_710031e030EPNS1_19UnkEntry_710031e030EEEvT0_S6_T_")));
unsigned fn_710031eaa0(E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_117UnkCmp_710031e030EPNS1_19UnkEntry_710031e030EEEjT0_S6_S6_T_")));
unsigned fn_710031f110(E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_117UnkCmp_710031e030EPNS1_19UnkEntry_710031e030EEEjT0_S6_S6_S6_T_")));
unsigned fn_710031f550(E*, E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_117UnkCmp_710031e030EPNS1_19UnkEntry_710031e030EEEjT0_S6_S6_S6_S6_T_")));
void fn_710031fad0(E*, E*, C&)
    __attribute__((alias("_ZNSt3__118__insertion_sort_3IRN12_GLOBAL__N_117UnkCmp_710031e030EPNS1_19UnkEntry_710031e030EEEvT0_S6_T_")));
bool fn_710031fcd0(E*, E*, C&)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_117UnkCmp_710031e030EPNS1_19UnkEntry_710031e030EEEbT0_S6_T_")));
}
