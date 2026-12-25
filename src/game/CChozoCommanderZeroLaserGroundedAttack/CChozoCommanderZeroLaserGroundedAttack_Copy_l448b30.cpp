// CChozoCommanderZeroLaserGroundedAttack (tools/tu_map.py): its copy constructor, the implicit copy
// through CChozoCommanderAttack and CChozoCommanderGroundAttack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderZeroLaserGroundedAttackLayout.h"

CChozoCommanderZeroLaserGroundedAttack::CChozoCommanderZeroLaserGroundedAttack(
    const CChozoCommanderZeroLaserGroundedAttack& other) = default;

extern "C" void fn_7100448b30() __attribute__((alias("_ZN38CChozoCommanderZeroLaserGroundedAttackC2ERKS_")));
