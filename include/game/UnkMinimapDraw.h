#pragma once

// The minimap's box drawing (unit 2566): the colour fn_7100eb8cf0 takes by value, a draw list as the scene
// objects take it, and a box scaled about its centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkMinimapDrawList.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkSceneObject.h"
#include "types.h"

// The colour is a vector (its assignment is the vector's, fn_710007b518) that copies word by word, like UnkMinimapVec2.
struct UnkMinimapColor : base::math::CVector4D {
    UnkMinimapColor() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 0.0f;
    }
    UnkMinimapColor(const UnkMinimapVec3& rgb, f32 a_) {
        x = rgb.x;
        y = rgb.y;
        z = rgb.z;
        w = a_;
    }
    UnkMinimapColor(const UnkMinimapColor& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        ((a_u32*)this)[2] = ((const a_u32*)&o)[2];
        ((a_u32*)this)[3] = ((const a_u32*)&o)[3];
    }
};

void fn_7100eb8cf0(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1,
                   const void* shape, UnkMinimapColor color, bool flag, f32 size);

// A draw list handed over as a pointer and a count.
struct UnkMinimapListSpan : UnkSceneSpan {
    UnkMinimapListSpan(const UnkMinimapDrawList& list) : UnkSceneSpan{list.data, list.count} {}
};

// Scales a box about its own centre.
inline void ScaleAboutCenter(UnkMinimapRect& rect, f32 scale) {
    const f32 center_x = (rect.min_x + rect.max_x) * 0.5f;
    const f32 center_y = (rect.min_y + rect.max_y) * 0.5f;
    rect = UnkMinimapRect(center_x + scale * (rect.min_x - center_x), center_y + scale * (rect.min_y - center_y),
                          center_x + scale * (rect.max_x - center_x), center_y + scale * (rect.max_y - center_y));
}
