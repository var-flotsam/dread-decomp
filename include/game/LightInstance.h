// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// LightInstance (inferred name; no RTTI, reflected type or string names it): one light CLightingComponent made from its
// CLightsDef. fn_71008e7708 makes one of three classes by the light's kind; the component's update (fn_71008e7cc4) calls
// its slot 0x18 with the time, and slot 0x20 stops it before it is deleted. Not laid out here: this header spells the
// component's list of them.
#include "base/global/CRntVector.h"

class LightInstance;
