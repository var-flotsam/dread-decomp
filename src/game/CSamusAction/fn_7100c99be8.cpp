// CSamusAction (unit 2208): whether an action id is one of six of the game's string ids (the id table built
// by fn_7100031894). Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_7100c99be8(const CStrId* id) {
    if (id) {
        const CStrId& action = *id;
        if (action == GameManagerIdTable().field_0x1d70 || action == GameManagerIdTable().field_0x1d68 ||
            action == GameManagerIdTable().field_0x1d58 || action == GameManagerIdTable().field_0x1d60 ||
            action == GameManagerIdTable().field_0x1d50 || action == GameManagerIdTable().field_0x1d48)
            return true;
    }
    return false;
}
