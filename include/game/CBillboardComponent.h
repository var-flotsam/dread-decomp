#pragma once

// CBillboardComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1152,
// 0x7100726a00-0x710072b630). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

struct UnkObj_710072a110;

// The comparison fn_710072a110 sorts with: the nearer to the point first.
// Both positions are temporaries of the one comparison, so they get separate stack slots. The
// distance is written out term by term: that is the order the original computes it in.
struct UnkNearer_710072a110 {
    f32 x;
    f32 y;
    f32 z;

    f32 DistSq(const UnkVec3Result& p) const {
        return (p.x - x) * (p.x - x) + (p.y - y) * (p.y - y) + (p.z - z) * (p.z - z);
    }
    bool operator()(UnkObj_710072a110* a, UnkObj_710072a110* b) const {
        return DistSq(fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(a))) < DistSq(fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(b)));
    }
};

bool fn_7100729978(void* self);
