// libc++ std::sort helpers instantiated for 0x48-byte entries holding two handles and 13 words, sorted by
// direction from a point: an entry whose direction (from the comparator's position) lies further along the
// comparator's axis comes later, and entries within 1e-5 of each other come nearest first. The comparator
// is out of line (fn_71003cd4fc). The entry and its handle are local to the file: with std::swap internal
// too, Clang leaves the entry's copies out of it and inlines it at every call, as in the game.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cmath>
#include "base/RefCounted.h"
#include "base/math/CVectorOps.h"
#include "types.h"

namespace {

// A handle: assigned out of line (fn_71002a5d1c), copied by assigning to an empty one.
struct UnkHandle_71003cd6e0 {
    base::RefCounted* ptr;

    UnkHandle_71003cd6e0(const UnkHandle_71003cd6e0& o) {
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
    UnkHandle_71003cd6e0& operator=(const UnkHandle_71003cd6e0& o) asm("fn_71002a5d1c");
    ~UnkHandle_71003cd6e0() {
        base::RefCounted* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

using base::math::CVector3D;

struct UnkEntry_71003cd6e0 {
    UnkHandle_71003cd6e0 a;
    UnkHandle_71003cd6e0 b;
    u32 field_0x10;
    CVector3D pos;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

#define UNK_COPY_71003cd6e0(o)                                                                     \
    field_0x10 = o.field_0x10;                                                                     \
    pos.x = o.pos.x;                                                                               \
    pos.y = o.pos.y;                                                                               \
    pos.z = o.pos.z;                                                                               \
    field_0x20 = o.field_0x20;                                                                     \
    field_0x24 = o.field_0x24;                                                                     \
    field_0x28 = o.field_0x28;                                                                     \
    field_0x2c = o.field_0x2c;                                                                     \
    field_0x30 = o.field_0x30;                                                                     \
    field_0x34 = o.field_0x34;                                                                     \
    field_0x38 = o.field_0x38;                                                                     \
    field_0x3c = o.field_0x3c;                                                                     \
    field_0x40 = o.field_0x40;

    UnkEntry_71003cd6e0(const UnkEntry_71003cd6e0& o) : a(o.a), b(o.b) { UNK_COPY_71003cd6e0(o) }
    UnkEntry_71003cd6e0& operator=(const UnkEntry_71003cd6e0& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
            UNK_COPY_71003cd6e0(o)
        }
        return *this;
    }
#undef UNK_COPY_71003cd6e0
};

struct UnkCmp_71003cd6e0 {
    CVector3D pos;
    CVector3D dir;

    // Returns a word, not a bool: the callers test all of w0 (cbz), not bit 0.
    s32 operator()(const UnkEntry_71003cd6e0& a, const UnkEntry_71003cd6e0& b) const;

    // Cosine of the angle between the axis and the direction to the entry.
    f32 Along(const UnkEntry_71003cd6e0& e) const {
        return Dot(dir, Normalized(e.pos - pos));
    }
    f32 DistSq(const UnkEntry_71003cd6e0& e) const {
        return DistanceSq(e.pos, pos);
    }
};

s32 UnkCmp_71003cd6e0::operator()(const UnkEntry_71003cd6e0& a, const UnkEntry_71003cd6e0& b) const {
    f32 along_a = Along(a);
    f32 along_b = Along(b);
    f32 lo = along_a - 1e-05f;
    f32 hi = along_a + 1e-05f;
    // Both bounds are computed before either test (a short-circuit && sinks the lower one).
    if ((hi >= along_b) & (lo <= along_b))
        return DistSq(a) < DistSq(b);
    return along_a < along_b;
}

}  // namespace

using E = UnkEntry_71003cd6e0;
using C = UnkCmp_71003cd6e0;
template void std::__sort<C&, E*>(E*, E*, C&);
template unsigned std::__sort3<C&, E*>(E*, E*, E*, C&);
template unsigned std::__sort4<C&, E*>(E*, E*, E*, E*, C&);
template unsigned std::__sort5<C&, E*>(E*, E*, E*, E*, E*, C&);
template bool std::__insertion_sort_incomplete<C&, E*>(E*, E*, C&);
template void std::__insertion_sort_3<C&, E*>(E*, E*, C&);

extern "C" {
void fn_71003cd6e0(E*, E*, C&)
    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_117UnkCmp_71003cd6e0EPNS1_19UnkEntry_71003cd6e0EEEvT0_S6_T_")));
unsigned fn_71003ce800(E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_117UnkCmp_71003cd6e0EPNS1_19UnkEntry_71003cd6e0EEEjT0_S6_S6_T_")));
unsigned fn_71003cf320(E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_117UnkCmp_71003cd6e0EPNS1_19UnkEntry_71003cd6e0EEEjT0_S6_S6_S6_T_")));
unsigned fn_71003cfa30(E*, E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_117UnkCmp_71003cd6e0EPNS1_19UnkEntry_71003cd6e0EEEjT0_S6_S6_S6_S6_T_")));
void fn_71003d0390(E*, E*, C&)
    __attribute__((alias("_ZNSt3__118__insertion_sort_3IRN12_GLOBAL__N_117UnkCmp_71003cd6e0EPNS1_19UnkEntry_71003cd6e0EEEvT0_S6_T_")));
bool fn_71003d0670(E*, E*, C&)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_117UnkCmp_71003cd6e0EPNS1_19UnkEntry_71003cd6e0EEEbT0_S6_T_")));
s32 fn_71003cd4fc(const UnkCmp_71003cd6e0*, const E&, const E&)
    __attribute__((alias("_ZNK12_GLOBAL__N_117UnkCmp_71003cd6e0clERKNS_19UnkEntry_71003cd6e0ES3_")));
}
