#pragma once

// What spells the reflected collection base::global::CRntVector<CSpawnerActorBlueprint> as a member
// (CSpawnPointComponent's voActorBlueprint). A member of it needs no more of CSpawnerActorBlueprint than its name
// (game/CSpawnerActorBlueprint.h lays the element out).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"

struct CSpawnerActorBlueprint;
