#pragma once

// What spells the reflected collections of owned objects that one or two components hold as members: the ice of a
// barely frozen enemy (CCharClassFrozenAsFrostbiteComponent's tBarelyIceInfo), the launch configurations of a shot
// (CCharClassShotComponent's vLaunchShotConfigs), a trigger's logic actions (CLogicActionTriggerComponent's
// vLogicActions, CSPRTutoLogicAction's vAfterTutoLogicActions) and the behaviours of an X parasite
// (CXParasiteDropComponent's vectBehaviors). A member of one needs no more of the element's class than its name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"

class CBarelyFrozenIceInfo;
class CShotLaunchConfig;
class CTriggerLogicAction;
class CXParasiteBehavior;
