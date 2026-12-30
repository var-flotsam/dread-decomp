#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkSubArea.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"

// The first id of the sub-area at +0x3f0 of the sub-area manager, the empty id without one.
inline const base::global::CStrId& SubAreaId_0x3f0(const UnkSubAreaMgr_b190* manager) {
    return manager->field_0x3f0 ? manager->field_0x3f0->field_0x0 : g_empty_str_id;
}
