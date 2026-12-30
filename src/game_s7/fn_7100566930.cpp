// libc++ std::sort helpers instantiated for 0x48-byte entries holding two handles and 13 words, sorted by
// the float at +0x18 in ascending order. The entry and its handle are local to the file: with std::swap
// internal too, Clang leaves the entry's copies out of it and inlines it at every call, as in the game.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "base/RefCounted.h"
#include "types.h"

namespace {

// A handle: assigned out of line (fn_71002a5d1c), copied by assigning to an empty one.
struct UnkHandle_7100566930 {
    base::RefCounted* ptr;

    UnkHandle_7100566930(const UnkHandle_7100566930& o) {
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
    UnkHandle_7100566930& operator=(const UnkHandle_7100566930& o) asm("fn_71002a5d1c");
    ~UnkHandle_7100566930() {
        base::RefCounted* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

struct UnkEntry_7100566930 {
    UnkHandle_7100566930 a;
    UnkHandle_7100566930 b;
    u32 field_0x10;
    u32 field_0x14;
    union {
        f32 key;
        u32 key_bits;
    };
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

#define UNK_COPY_7100566930(o)                                                                     \
    field_0x10 = o.field_0x10;                                                                     \
    field_0x14 = o.field_0x14;                                                                     \
    key_bits = o.key_bits;                                                                         \
    field_0x1c = o.field_0x1c;                                                                     \
    field_0x20 = o.field_0x20;                                                                     \
    field_0x24 = o.field_0x24;                                                                     \
    field_0x28 = o.field_0x28;                                                                     \
    field_0x2c = o.field_0x2c;                                                                     \
    field_0x30 = o.field_0x30;                                                                     \
    field_0x34 = o.field_0x34;                                                                     \
    field_0x38 = o.field_0x38;                                                                     \
    field_0x3c = o.field_0x3c;                                                                     \
    field_0x40 = o.field_0x40;

    UnkEntry_7100566930(const UnkEntry_7100566930& o) : a(o.a), b(o.b) { UNK_COPY_7100566930(o) }
    UnkEntry_7100566930& operator=(const UnkEntry_7100566930& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
            UNK_COPY_7100566930(o)
        }
        return *this;
    }
#undef UNK_COPY_7100566930
};

struct UnkCmp_7100566930 {
    bool operator()(const UnkEntry_7100566930& x, const UnkEntry_7100566930& y) const {
        return x.key < y.key;
    }
};

}  // namespace

using E = UnkEntry_7100566930;
using C = UnkCmp_7100566930;
template void std::__sort<C&, E*>(E*, E*, C&);
template unsigned std::__sort3<C&, E*>(E*, E*, E*, C&);
template unsigned std::__sort4<C&, E*>(E*, E*, E*, E*, C&);
template unsigned std::__sort5<C&, E*>(E*, E*, E*, E*, E*, C&);
template bool std::__insertion_sort_incomplete<C&, E*>(E*, E*, C&);
template void std::__insertion_sort_3<C&, E*>(E*, E*, C&);

extern "C" {
void fn_7100566930(E*, E*, C&)
    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_117UnkCmp_7100566930EPNS1_19UnkEntry_7100566930EEEvT0_S6_T_")));
unsigned fn_71005679f0(E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_117UnkCmp_7100566930EPNS1_19UnkEntry_7100566930EEEjT0_S6_S6_T_")));
unsigned fn_7100568540(E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_117UnkCmp_7100566930EPNS1_19UnkEntry_7100566930EEEjT0_S6_S6_S6_T_")));
unsigned fn_7100568c60(E*, E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_117UnkCmp_7100566930EPNS1_19UnkEntry_7100566930EEEjT0_S6_S6_S6_S6_T_")));
void fn_71005695c0(E*, E*, C&)
    __attribute__((alias("_ZNSt3__118__insertion_sort_3IRN12_GLOBAL__N_117UnkCmp_7100566930EPNS1_19UnkEntry_7100566930EEEvT0_S6_T_")));
bool fn_7100569890(E*, E*, C&)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_117UnkCmp_7100566930EPNS1_19UnkEntry_7100566930EEEbT0_S6_T_")));
}
