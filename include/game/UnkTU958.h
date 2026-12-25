#pragma once

// UnkTU958: functions and globals of this translation unit that other files use (tools/tu_map.py unit 958,
// 0x7100639cf8-0x710063ce2c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkActor;
struct UnkOffsetScratch_b65a4;
struct UnkOffsetVec_b65a4;
void ZeroHeldOwnerCountIncrementOthersAndReleaseHandle(void* part);
bool fn_710063b1b0(u8* registry, void* owner, u32 flags, UnkOffsetVec_b65a4* pos, UnkOffsetScratch_b65a4* scratch);
extern void* g_unk_7101a58cd8[];
void fn_710063a748(u8* part, UnkActor* actor);
namespace base::math {
struct Vector3;
}  // namespace base::math
struct UnkNearEntity_l63ab04;
struct UnkSelf_l63a7ec;
// Whether nothing stands between the player and `target`, `ignore` aside.
bool fn_710063a7ec(UnkSelf_l63a7ec* self, UnkNearEntity_l63ab04* ignore, const base::math::Vector3* target);
