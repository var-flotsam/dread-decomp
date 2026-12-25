// CSamusAction (unit 2208): whether an action id is one of six fixed names of the game manager's id table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

static inline bool IsListedAction(const CStrId& id) {
    return id == GameManagerIdTable().field_0x1d70 || id == GameManagerIdTable().field_0x1d68 ||
           id == GameManagerIdTable().field_0x1d58 || id == GameManagerIdTable().field_0x1d60 ||
           id == GameManagerIdTable().field_0x1d50 || id == GameManagerIdTable().field_0x1d48;
}

bool fn_7100c99be8(const CStrId* id) {
    if (id && IsListedAction(*id))
        return true;
    return false;
}
