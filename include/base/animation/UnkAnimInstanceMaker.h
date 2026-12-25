#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>
#include <memory>

#include "base/UnkAssetResRef.h"

// A unit that calls its own copy of std::__throw_bad_function_call declares that before including this.

struct UnkSharedFnPointee2;

using UnkAnimInstancePtr = std::unique_ptr<UnkSharedFnPointee2, std::function<void(UnkSharedFnPointee2*)>>;

// Makes the animation instance for an animation resource (null when there is none).
UnkAnimInstancePtr fn_7100013734(const UnkAssetResRef& resource);
