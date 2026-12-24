#pragma once

// The calls on the timeline component (game/UnkTimelineComponent.h) that need only a pointer to
// it, so a header that calls them does not have to pull in the actor.
//
// Names, layouts and comments in this file: (checked #1411)

#include "types.h"

struct UnkTimelineComponent;

// Starts the timeline action `*id` (-1 = none) on the layers in the mask `*layers`: on the timed list when the
// delay is positive or about zero, else now, or queued while the table is locked. `unique` skips an id that
// is already on the timed list, and on the immediate path one that fn_7100a2be94 does not know. Defined in
// src/game/CTimelineComponent/fn_7100a2cb7c.cpp.
void fn_7100a2cb7c(UnkTimelineComponent* self, const u64* id, const u32* layers, bool unique, f32 delay);
