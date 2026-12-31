// libc++ std::sort helpers instantiated for a container of 0x160-byte entries (through its own
// iterator class), sorted by the second string id's text with strcmp. An entry holds three
// pooled string ids and a string with 0x100 bytes of its own storage; its move assignment
// (fn_7100133054) and destructor (fn_7100133be4) are out of line. The comparator is internal,
// so the helpers take no comparator argument.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cstring>
#include "../../../game_aca57c/UnkBufferString.h"
#include "../../../game_s7/UnkIter.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

// A pooled string id that is moved by taking its string: the other is left with the pool's empty one.
struct UnkStr_7100134020 : base::global::StrIdBase {
    UnkStr_7100134020(UnkStr_7100134020&& o) : StrIdBase(o) { o.data = &g_string_pool->empty; }
};

using UnkString100_7100134020 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

struct UnkEntry_7100134020 {
    UnkStr_7100134020 field_0x0;
    UnkStr_7100134020 name;
    UnkStr_7100134020 field_0x10;
    UnkString100_7100134020 field_0x18;

    UnkEntry_7100134020(UnkEntry_7100134020&&) = default;
    UnkEntry_7100134020& operator=(UnkEntry_7100134020&& o) asm("fn_7100133054");
    ~UnkEntry_7100134020();  // fn_7100133be4
};

namespace {

struct UnkCmp_7100134020 {
    bool operator()(const UnkEntry_7100134020& a, const UnkEntry_7100134020& b) const {
        return strcmp(a.name.Text(), b.name.Text()) < 0;
    }
};

}  // namespace

using P = UnkIter<UnkEntry_7100134020>;
using C = UnkCmp_7100134020;

// Not in the game: a direct call, so that the internal instantiations are emitted and their
// unused comparator arguments dropped, as in the game.
void unk_anchor_7100134020(P first, P last) {
    std::sort(first, last, C());
}

// The instantiations are internal, so their names are set in assembly (an alias would keep the
// comparator arguments). The declarations below only carry the annotations.
asm(".globl fn_7100134020\n.set fn_7100134020, _ZNSt3__16__sortIRN12_GLOBAL__N_117UnkCmp_7100134020E7UnkIterI19UnkEntry_7100134020EEEvT0_S7_T_");
asm(".globl fn_7100134a60\n.set fn_7100134a60, _ZNSt3__17__sort3IRN12_GLOBAL__N_117UnkCmp_7100134020E7UnkIterI19UnkEntry_7100134020EEEjT0_S7_S7_T_");
asm(".globl fn_7100134eb0\n.set fn_7100134eb0, _ZNSt3__17__sort4IRN12_GLOBAL__N_117UnkCmp_7100134020E7UnkIterI19UnkEntry_7100134020EEEjT0_S7_S7_S7_T_");
asm(".globl fn_71001351b0\n.set fn_71001351b0, _ZNSt3__17__sort5IRN12_GLOBAL__N_117UnkCmp_7100134020E7UnkIterI19UnkEntry_7100134020EEEjT0_S7_S7_S7_S7_T_");
asm(".globl fn_7100135580\n.set fn_7100135580, _ZNSt3__127__insertion_sort_incompleteIRN12_GLOBAL__N_117UnkCmp_7100134020E7UnkIterI19UnkEntry_7100134020EEEbT0_S7_T_");
extern "C" {
void fn_7100134020()
    ;
void fn_7100134a60()
    ;
void fn_7100134eb0()
    ;
void fn_71001351b0()
    ;
void fn_7100135580()
    ;
}
