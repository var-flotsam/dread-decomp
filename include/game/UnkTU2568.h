#pragma once

// UnkTU2568: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2568,
// 0x7100ebf278-0x7100ec32c0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshManager.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkNavQuery;
struct UnkNavMeshNodePool_0x70;
struct Result;
struct UnkNavMeshManager;
struct UnkVertexList_lebff90;

extern void* g_unk_7101ca9f90[];
bool fn_7100ebfd4c(UnkNavMeshManager*, const UnkSweep2D*, u16, Result*, u32, f32, f32);
void fn_7100ebf2fc(UnkNavMeshNodePool_0x70* self, u32 count, u32 unused, u32 flags, base::IAllocator* allocator);
bool fn_7100ebfa6c(UnkNavMeshManager* self, UnkNavQuery* query, void* path);
bool fn_7100ec14e4(void* self, const base::math::CVector3D* a, const base::math::CVector3D* b, u32 c, u32 d);

// A list of the mesh's cells.
using UnkCellList_l0fb43c = base::FixedVector<u16, 0x800>;

struct UnkPathPair_l0fb43c {
    u64 first;
    u64 second;
};

// A walk along the mesh's sides from one of them, in one direction.
struct UnkPathSearch_l0fb43c {
    u16 cell;
    u8 side;
    const base::math::CVector2D* from;  // 0x8
    const base::math::CVector3D* up;    // 0x10
    bool forward;                       // 0x18
    bool along_up;                      // 0x19, slopes are measured against `up`
    f32 limit;                          // 0x1c, negative for none
    u32 layer;                          // 0x20
    base::math::CVector2D* point;       // 0x28, where it ended
    f32 slope;                          // 0x30
    UnkVertexList_lebff90* vertices;    // 0x38, the ones it stays on
    base::math::CVector2D widths;       // 0x40
    f32 margin;                         // 0x48
    bool field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    bool doors;  // 0x58
    u32 field_0x5c;
    UnkPathPair_l0fb43c test;  // 0x60, what is asked at each side: a context and a function
    bool crosses;              // 0x70
    u32 side_mask;             // 0x74
    u32 sides;                 // 0x78
    void* group;               // 0x80
    u32 neighbour_flags;       // 0x88
    u32 cell_flags;            // 0x8c
    u16* end_cell;                // 0x90
    u8* end_side;                 // 0x98
    UnkCellList_l0fb43c* passed;  // 0xa0

    UnkPathSearch_l0fb43c(u16 cell_, u8 side_, const base::math::CVector2D& from_, const base::math::CVector3D& up_,
                          bool forward_, f32 limit_, u32 layer_, base::math::CVector2D* point_)
        : cell(cell_), side(side_), from(&from_), up(&up_), forward(forward_), along_up(false), limit(limit_),
          layer(layer_), point(point_), slope(-1.0f), vertices(nullptr), widths{0.0f, 0.0f}, margin(0.0f),
          field_0x4c(false), field_0x50(0.0f), field_0x54(-1.0f), doors(true), field_0x5c(0), test(), crosses(true),
          side_mask(0), sides(0), group(nullptr), neighbour_flags(0), cell_flags(0), end_cell(nullptr),
          end_side(nullptr), passed(nullptr) {}

    void SetVertices(UnkVertexList_lebff90* vertices_, UnkCellList_l0fb43c* passed_) {
        passed = passed_;
        vertices = vertices_;
    }
};
static_assert(sizeof(UnkPathSearch_l0fb43c) == 0xa8, "UnkPathSearch_l0fb43c layout");
// Walks the sides as `search` asks and answers what ended the walk (0 at the length, 5 back at its start, 15 for no
// walk at all).
u32 fn_7100ebff90(UnkNavMeshManager* self, const UnkPathSearch_l0fb43c& search);
