#pragma once

// CDropComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1223,
// 0x71007c0710-0x71007c5e88). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "reflected/CDropComponent/CTunableDropComponent.h"
#include "base/math/CVector.h"
#include "types.h"

namespace base::math {
struct Vector3;
}
struct UnkActor;
struct UnkDropArea_7c21e8;
struct UnkDropPart_7c21e8;
struct UnkDropComp3_ovb0096;
struct UnkDropCounts_7c2928;
struct UnkDropRange_7c2928;
struct UnkDropSpawnComp_ovb0096;
struct UnkHitInfo_A5_b63;

void fn_71007c21e8(char* self, char* part, void* extra);
// Its whole type: fn_71007c1d50 matches only when the compiler knows how large the object is.
extern CDropComponent::CTunableDropComponent g_tunable_drop_component;
void fn_71007c1ce0(char* p, UnkHitInfo_A5_b63* info);
bool fn_71007c3a38(CDropComponent* self, UnkActor* actor, const base::math::Vector3* a,
                   const base::math::Vector3* b, u32 c, bool d);
bool fn_71007c1d50(UnkDropSpawnComp_ovb0096* self);
void fn_71007c2ac8(UnkActor* actor, UnkDropPart_7c21e8* part, UnkDropArea_7c21e8* area);
void fn_71007c4a54(UnkDropComp3_ovb0096* self, void* params, base::math::CVector3D* dir, f32* distance, u32* slots);
void fn_71007c2928(UnkActor* actor, const UnkDropRange_7c2928* range, UnkDropCounts_7c2928* counts);
void* fn_71007c4c94(UnkDropComp3_ovb0096* self, void* type, void* params, void* extra);
// The angle between two neighbouring sectors.
extern f32 g_unk_7101a715b8;
