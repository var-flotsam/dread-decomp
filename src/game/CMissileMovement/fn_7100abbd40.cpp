// libc++ std::sort helpers instantiated for 0x48-byte entries holding two handles and 13 words, nearest
// first: by the squared distance from the comparator's point to the entry's position with z taken as 0,
// compared through the sign of the difference. The same code as fn_7100354e10's family, instantiated again
// for other types. The entry and its handle are local to the file: with std::swap internal too, Clang
// leaves the entry's copies out of it and inlines it at every call, as in the game.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "base/RefCounted.h"
#include "base/math/CVectorOps.h"
#include "types.h"

namespace {

// A handle: assigned out of line (fn_71002a5d1c), copied by assigning to an empty one.
struct UnkHandle_7100abbd40 {
    base::RefCounted* ptr;

    UnkHandle_7100abbd40(const UnkHandle_7100abbd40& o) {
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
    UnkHandle_7100abbd40& operator=(const UnkHandle_7100abbd40& o) asm("fn_71002a5d1c");
    ~UnkHandle_7100abbd40() {
        base::RefCounted* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

struct UnkEntry_7100abbd40 {
    UnkHandle_7100abbd40 a;
    UnkHandle_7100abbd40 b;
    u32 field_0x10;
    base::math::CVector3D pos;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

#define UNK_COPY_7100abbd40(o)                                                                     \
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

    UnkEntry_7100abbd40(const UnkEntry_7100abbd40& o) : a(o.a), b(o.b) { UNK_COPY_7100abbd40(o) }
    UnkEntry_7100abbd40& operator=(const UnkEntry_7100abbd40& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
            UNK_COPY_7100abbd40(o)
        }
        return *this;
    }
#undef UNK_COPY_7100abbd40
};

static inline f32 Sign(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

struct UnkCmp_7100abbd40 {
    base::math::CVector3D pos;

    bool operator()(const UnkEntry_7100abbd40& a, const UnkEntry_7100abbd40& b) const {
        base::math::CVector3D pb = {b.pos.x, b.pos.y, 0.0f};
        f32 db = DistanceSq(pos, pb);
        base::math::CVector3D pa = {a.pos.x, a.pos.y, 0.0f};
        f32 da = DistanceSq(pos, pa);
        return (s32)Sign(db - da) > 0;
    }
};

}  // namespace

using E = UnkEntry_7100abbd40;
using C = UnkCmp_7100abbd40;
template void std::__sort<C&, E*>(E*, E*, C&);
template unsigned std::__sort3<C&, E*>(E*, E*, E*, C&);
template unsigned std::__sort4<C&, E*>(E*, E*, E*, E*, C&);
template unsigned std::__sort5<C&, E*>(E*, E*, E*, E*, E*, C&);
template bool std::__insertion_sort_incomplete<C&, E*>(E*, E*, C&);
template void std::__insertion_sort_3<C&, E*>(E*, E*, C&);

extern "C" {
void fn_7100abbd40(E*, E*, C&)
    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_117UnkCmp_7100abbd40EPNS1_19UnkEntry_7100abbd40EEEvT0_S6_T_")));
unsigned fn_7100abd0f0(E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_117UnkCmp_7100abbd40EPNS1_19UnkEntry_7100abbd40EEEjT0_S6_S6_T_")));
unsigned fn_7100abdd40(E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_117UnkCmp_7100abbd40EPNS1_19UnkEntry_7100abbd40EEEjT0_S6_S6_S6_T_")));
unsigned fn_7100abe550(E*, E*, E*, E*, E*, C&)
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_117UnkCmp_7100abbd40EPNS1_19UnkEntry_7100abbd40EEEjT0_S6_S6_S6_S6_T_")));
void fn_7100abf000(E*, E*, C&)
    __attribute__((alias("_ZNSt3__118__insertion_sort_3IRN12_GLOBAL__N_117UnkCmp_7100abbd40EPNS1_19UnkEntry_7100abbd40EEEvT0_S6_T_")));
bool fn_7100abf390(E*, E*, C&)
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_117UnkCmp_7100abbd40EPNS1_19UnkEntry_7100abbd40EEEbT0_S6_T_")));
}
