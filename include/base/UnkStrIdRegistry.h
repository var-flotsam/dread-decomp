#pragma once

// fn_7100de8f78 (src/game_hi/fn_7100de8f78.cpp): returns a new reference to a string id and records the
// id once in a function-local static registry. Static initialisers, mostly of component units, build
// through it the ids that objects register under with the game manager (fn_7100de9540): names such as
// "FORCED_MOVEMENT_AREA", or a class name. fn_7100de917c gives the manager a list per recorded id.

#include "base/global/CStrId.h"

base::global::CStrId fn_7100de8f78(const base::global::CStrId& name);
