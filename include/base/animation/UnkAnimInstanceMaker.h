// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include <functional>
#include <memory>

#include "base/UnkAssetResRef.h"

// A unit that calls its own copy of std::__throw_bad_function_call declares that before including this.

struct UnkSharedFnPointee2;

using UnkAnimInstancePtr = std::unique_ptr<UnkSharedFnPointee2, std::function<void(UnkSharedFnPointee2*)>>;

// Makes the animation instance for an animation resource (null when there is none).
UnkAnimInstancePtr fn_7100013734(const UnkAssetResRef& resource);
