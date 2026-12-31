// Unit 399 (tools/tu_map.py): finds the entry of a registry's pointer array (+0xa0, count +0xa8) whose
// name (the first word of what fn_71002dba48 returns for it) is `key`; null when none is. Names and
// layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "game/UnkTU399.h"
#include "game/animtree/CAnimTreeElement.h"
#include "types.h"

using base::global::CStrId;

struct UnkEntryRegistry_l2d57ac {
    typedef UnkIter<UnkEntry_7100403a18*> Iter;

    u8 pad_0x0[0xa0];
    UnkEntry_7100403a18** data;  // 0xa0
    u32 count;  // 0xa8

    Iter begin() const { return Iter{data}; }
    Iter end() const { return begin() + count; }
};

// Whether an entry's name, which fn_71002dba48 hands back, is the one held.
struct HasName_l2d57ac {
    CStrId name;

    bool operator()(UnkEntry_7100403a18* entry) const {
        return reinterpret_cast<const CStrId*>(fn_71002dba48(reinterpret_cast<UnkPairOwner*>(entry)))->data ==
               name.data;
    }
};

UnkEntry_7100403a18* fn_71002d57ac(void* registry, const void* key) {
    UnkEntryRegistry_l2d57ac* self = static_cast<UnkEntryRegistry_l2d57ac*>(registry);
    UnkEntryRegistry_l2d57ac::Iter found =
        std::find_if(self->begin(), self->end(), HasName_l2d57ac{*static_cast<const CStrId*>(key)});
    if (found == self->end())
        return nullptr;
    return *found;
}
