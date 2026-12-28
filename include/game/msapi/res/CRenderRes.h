#pragma once

// CRenderRes: functions and globals of this translation unit that other files use (tools/tu_map.py unit 238,
// 0x71001b1228-0x71001b3468). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlayer;
struct UnkResType;

// The resource type render resources (shaders among them) are loaded as.
extern const UnkResType g_unk_716e453ef8;
extern UnkPlayer* g_unk_716e554378;  // The movie texture owner.
// The other registered render resource types (models, textures and the sonar's are in base/UnkResKey.h).
extern const UnkResType g_unk_716e454178, g_unk_716e4542f8, g_unk_716e4541f8;
extern char g_unk_716e554388[] __attribute__((visibility("hidden")));
