#pragma once

// CChozoCommanderSentenceSphereMovementComponent: functions of this translation unit that other files call (tools/tu_map.py unit 673,
// 0x710045b400-0x710045cd1c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkActor;

// The sentence sphere's movement component, as far as its functions read it.
struct UnkSentenceSphereMovement_b46a1 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x5dc - 0x38];
    f32 field_0x5dc;  // the effect's scale, by +0x5e0
    f32 field_0x5e0;
    u8 pad_0x5e4[0x4];
    bool end_started;  // 0x5e8
};
static_assert(__builtin_offsetof(UnkSentenceSphereMovement_b46a1, end_started) == 0x5e8, "layout");

void fn_710045c5e8(UnkSentenceSphereMovement_b46a1*, u32);

// Launches the sphere, once. The component as fn_710043abd8 (game/CChozoCommanderSentenceSphereAttack.h) gives it.
struct UnkSphereData_l45b078;
void fn_710045ba68(UnkSphereData_l45b078* data);
