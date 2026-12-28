#pragma once

// CMovementComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2688,
// 0x71010d02f0-0x71010d4ac0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkMovement2_ovb0048;
struct UnkMovement3_ovb0048;
struct UnkGroundMovement_ovb0138;
struct UnkMovement_l6fe9d4;
struct UnkSteeringMovement_ovb0023;
struct UnkGroundPlayer_b52;
struct CMovementComponent;
struct UnkProbeResult;
struct UnkCharacterMovementFull_ovb0021;
struct UnkMovementVec_71010d08d4;
struct UnkMovement_71010d08d4;
void fn_71010d08d4(UnkMovement_71010d08d4*, const UnkMovementVec_71010d08d4*, bool);

struct UnkMovementOwner;
struct UnkMovement_71010d0e38 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x10 - 0x8];
    base::reflection::ReflectedObject* field_0x10;  // the char class
    u8 pad_0x18[0x30 - 0x18];
    UnkMovementOwner* owner;  // 0x30
    u8 pad_0x38[0x70 - 0x38];
    f32 field_0x70;
};
static_assert(__builtin_offsetof(UnkMovement_71010d0e38, field_0x70) == 0x70, "layout");
bool fn_71010d0e38(UnkMovement_71010d0e38* self);
void fn_71010d0754(UnkCharacterMovementFull_ovb0021* self);
void fn_71010d092c(UnkCharacterMovementFull_ovb0021* self);
bool fn_71010d15d0(char* self, const base::math::CVector3D* pos, UnkProbeResult* result, f32 radius);
bool fn_71010d1598(UnkGroundPlayer_b52*);
// The movement component's own initialisation; derived movements run it first.
void fn_71010d0b78(CMovementComponent* self);
void fn_71010d1b60(UnkSteeringMovement_ovb0023* self, f32 dt);
f32 fn_71010d0c64(UnkMovement_l6fe9d4* movement);
bool fn_71010d15b4(UnkGroundPlayer_b52*);
bool fn_71010d15ac(UnkGroundMovement_ovb0138* movement);
void fn_71010d1e88(UnkMovement3_ovb0048* self, void* a, void* b, f32 t, void* c, void* d, void* e);
base::math::Vector3 fn_71010d2b08(UnkMovement2_ovb0048* self);
extern char g_unk_7101cb09f8[];
