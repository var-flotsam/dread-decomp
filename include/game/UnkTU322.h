#pragma once

// UnkTU322: functions and globals of this translation unit that other files use (tools/tu_map.py unit 322,
// 0x710021c4cc-0x710021d8ac). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkRef.h"
#include "types.h"

struct UnkPlayer;
struct UnkPathKey;
// Creates a media object for the file `path` names, keeps a reference to it in the player's list and
// returns another (src/game/UnkTU322/UnkTU322_Video_ovb0246.cpp).
UnkRef fn_710021cab8(UnkPlayer* player, const UnkPathKey& path, u32 a, u32 b);
// Grows the capacity of a list of media references to `n` (src/game/UnkTU322/UnkTU322_Reserve_l21d238.cpp).
void fn_710021d238(base::global::CRntVector<UnkRef>* vec, u32 n);

struct UnkRenderPool;
namespace base::core {
class CAsset;
}  // namespace base::core
struct UnkModelInstance;
// The render pool's creator for model instances (src/base/spatial/UnkModelInstanceSet.cpp): an instance
// named `name` drawing `resource`, added to the pool and returned, also through `out` when given.
UnkModelInstance* fn_710021d3d4(UnkRenderPool* pool, base::core::CAsset* resource, UnkModelInstance** out,
                                const base::global::CStrId* name);
extern void* g_unk_7101a20420[];
