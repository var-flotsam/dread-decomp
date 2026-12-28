#pragma once

// What spells CCharClassSceneModelAnimationComponent's `animations`: its reader (fn_71009f1f60) reads the scene models'
// names, each with its animations' names and files, and loads each file (CSkeletalAnimation_Create). The struct's name
// is inferred.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>
#include <memory>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"

namespace base::animation { class CSkeletalAnimation; }

// One animation of one scene model.
struct SceneModelAnimation {
    using Resource = base::animation::CSkeletalAnimation;

    base::global::CStrId scene_model;  // 0x0: the name before the group of animations it is read in
    base::global::CStrId name;         // 0x8
    std::unique_ptr<Resource, std::function<void(Resource*)>> animation;  // 0x10: let go through the loader's deleter
};
static_assert(sizeof(SceneModelAnimation) == 0x50, "SceneModelAnimation layout");
