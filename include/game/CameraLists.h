#pragma once

// What spells CCameraComponent's lists: two of its controllers (one in order, one by name) and one of the camera
// effects. They hold pointers, so the two classes need only their names here.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/LinkedList.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"

class CCameraCtrl;
class CCameraFX;
