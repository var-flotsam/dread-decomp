// libc++ std::sort helpers instantiated for a list of counted handles (through its own iterator
// class), sorted by the squared distance from a target point to the position of each handle's
// component's actor, nearest first. The handle converts to its component, which is what the comparator
// takes. It is assigned out of line (fn_71003384e0). The handle and the comparator have internal
// linkage, so every instantiation is internal and std::__sort inlines __insertion_sort_3 as the game's
// copy does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "../../game_s7/UnkIter.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::math::Vector3;

struct UnkActor_7100336ca0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkComponent_7100336ca0 {
    u8 pad_0x0[0x18];
    UnkActor_7100336ca0* actor;  // 0x18
};

struct UnkRefCounted_7100336ca0 : UnkRefObject {
    UnkComponent_7100336ca0* component;  // 0x10
};

namespace {

// A counted handle of a component: assigned out of line, copied by assigning to an empty one.
struct UnkHandle_7100336ca0 {
    UnkRefCounted_7100336ca0* ptr;

    UnkHandle_7100336ca0(const UnkHandle_7100336ca0& o) {
        ptr = nullptr;
        UnkRefCounted_7100336ca0* p = o.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (UnkRefCounted_7100336ca0* old = ptr) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            ptr = p;
        }
    }
    UnkHandle_7100336ca0& operator=(const UnkHandle_7100336ca0& o) asm("fn_71003384e0");
    ~UnkHandle_7100336ca0() {
        UnkRefCounted_7100336ca0* old = ptr;
        if (old && --old->ref_count == 0)
            old->vf_0x10();
    }

    operator const UnkComponent_7100336ca0*() const { return ptr->component; }
};

// Orders components by the distance of their actors from a point.
struct UnkNearer_7100336ca0 {
    const Vector3* target;

    bool operator()(const UnkComponent_7100336ca0* a, const UnkComponent_7100336ca0* b) const {
        return DistanceSq(*target, a->actor->xform.GetTranslation()) <
               DistanceSq(*target, b->actor->xform.GetTranslation());
    }
};

}  // namespace

using H = UnkIter<UnkHandle_7100336ca0>;
using C = UnkNearer_7100336ca0;
template void std::__sort<C&, H>(H, H, C&);
template unsigned std::__sort3<C&, H>(H, H, H, C&);
template unsigned std::__sort4<C&, H>(H, H, H, H, C&);
template unsigned std::__sort5<C&, H>(H, H, H, H, H, C&);
template bool std::__insertion_sort_incomplete<C&, H>(H, H, C&);

// extern "C", so the names stay plain.
extern "C" {
void fn_7100336ca0()
    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_120UnkNearer_7100336ca0E7UnkIterINS1_20UnkHandle_7100336ca0EEEEvT0_S7_T_")));
void fn_71003376b0()
    __attribute__((alias("_ZNSt3__17__sort3IRN12_GLOBAL__N_120UnkNearer_7100336ca0E7UnkIterINS1_20UnkHandle_7100336ca0EEEEjT0_S7_S7_T_")));
void fn_7100337a80()
    __attribute__((alias("_ZNSt3__17__sort4IRN12_GLOBAL__N_120UnkNearer_7100336ca0E7UnkIterINS1_20UnkHandle_7100336ca0EEEEjT0_S7_S7_S7_T_")));
void fn_7100337d80()
    __attribute__((alias("_ZNSt3__17__sort5IRN12_GLOBAL__N_120UnkNearer_7100336ca0E7UnkIterINS1_20UnkHandle_7100336ca0EEEEjT0_S7_S7_S7_S7_T_")));
void fn_7100338170()
    __attribute__((alias("_ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_120UnkNearer_7100336ca0E7UnkIterINS1_20UnkHandle_7100336ca0EEEEbT0_S7_T_")));
}
