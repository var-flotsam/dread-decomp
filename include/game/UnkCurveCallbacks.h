#pragma once

// The two curve functions a timed curve picks from (g_unk_7101d4d0f0): unit 16 calls them, unit 15 destroys them.
// Inferred names, layouts and comments are unchecked unless marked.
#include <functional>

#include "types.h"

using UnkCurveCallback = std::function<f32(const f32&, const f32&, const f32&)>;

extern UnkCurveCallback g_unk_7101d4d0f0[2] __attribute__((visibility("hidden")));
