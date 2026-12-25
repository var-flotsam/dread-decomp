// CMapAcquisitionComponent's unit (tools/tu_map.py): the current scenario's blackboard section id, as fn_7100de9c30
// (src/game/CGameManager.cpp) gives it, inlined on the global game manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"

using base::global::CStrId;

CStrId CMapAcquisitionComponent_GetCurrentScenarioSectionId() {
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x608)
        return fn_71011a2fbc(manager->field_0x608);
    return base::global::CStrId::Empty();
}
