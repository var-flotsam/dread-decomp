// CChozoWarriorXEliteAIComponent's unit (tools/tu_map.py): what the component does when its enemy is
// defeated: the "#MLOG_DEFEAT_BOSS_CWXE_SHIP" message goes to the game manager's callback set at
// +0x2128 (as the E.M.M.I. components send theirs,
// src/game/CEmmyProtoAIComponent/CEmmyProtoAIComponent_Defeat_ovb0003.cpp), then the base handler
// (fn_710048e708) runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "types.h"

using base::global::CStrId;

void fn_710048e708(void* self, void* arg);

void CChozoWarriorXEliteAIComponent_SendDefeatBossMlogMessage(void* self, void* arg) {
    UnkMlogMessage_b42a1 message(CStrId("#MLOG_DEFEAT_BOSS_CWXE_SHIP", true));
    fn_7100456b7c(g_unk_7101d47310->field_0x2128, &message);
    fn_710048e708(self, arg);
}
