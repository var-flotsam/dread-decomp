// Unit 2565: sets the grid's origin and extent, then marks in its bitmap every 100-unit cell (650 x 300)
// whose centre and four corners all lie off the navigation mesh.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshManager.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

// A function-local static whose constructor does nothing; only its guard is left.
struct UnkScope_le78338 {
    UnkScope_le78338() {}
};

struct UnkOffMeshGrid_le78338 {
    u8 pad_0x0[0x8];
    CVector2D origin;  // 0x8
    CVector2D extent;  // 0x10
    u8 pad_0x18[0x8];
    u32 words[6094];  // 0x20, one bit per cell
    u32 count;        // 0x5f58, cells set
    u8 pad_0x5f5c[0x4];
    u32 size;  // 0x5f60, cells in the bitmap

    void SetCell(u32 index, bool value) {
        if (index < size) {
            u32& word = words[index >> 5];
            u32 mask = 1u << (index & 31);
            if (value) {
                if (!(word & mask)) {
                    word |= mask;
                    count++;
                }
            } else {
                if (word & mask) {
                    word &= ~mask;
                    count--;
                }
            }
        }
    }
};
static_assert(__builtin_offsetof(UnkOffMeshGrid_le78338, count) == 0x5f58, "");
static_assert(__builtin_offsetof(UnkOffMeshGrid_le78338, size) == 0x5f60, "");

// Whether the point lies on the navigation mesh (the query finds a cell).
static inline bool IsOnMesh_le78338(UnkNavMesh* navmesh, const CVector2D& point) {
    return CNavMesh_FindCellIndexAtPoint(navmesh, &point, 1) != 0xffff;
}

// The grid as its caller names it (src/game/UnkTU2563/UnkTU2563_Geometry_le3ec2c.cpp).
struct UnkCells_le3ec2c {
    CStrId scenario;
};

void fn_7100e78338(UnkCells_le3ec2c* cells, void* collision, const CVector2D* origin, const CVector2D* extent) {
    auto* self = reinterpret_cast<UnkOffMeshGrid_le78338*>(cells);
    auto* navmesh = static_cast<UnkNavMesh*>(collision);
    static const UnkScope_le78338 s_scope;
    self->origin.x = origin->x;
    self->origin.y = origin->y;
    self->extent.x = extent->x;
    self->extent.y = extent->y;
    for (u32 row = 0; row < 300; row++) {
        for (u32 col = 0; col < 650; col++) {
            f32 x = (f32)col * 100.0f + self->origin.x;
            f32 y = (f32)row * 100.0f + self->origin.y;
            CVector2D center = {x + 50.0f, y + 50.0f};
            u32 on_mesh = 1;
            if (!IsOnMesh_le78338(navmesh, center)) {
                CVector2D corner = {center.x + 45.0f, center.y + 45.0f};
                if (!IsOnMesh_le78338(navmesh, corner)) {
                    corner = {center.x + 45.0f, center.y - 45.0f};
                    if (!IsOnMesh_le78338(navmesh, corner)) {
                        corner = {center.x - 45.0f, center.y + 45.0f};
                        if (!IsOnMesh_le78338(navmesh, corner)) {
                            corner = {center.x - 45.0f, center.y - 45.0f};
                            on_mesh = IsOnMesh_le78338(navmesh, corner);
                        }
                    }
                }
            }
            self->SetCell(row * 650 + col, !on_mesh);
        }
    }
}
