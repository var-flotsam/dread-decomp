#pragma once

// CPhotoModeCameraCtrl: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1490,
// 0x71009ca6f0-0x71009cbfb8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFreeCameraCallback_b0058;

namespace base::input {
struct InputListener;
}
void fn_71009ca9fc(base::input::InputListener* self, const char* name, u32 buttons);
extern void* g_unk_7101a89018[];
UnkFreeCameraCallback_b0058** fn_71009cb3e0(base::global::CRntVector<UnkFreeCameraCallback_b0058*>* self, u32 index);
