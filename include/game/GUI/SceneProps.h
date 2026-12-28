#pragma once

// GUI::SceneProp (inferred name; no reflection type, RTTI or string names it): an entity a GUI::CScene3D shows beside its
// own, as the scene's update (fn_7100b7314c) and placement (fn_7100b73750) read it. The scene deletes its props with
// their entities (fn_7100b72d44). No function was found that adds one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/LinkedList.h"
#include "base/math/CVector.h"
#include "types.h"

class CEntity;

namespace GUI {

struct SceneProp {
    CEntity* entity;                 // 0x0
    bool turns_with_model;           // 0x8: position and rotation are turned with the scene's model
    base::math::CVector3D position;  // 0xc
    base::math::CVector3D rotation;  // 0x18
    f32 scale;                       // 0x24
};
static_assert(sizeof(SceneProp) == 0x28, "GUI::SceneProp layout");

}  // namespace GUI
