// Unit 2612 of tools/tu_map.py: the constructor of a block of nine string ids from a list of ids: every id
// starts empty, then, when the list fits, each of its ids is copied in order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <initializer_list>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkStrIds_lfadb10 {
    CStrId ids[9];

    UnkStrIds_lfadb10(std::initializer_list<CStrId> list);  // fn_7100fadb10
};
static_assert(sizeof(UnkStrIds_lfadb10) == 0x48, "nine ids");

UnkStrIds_lfadb10::UnkStrIds_lfadb10(std::initializer_list<CStrId> list) {
    if (static_cast<u32>(list.size()) <= sizeof(ids) / sizeof(ids[0])) {
        u32 index = 0;
        for (CStrId id : list)
            ids[index++] = id;
    }
}
