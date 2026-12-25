#pragma once

// CGrappleBeamComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1277,
// 0x7100816e70-0x7100821f40). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkGrappleBeam_l8199a0;
struct UnkGrappleBeamPos_ovb0047;
struct UnkTarget1449;

extern void* g_unk_7101a75548[];
namespace base { namespace reflection { struct UnkTunable; } }
extern base::reflection::UnkTunable g_tunable_grapple_beam_component;
struct UnkGrappleAnswer_b50;  // game/UnkGrappleAnswer_b50.h
struct UnkGrappleBeam_b50;
// Defined in src/game/CGrappleBeamComponent/CGrappleBeamComponent_b50.cpp.
UnkGrappleAnswer_b50 fn_710081b920(UnkGrappleBeam_b50* self);
bool fn_710081b0d0(UnkTarget1449* self, bool flag);
void fn_710081b510(UnkTarget1449* self);
void fn_71008191e4(UnkGrappleBeamPos_ovb0047* self);
void fn_7100819e90(UnkGrappleBeam_l8199a0* self, const base::math::Vector3* __attribute__((noescape)) end, const base::math::Vector3* __attribute__((noescape)) origin, bool flag, f32 sx, f32 sy, f32 sz);
extern void* g_unk_7101a75230[];
extern void* g_unk_7101a75620[];
