#pragma once

// An entry of the mission log as the game tells of it (GUI::MissionLogEntry, an inferred name; no reflection type, RTTI
// or string names it or its members). The in-game menu (fn_7100b31464) hands a copy of it to GUI::CMissionLog
// (fn_7100b58f24).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace GUI {

struct MissionLogEntry {
    s32 type;                                                     // 0x0: which kind of entry it is
    base::global::CStrId text;                                    // 0x8: the text's id
    base::global::CRntVector<base::global::CStrId> captions;      // 0x10: the ids of what the text is filled in with
};
static_assert(sizeof(MissionLogEntry) == 0x38, "GUI::MissionLogEntry layout");

}  // namespace GUI
