#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "game/GUI/UnkMissionLogIdArray.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "types.h"

// An element of the mission log's arrays of 0x38-byte records: a value, a string id and an array of ids
// (GUI::MissionLogEntry in game/GUI/MissionLogEntry.h has the same layout).
struct UnkMissionLogElement_7100b5ba48 {
    u32 field_0x0;
    base::UnkPooledStrId<g_string_pool> id;
    UnkMissionLogIdArray ids;
};
static_assert(sizeof(UnkMissionLogElement_7100b5ba48) == sizeof(UnkElem38), "UnkMissionLogElement_7100b5ba48 size");
