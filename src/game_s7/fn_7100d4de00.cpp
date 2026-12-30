// libc++ std::sort helpers instantiated for 0x48-byte collision hits (UnkHit_ld4d054 of fn_7100d4d054, their
// caller), sorted by the fraction at +0x38 in ascending order. The entry and its handle are local to the file: with
// std::swap internal too, Clang leaves the entry's copies out of it and inlines it at every call, as in the game.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "base/RefCounted.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkHit_ld4d054;  // the caller's name for the entry

namespace {

// A counted reference: assigned out of line (fn_71002a5d1c), copied by assigning to an empty one.
struct UnkHandle_7100d4de00 {
    base::RefCounted* ptr;

    UnkHandle_7100d4de00(const UnkHandle_7100d4de00& o) : ptr(nullptr) {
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
    UnkHandle_7100d4de00& operator=(const UnkHandle_7100d4de00& o) asm("fn_71002a5d1c");
    ~UnkHandle_7100d4de00() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkEntry_7100d4de00 {
    UnkHandle_7100d4de00 object;
    UnkHandle_7100d4de00 field_0x8;
    s32 id;
    base::math::Vector3 point;
    base::math::Vector3 field_0x20;
    base::math::Vector3 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkEntry_7100d4de00(const UnkEntry_7100d4de00& o)
        : object(o.object), field_0x8(o.field_0x8), id(o.id), point(o.point), field_0x20(o.field_0x20),
          normal(o.normal), fraction(o.fraction), flags(o.flags), field_0x40(o.field_0x40) {}
    UnkEntry_7100d4de00& operator=(const UnkEntry_7100d4de00& o) {
        if (&o == this)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        fraction = o.fraction;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkEntry_7100d4de00) == 0x48, "UnkEntry_7100d4de00 layout");

struct UnkCmp_7100d4de00 {
    bool operator()(const UnkEntry_7100d4de00& x, const UnkEntry_7100d4de00& y) const {
        return x.fraction < y.fraction;
    }
};

}  // namespace

// Not in the game (its caller is fn_7100d4d054): a direct call, so that the internal
// instantiations are emitted and their unused comparator arguments dropped, as in the game.
void unk_anchor_7100d4de00(UnkHit_ld4d054* first, UnkHit_ld4d054* last) {
    std::sort(reinterpret_cast<UnkEntry_7100d4de00*>(first), reinterpret_cast<UnkEntry_7100d4de00*>(last),
              UnkCmp_7100d4de00());
}

// The instantiations are internal, as in the game, so their unused comparator arguments are
// dropped; an alias would take their addresses and keep the arguments, so the names are set in
// assembly instead. The declarations below only carry the annotations (on two lines, so that
// tools/check.py reads them as definitions).
asm(".globl fn_7100d4de00\n.set fn_7100d4de00, _ZNSt3__16__sortIRN12_GLOBAL__N_117UnkCmp_7100d4de00EPNS1_19UnkEntry_7100d4de00EEEvT0_S6_T_");
asm(".globl fn_7100d4f130\n.set fn_7100d4f130, _ZNSt3__17__sort3IRN12_GLOBAL__N_117UnkCmp_7100d4de00EPNS1_19UnkEntry_7100d4de00EEEjT0_S6_S6_T_");
asm(".globl fn_7100d4fc80\n.set fn_7100d4fc80, _ZNSt3__17__sort4IRN12_GLOBAL__N_117UnkCmp_7100d4de00EPNS1_19UnkEntry_7100d4de00EEEjT0_S6_S6_S6_T_");
asm(".globl fn_7100d503a0\n.set fn_7100d503a0, _ZNSt3__17__sort5IRN12_GLOBAL__N_117UnkCmp_7100d4de00EPNS1_19UnkEntry_7100d4de00EEEjT0_S6_S6_S6_S6_T_");
asm(".globl fn_7100d50d00\n.set fn_7100d50d00, _ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_117UnkCmp_7100d4de00EPNS1_19UnkEntry_7100d4de00EEEbT0_S6_T_");
extern "C" {
void fn_7100d4de00(UnkHit_ld4d054* first, UnkHit_ld4d054* last)
    ;
void fn_7100d4f130()
    ;
void fn_7100d4fc80()
    ;
void fn_7100d503a0()
    ;
}
