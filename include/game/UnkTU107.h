#pragma once

// UnkTU107: functions of this translation unit that other files call (tools/tu_map.py unit 107,
// 0x710010d604-0x7100110c54). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntFile.h"
#include "types.h"

struct UnkBox_b0236;
struct UnkCapsule2D;
struct UnkCircle2D;
struct UnkNavMeshTree;
struct UnkBoxVector_b0236;
namespace base::math { struct Vector3; }

void fn_710010d9f4(void* p);
bool ReadWordAndRectArrayFromFile(UnkNavMeshTree* self, base::global::CRntFile* file);
// Sets the number of boxes: grows the array if needed and constructs the new ones.
void ResizeBoxVector(UnkBoxVector_b0236* self, u32 n);
// The mean of the centres of boxes [first, last) (z is 0).
base::math::Vector3 fn_710010df80(UnkNoArg, UnkBoxVector_b0236* boxes, u32 first, u32 last);
// The mean squared distance per axis from `point` to the centres of boxes [begin, end).
base::math::Vector3 ComputeBoxCentersMeanSquaredDistanceToPoint(UnkNoArg, UnkBoxVector_b0236* boxes, u32 begin, u32 end, const base::math::Vector3* point);
bool fn_710010f838(const UnkCircle2D* circle, const UnkCapsule2D* capsule, f32 tolerance);
void fn_710010d604(UnkBox_b0236* box);
void fn_710010d9fc(UnkBoxVector_b0236* tree, UnkBoxVector_b0236* boxes, u32 first, u32 last);
