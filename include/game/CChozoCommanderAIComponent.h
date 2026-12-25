#pragma once

// CChozoCommanderAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 665,
// 0x710044e704-0x71004578ec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

class CCameraComponent;

namespace base::global {
class CStrId;
}
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726c9540;

struct UnkPathRecord;
struct UnkComponent;
struct UnkComponent_7100428010;
struct UnkMlogMessage_b42a1;
void fn_7100456b7c(void* callbacks, const UnkMlogMessage_b42a1* message);
void fn_71004567dc(void*, void**);  // Unregisters.
void CChozoCommanderAIComponent_StartKiGrabUnlessInUltimateGrab(UnkComponent_7100428010* component);
void fn_7100456ac0(UnkPathRecord* self);

extern const u64 g_unk_71016496f0;
extern void* g_unk_7101a36ac0[];
void fn_7100450950(CCameraComponent* self);
