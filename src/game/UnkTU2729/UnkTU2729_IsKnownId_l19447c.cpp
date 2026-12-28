// Unit 2729: whether a string id is one of eleven fixed names of the game manager's id table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

bool fn_710119447c(const CStrId& id) {
    return id == GameManagerIdTable().field_0x6e0 || id == GameManagerIdTable().field_0x6e8 ||
           id == GameManagerIdTable().field_0x6f0 || id == GameManagerIdTable().field_0x1160 ||
           id == GameManagerIdTable().field_0x1168 || id == GameManagerIdTable().field_0x2568 ||
           id == GameManagerIdTable().field_0x2570 || id == GameManagerIdTable().field_0x1a00 ||
           id == GameManagerIdTable().field_0x1a08 || id == GameManagerIdTable().field_0x1d00 ||
           id == GameManagerIdTable().field_0x17d8;
}
