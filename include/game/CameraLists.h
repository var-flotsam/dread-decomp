#pragma once

// What spells CCameraComponent's lists: two of its controllers (one in order, one by name) and one of the camera
// effects. They hold pointers, so the two classes need only their names here.
#include "base/LinkedList.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"

class CCameraCtrl;
class CCameraFX;
