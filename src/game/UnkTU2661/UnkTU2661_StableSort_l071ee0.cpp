// Unit 2661 (CCutscene): libc++'s std::stable_sort helpers instantiated for a list of tree nodes (through
// the game's own iterator class), deepest subtree first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "../../game_s7/UnkIter.h"
#include "types.h"

struct UnkObj_7101072a80;
u32 ComputeSubtreeDepth(UnkObj_7101072a80* obj);

namespace {

// Deeper subtrees sort first.
struct UnkDepthOrder_l071ee0 {
    bool operator()(UnkObj_7101072a80* a, UnkObj_7101072a80* b) const {
        return ComputeSubtreeDepth(a) > ComputeSubtreeDepth(b);
    }
};

}  // namespace

using P = UnkIter<UnkObj_7101072a80*>;

// Not in the game: a direct call, so that the internal instantiations are emitted (the game's caller is
// fn_7101065450 in CCutscene.cpp).
void unk_anchor_7101071bc0(P first, P last) {
    std::stable_sort(first, last, UnkDepthOrder_l071ee0());
}

// The instantiations are internal, so their names are set in assembly.
asm(".globl fn_7101071bc0\n.set fn_7101071bc0, _ZNSt3__113__stable_sortIRN12_GLOBAL__N_121UnkDepthOrder_l071ee0E7UnkIterIP17UnkObj_7101072a80EEEvT0_S8_T_NS_15iterator_traitsIS8_E15difference_typeEPNSB_10value_typeEl");
asm(".globl fn_7101071ee0\n.set fn_7101071ee0, _ZNSt3__118__stable_sort_moveIRN12_GLOBAL__N_121UnkDepthOrder_l071ee0E7UnkIterIP17UnkObj_7101072a80EEEvT0_S8_T_NS_15iterator_traitsIS8_E15difference_typeEPNSB_10value_typeE");
asm(".globl fn_71010721f0\n.set fn_71010721f0, _ZNSt3__115__inplace_mergeIRN12_GLOBAL__N_121UnkDepthOrder_l071ee0E7UnkIterIP17UnkObj_7101072a80EEEvT0_S8_S8_T_NS_15iterator_traitsIS8_E15difference_typeESC_PNSB_10value_typeEl");
