#pragma once

// malloc: functions and globals of this translation unit that other files use (tools/tu_map.py unit 110,
// 0x71001259f4-0x7100132c04). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkCachedSegment2D;
struct UnkUnit110Segment;
struct UnkUnit110Vec2;
struct UnkVec4fE;

namespace base { namespace spatial { struct COBox2D; } }
struct UnkBoundsRec_b0223;
struct UnkContact_710012be70;
struct UnkShape8Geometry;
struct UnkSegment2D_71001262e0;
struct UnkSweep2D;
struct UnkBox2D;
struct UnkContact2D;
struct UnkContactList2D;
struct UnkOrientedBox2D;
struct UnkSegment2D;
struct UnkVec2Result;
struct UnkCircle2D;
struct UnkContactPoint;
namespace nn { namespace mem { class StandardAllocator; } }
struct UnkStatsObject;
template <u32 N>
struct UnkContactBuffer;
void fn_7100131f48(UnkStatsObject* self);
bool fn_710012f260(const UnkCircle2D* a, void* x5, const void* b, UnkContactPoint* out);
void fn_7100132aa0(bool on);
bool fn_710012dd70(const UnkCircle2D* a, void* x5, const UnkCircle2D& b, UnkContactPoint* out);
extern u64 g_unk_710b371030[2];  // The user id.
extern s32 g_unk_710b371068;  // The operation mode (src/engine/SystemStartup.cpp).
UnkSegment2D* fn_7100125b44(UnkSegment2D* self, const UnkSegment2D* other);

// An aligned box moving by `step` against a segment (the contact's param is where along the step).
bool fn_710012ce70(const UnkBox2D* box, const UnkVec2Result& step, const UnkSegment2D* seg, UnkContact2D* out);

// An oriented box moving by `delta` against a segment.
bool fn_710012d770(const base::spatial::COBox2D* box, const base::math::CVector2D* delta, const UnkSegment2D* segment,
                   UnkContact2D* out);

bool fn_7100127bb0(const UnkOrientedBox2D* box, const UnkSegment2D* seg, UnkContactList2D* list, bool inside);
bool fn_710012deb0(const UnkCircle2D* circle, const UnkVec2Result* delta, const UnkBox2D* box, UnkContact2D* out);
bool fn_710012e5c0(const UnkBox2D* box, const UnkVec2Result* delta, const UnkCircle2D* circle, UnkContact2D* out);
void fn_7100132248(UnkStatsObject* self, const base::global::CStrId& name, f32 value);
extern void* g_unk_7101a1bdf8[];
bool fn_710012b7f0(const UnkSweep2D* seg, const UnkBox2D* box, UnkContact2D* out, s32 mode);
// The unit direction of the sweep's delta, or zero when its start and end coincide.
UnkVec2Result fn_7100125a64(const UnkSweep2D* sweep);
bool fn_7100126018(const UnkSegment2D* seg, const base::math::CVector2D* point, base::math::CVector2D* out, f32 tolerance);
bool fn_710012dbd0(const UnkBox2D* a, void* x5, const void* b, UnkContactPoint* out);
// The squared distance from `p` to the segment, with the closest point (and where along it).
f32 fn_71001262e0(const UnkSegment2D_71001262e0* seg, const base::math::CVector2D* p, base::math::CVector2D* closest, f32* t);
// Shape pair tests that write their contacts to a buffer (the last two: a box against a circle, a circle against a circle).
bool fn_710012b330(const UnkBox2D* a, const void* b, UnkContactBuffer<4>* out, bool flag);
bool fn_7100126bf0(const void* b, const UnkCircle2D* a, UnkContactBuffer<8>* out, bool flag);
bool fn_7100127720(const UnkCircle2D* a, const UnkCircle2D& b, UnkContactBuffer<2>* out, bool flag);
extern nn::mem::StandardAllocator g_unk_710ab70000 __attribute__((visibility("hidden")));  // The SDK heap.
// The moving point against a circle (`mode` 2 at the corners).
bool fn_710012c840(const UnkSweep2D* sweep, const UnkCircle2D* circle, UnkContact2D* out, s32 mode);
bool fn_710012f750(const UnkShape8Geometry* shape, const UnkVec2Result& step, const UnkSegment2D* seg, UnkContactPoint* out);
bool fn_710012be70(const UnkSegment2D* a, const UnkSegment2D* b, UnkContact_710012be70* out, f32 tolerance,
                   bool collinear);
void fn_7100131020(void* shape, UnkBoundsRec_b0223* rec, void* v, bool flag);
bool fn_7100125b70(const UnkVec4fE* a, const UnkVec4fE* b);
UnkUnit110Vec2 fn_71001261e8(const UnkUnit110Segment* seg, const UnkUnit110Vec2* p);
f32 fn_7100126238(UnkCachedSegment2D* self);  // the squared length
bool fn_71001263bc(char* p0, char* p1, f32 f0);
