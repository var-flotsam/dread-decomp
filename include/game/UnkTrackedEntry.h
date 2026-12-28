#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTrackedEntry { void* vt; u32 refCount; u32 pad; void* key; };
