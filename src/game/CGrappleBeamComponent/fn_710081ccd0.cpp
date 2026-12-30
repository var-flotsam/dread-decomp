// libc++ std::sort helpers instantiated for 0x48-byte entries holding two handles and 13 words, sorted
// nearest first by distance from the comparator's point, with each entry's position taken at z = 0. Entries
// within 0.1 (squared distance) of each other put one whose object matches the comparator's mask first. The
// caller is fn_710081c834. The entry and its handle are local to the file: with std::swap internal too,
// Clang leaves the entry's copies out of it and inlines it at every call, as in the game.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "base/math/CVectorOps.h"
#include "game/UnkObj_710081ccd0.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

namespace {

// A handle: assigned out of line (fn_71002a5d1c), copied by assigning to an empty one.
struct UnkHandle_710081ccd0 {
    WeakHandle* ptr;

    UnkHandle_710081ccd0(const UnkHandle_710081ccd0& o) {
        ptr = nullptr;
        WeakHandle* p = o.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (WeakHandle* old = ptr) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            ptr = p;
        }
    }
    UnkHandle_710081ccd0& operator=(const UnkHandle_710081ccd0& o) asm("fn_71002a5d1c");
    ~UnkHandle_710081ccd0() {
        WeakHandle* old = ptr;
        if (old && --old->ref_count == 0)
            old->vf_0x10();
    }
};

struct UnkEntry_710081ccd0 {
    UnkHandle_710081ccd0 a;
    UnkHandle_710081ccd0 b;
    u32 field_0x10;
    f32 x;
    f32 y;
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

#define UNK_COPY_710081ccd0(o)                                                                     \
    field_0x10 = o.field_0x10;                                                                     \
    x = o.x;                                                                     \
    y = o.y;                                                                                       \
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

    UnkEntry_710081ccd0(const UnkEntry_710081ccd0& o) : a(o.a), b(o.b) { UNK_COPY_710081ccd0(o) }
    UnkEntry_710081ccd0& operator=(const UnkEntry_710081ccd0& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
            UNK_COPY_710081ccd0(o)
        }
        return *this;
    }
#undef UNK_COPY_710081ccd0
};

struct UnkMask_710081ccd0 {
    s32 count;
    u32 words[4];  // the caller copies count words
};

static inline bool Near_710081ccd0(const f32& x, const f32& y) {
    return x - 0.1f <= y && x + 0.1f >= y;
}

using base::math::CVector3D;

struct UnkCmp_710081ccd0 {
    CVector3D pos;
    UnkMask_710081ccd0 mask;

    bool Has(const UnkEntry_710081ccd0& e) const {
        return (reinterpret_cast<UnkObj_710081ccd0*>(e.a.ptr->target)->vf_0x58() & mask.words[0]) != 0;
    }
    bool operator()(const UnkEntry_710081ccd0& a, const UnkEntry_710081ccd0& b) const {
        CVector3D pb = {b.x, b.y, 0.0f};
        f32 db = DistanceSq(pos, pb);
        CVector3D pa = {a.x, a.y, 0.0f};
        f32 da = DistanceSq(pos, pa);
        f32 dab = DistanceSq(pb, pa);
        if (Near_710081ccd0(dab, 0.0f)) {
            bool ha = Has(a);
            bool hb = Has(b);
            if (ha && !hb)
                return true;
            if (!ha && hb)
                return false;
        }
        return da < db;
    }
};

}  // namespace

using E = UnkEntry_710081ccd0;
using C = UnkCmp_710081ccd0;
template void std::__sort<C&, E*>(E*, E*, C&);
template unsigned std::__sort3<C&, E*>(E*, E*, E*, C&);
template unsigned std::__sort4<C&, E*>(E*, E*, E*, E*, C&);
template unsigned std::__sort5<C&, E*>(E*, E*, E*, E*, E*, C&);
template bool std::__insertion_sort_incomplete<C&, E*>(E*, E*, C&);
template void std::__insertion_sort_3<C&, E*>(E*, E*, C&);

extern "C" {
// NON_MATCHING(minor): in the first comparison and in one loop the y of an entry is loaded before its x.
void fn_710081ccd0(E*, E*, C&)
    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_117UnkCmp_710081ccd0EPNS1_19UnkEntry_710081ccd0EEEvT0_S6_T_")));
unsigned fn_710081e620(E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_117UnkCmp_710081ccd0EPNS1_19UnkEntry_710081ccd0EEEjT0_S6_S6_T_")));
unsigned fn_710081f4f0(E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_117UnkCmp_710081ccd0EPNS1_19UnkEntry_710081ccd0EEEjT0_S6_S6_S6_T_")));
unsigned fn_710081fec0(E*, E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_117UnkCmp_710081ccd0EPNS1_19UnkEntry_710081ccd0EEEjT0_S6_S6_S6_S6_T_")));
void fn_7100820bc0(E*, E*, C&)
    __attribute__((alias("_ZNSt3__118__insertion_sort_3IRN12_GLOBAL__N_117UnkCmp_710081ccd0EPNS1_19UnkEntry_710081ccd0EEEvT0_S6_T_")));
bool fn_7100821080(E*, E*, C&)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_117UnkCmp_710081ccd0EPNS1_19UnkEntry_710081ccd0EEEbT0_S6_T_")));
}
