#pragma once

// What spells the reflected links to an actor or an entity as members: CGameLink<CActor> and CGameLink<CEntity>
// (game/CGameLink.h lays the link out; 0x40 bytes, as adjacent link members lie, for example CCentralUnitComponent's
// wpBossSpawnPoint, wpCentralUnitAI and wpBossAlive at 0x3f8, 0x438 and 0x478), and the reflected collections
// base::global::CRntVector<CGameLink<CActor>> and base::global::CRntVector<CGameLink<CEntity>> (arrays of links,
// 0x28 bytes, CRntVector's size: CCentralUnitComponent's tEmmyForbiddenShapes and tEmmyPhase2DeactivatedActors,
// for example), and base::global::CRntVector<CGameLink<CSpawnPointComponent>> (CSpawnGroupComponent's
// vectSpawnPoints). A member of any needs no more of the linked class than its name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CGameLink.h"

class CActor;
class CEntity;
class CSpawnPointComponent;
