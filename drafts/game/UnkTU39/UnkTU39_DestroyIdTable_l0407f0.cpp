// Unit 39 of tools/tu_map.py (no reliable name): the destructor of the game's table of 1198 string ids
// (UnkGameManagerIdTable, built by fn_7100031894), which releases them last to first.
#include <utility>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkTable_fn_71000407f0;

struct UnkIdTableHead_l0407f0 {
    u32 field_0x0;
};

template <size_t Slot>
struct UnkIdTableSlot_l0407f0 {
    CStrId id;
};

// One base per slot: the original has the release of each id written out, not a loop over an array.
template <class Tag, class Slots>
struct UnkIdTable_l0407f0;

template <class Tag, size_t... Slot>
struct UnkIdTable_l0407f0<Tag, std::index_sequence<Slot...>> : UnkIdTableHead_l0407f0, UnkIdTableSlot_l0407f0<Slot>... {
    ~UnkIdTable_l0407f0() {}
};

template struct UnkIdTable_l0407f0<UnkTable_fn_71000407f0, std::make_index_sequence<1198>>;
static_assert(sizeof(UnkIdTable_l0407f0<UnkTable_fn_71000407f0, std::make_index_sequence<1198>>) == 0x2578, "");

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
