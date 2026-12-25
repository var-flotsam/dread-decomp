#pragma once

// The reflected value types that pair a link to an entity with the state it is put in: SActivatabledOnEventInfo
// (CShootActivatorComponent's two arrays), SBeamBoxActivatable (CBeamBoxComponent's vActivatables) and DoorStateInfo
// (CChangeStateDoorsLogicAction's vDoorStateInfo). None has a virtual table. The members' names, types and offsets are
// those their reflection registers (fn_710088df40, fn_71008a4858 and fn_7100a37c2c in src/reflection/registration_01.cpp),
// the sizes their descriptors' (src/reflection/class_descriptors_00.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CGameLink.h"
#include "reflected/eDoorStateLogicAction.h"
#include "types.h"

class CEntity;

struct SActivatabledOnEventInfo {
    CGameLink<CEntity> pActivatable;     // 0x0
    base::global::CStrId sIdActivation;  // 0x40
};
static_assert(sizeof(SActivatabledOnEventInfo) == 0x48, "SActivatabledOnEventInfo size");

struct SBeamBoxActivatable {
    CGameLink<CEntity> oActivatableObj;  // 0x0
    base::global::CStrId sState;         // 0x40
};
static_assert(sizeof(SBeamBoxActivatable) == 0x48, "SBeamBoxActivatable size");

struct DoorStateInfo {
    CGameLink<CEntity> pDoor;          // 0x0
    eDoorStateLogicAction eDoorState;  // 0x40
};
static_assert(sizeof(DoorStateInfo) == 0x48, "DoorStateInfo size");
