#pragma once

// Unit 2568 (the navigation-mesh manager): a place on a mesh's edge, as fn_7100ec1e38 returns it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkTU363.h"
#include "game/UnkTU55.h"
#include "types.h"

// A 2D point that is returned and passed in memory; it can be made from the x and y of a 3D one.
struct UnkPoint_l54a3a8 {
    f32 x;
    f32 y;

    UnkPoint_l54a3a8() {}
    UnkPoint_l54a3a8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l54a3a8(const base::math::CVector3D& v) {
        fn_710007b430(reinterpret_cast<base::math::CVector2D*>(this), &v);
    }
    UnkPoint_l54a3a8(const UnkPoint_l54a3a8& o) : x(o.x), y(o.y) {}
    UnkPoint_l54a3a8& operator=(const UnkPoint_l54a3a8& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    UnkPoint_l54a3a8 operator+(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x + o.x, y + o.y); }
    UnkPoint_l54a3a8 operator-(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x - o.x, y - o.y); }
    bool operator==(const UnkPoint_l54a3a8& o) const {
        return x - g_unk_7101647774 <= o.x && x + g_unk_7101647774 >= o.x && y - g_unk_7101647774 <= o.y &&
               g_unk_7101647774 + y >= o.y;
    }
};

void fn_7100287924(UnkMsg_b152* self, u16 cell, u8 side, const UnkPoint_l54a3a8* point, f32 distance);

// A place on the mesh's edge: a cell, one of its sides, the point there and the distance walked to it.
struct UnkMeshPlace_l54a3a8 {
    u16 cell;
    u8 side;
    UnkPoint_l54a3a8 point;
    f32 distance;

    UnkMeshPlace_l54a3a8() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    UnkMeshPlace_l54a3a8(u16 cell_, u8 side_, const UnkPoint_l54a3a8& point_, f32 distance_) {
        fn_7100287924(reinterpret_cast<UnkMsg_b152*>(this), cell_, side_, &point_, distance_);
    }
    ~UnkMeshPlace_l54a3a8() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }

    base::math::CVector2D& Point() { return reinterpret_cast<base::math::CVector2D&>(point); }
};
static_assert(sizeof(UnkMeshPlace_l54a3a8) == 0x10, "UnkMeshPlace_l54a3a8 layout");
