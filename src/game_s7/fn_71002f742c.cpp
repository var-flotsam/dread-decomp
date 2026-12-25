// Copies of fn_7100d94220 (src/game_aca57c/fn_7100d94220.cpp), which the binary
// repeats at other addresses: fn_71002f742c, fn_7100020898, fn_71000215f4, fn_7100022348, fn_7101025dd4.
// Copies the path ids of a hash map's values into a new list (returned): the list reserves the
// map's size, then each value's id is appended while the map is unchanged (its modification
// count still the one read at the start). fn_7100d94220 and its copies take the map at 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/ChainedHashSet.h"
#include "game/UnkPathIdList_7100d94220.h"
#include "game/UnkPathMapIterator.h"
#include "game/UnkPathNode.h"
#include "game/UnkPathValue.h"
#include "types.h"

using base::global::CFilePathStrId;

template <u32 Offset>
__attribute__((always_inline)) static inline UnkPathIdList_7100d94220 CopyIds(char* self) {
    UnkPathMap* map = reinterpret_cast<UnkPathMap*>(self + Offset);
    u32 size = map->node_count;
    UnkPathIdList_7100d94220 ids(0xf);
    ids.Reserve(size);
    for (UnkPathMapIterator it(map); it.node; it.Next())
        ids.Append(it.node->value->id);
    return ids;
}

UnkPathIdList_7100d94220 fn_71002f742c(char* self) { return CopyIds<8>(self); }

UnkPathIdList_7100d94220 fn_7100020898(char* self) { return CopyIds<8>(self); }

UnkPathIdList_7100d94220 fn_71000215f4(char* self) { return CopyIds<8>(self); }

UnkPathIdList_7100d94220 fn_7100022348(char* self) { return CopyIds<8>(self); }

UnkPathIdList_7100d94220 fn_7101025dd4(char* self) { return CopyIds<8>(self); }

