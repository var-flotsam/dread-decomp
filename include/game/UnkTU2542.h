#pragma once

// UnkTU2542: functions of this translation unit that other files call (tools/tu_map.py unit 2542,
// 0x7100db23bc-0x7100db37ec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CFilePathStrId.h"
#include "types.h"
namespace animtree { class AnimTreeInstance; }
void fn_7100db3200(void* set);
// Builds a running tree from the animation tree resource `path` names; null when there is none.
std::unique_ptr<animtree::AnimTreeInstance> fn_7100db27a8(void* self, const base::global::CFilePathStrId& path);
