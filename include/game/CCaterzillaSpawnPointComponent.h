#pragma once

// CCaterzillaSpawnPointComponent: functions of this translation unit that other files call. One declaration per
// function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// A 3D vector projected on the plane; handed to functions by value.
struct UnkPlanar_l3f78cc : base::math::CVector2D {
    explicit UnkPlanar_l3f78cc(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
    UnkPlanar_l3f78cc(const UnkPlanar_l3f78cc& other) {
        x = other.x;
        y = other.y;
    }
};

struct UnkCaterzillaSpawn_l3f78cc;

// Whether the spawn point is a way out from `pos` for one moving along `front`, and how far it is.
bool fn_7100a16c50(UnkCaterzillaSpawn_l3f78cc* self, UnkPlanar_l3f78cc pos, UnkPlanar_l3f78cc front,
                   UnkPlanar_l3f78cc up, f32* value);
// The index of the spawn point's link that is a way out, or -1.
s32 fn_7100a17190(UnkCaterzillaSpawn_l3f78cc* self, UnkPlanar_l3f78cc offset, UnkPlanar_l3f78cc front,
                  UnkPlanar_l3f78cc up, f32* value);
