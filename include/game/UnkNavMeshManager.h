#pragma once

// The navigation-mesh manager singleton (reached through the GOT): a 0x62ec8-byte object the AI
// sources create on first use with fn_71000839a0(0x62ec8, 0x3f) and its constructor fn_7100ebf278
// (src/game/UnkTU2568/UnkNavMeshManager.cpp). It holds the current navigation mesh at +0x0 (the object
// the functions of the navmesh::CNavMesh unit take: its vertices, its 0x70-byte cells at +0x290, which
// fn_710027a33c grows, and the key/value table at +0x338 that fn_7100286798 reads), a 0x5ddf0-byte query
// state (fn_71002810b0 constructs it), a 0x5038-byte reachability tester (fn_71002b4934 constructs
// it; fn_7100ec1454 asks it whether one can get from what one cell holds at +0x68 to what another
// does), a dictionary of two objects per string id at +0x62e30, filled from the names of the mesh's
// path records when the mesh is set (fn_7100ebf67c), and at the end a list of counted resources, which
// fn_7100ec0d20 looks up by name as navmesh::CDynamicSmartLinkGroup objects (fn_7100ec0ec4 adds a
// missing one) and whose 0x18-byte nodes come from the list's own block pool (the UnkPoolList shape of
// base/UnkCloneHelpers.h; fn_7100ebf2fc constructs it with 100 nodes). Names and layouts are
// placeholders; only what the hand-written files touch is spelled out.

#include "base/global/CStrId.h"
#include "types.h"

namespace base {
struct IAllocator;
namespace math {
struct CVector2D;
}
}  // namespace base

struct UnkNavMesh;  // the navigation mesh (probably navmesh::CNavMesh); opaque here

// The query state, constructed by fn_71002810b0.
struct UnkNavMeshState_0x5ddf0 {
    void* mesh;
    u32 open_count;  // +0x8
    u8 pad_0xc[0x258c - 0xc];
    u32 closed_count;  // +0x258c
    u8 pad_0x2590[0x4b10 - 0x2590];
    // The nodes taken off the open list whose kind is neither 1 nor 2 (fn_71002814e8): their count and the
    // list. Then the node records.
    u32 others_count;  // +0x4b10
    u8 pad_0x4b14[0x7094 - 0x4b14];
    u32 node_count;  // +0x7094
    u8 pad_0x7098[0x5dc18 - 0x7098];
    // The search.
    u32 status;  // +0x5dc18
    u8 pad_0x5dc1c[4];
    u8 query[0x1b8];  // +0x5dc20
    f32 found_point[2];      // +0x5ddd8: what the search found, a point (x, y),
    u16 cell;                // +0x5dde0, its cell
    u8 side;                 // +0x5dde2, and its side
    u8 pad_0x5dde3;
    f32 found_distance;      // +0x5dde4: the length of the vector from the goal to the start
    f32 found_direction[2];  // +0x5dde8: that vector (x, y)
};
static_assert(__builtin_offsetof(UnkNavMeshState_0x5ddf0, closed_count) == 0x258c, "layout");
static_assert(__builtin_offsetof(UnkNavMeshState_0x5ddf0, node_count) == 0x7094, "layout");
static_assert(__builtin_offsetof(UnkNavMeshState_0x5ddf0, status) == 0x5dc18, "layout");
static_assert(sizeof(UnkNavMeshState_0x5ddf0) == 0x5ddf0, "layout");
struct UnkNavMeshReach_0x5038 {  // the reachability tester, constructed by fn_71002b4934
    u8 pad_0x0[0x5038];
};
struct UnkNavMeshResourceList_0x70 {  // the resource list with its node pool, constructed by fn_7100ebf2fc
    u8 pad_0x0[0x70];
};

struct UnkNavMeshManager {
    UnkNavMesh* navmesh;            // the current mesh; null until one is set
    UnkNavMeshState_0x5ddf0 state;  // +0x8
    UnkNavMeshReach_0x5038 reach;   // +0x5ddf8
    void* field_0x62e30;            // the dictionary: the pairs of objects, the string ids,
    void* field_0x62e38;            // the count and the capacity (one word each), a growth
    void* field_0x62e40;            // step and allocation flags, then its allocator
    u32 field_0x62e48;              // 10
    u32 field_0x62e4c;              // 0x57
    base::IAllocator* allocator;  // +0x62e50, the default allocator
    UnkNavMeshResourceList_0x70 resource_list;  // +0x62e58
};
static_assert(__builtin_offsetof(UnkNavMeshManager, reach) == 0x5ddf8, "UnkNavMeshManager placeholder layout");

// The first and the second object the dictionary holds under `name`, or null: the first a table of the
// mesh's cell sides that fn_7100ec1278 makes on demand, the second the tracker of the mesh's path records
// of that name (fn_7100ebf67c).
void* fn_7100ec1344(UnkNavMeshManager* self, const base::global::CStrId* name);
void* fn_7100ec13cc(UnkNavMeshManager* self, const base::global::CStrId* name);
static_assert(__builtin_offsetof(UnkNavMeshManager, field_0x62e30) == 0x62e30, "UnkNavMeshManager placeholder layout");
static_assert(__builtin_offsetof(UnkNavMeshManager, resource_list) == 0x62e58, "UnkNavMeshManager placeholder layout");
static_assert(sizeof(UnkNavMeshManager) == 0x62ec8, "UnkNavMeshManager placeholder layout");

extern UnkNavMeshManager* g_unk_71726a4510;  // the instance; null until first use
void fn_7100ebf278(UnkNavMeshManager* self);  // constructor

// The index of the mesh's cell (0x70-byte entry at +0x290) that contains `point`, found through the
// bounding-box tree at +0x400 when there is one, if the cell accepts `flags`; 0xffff otherwise.
// Defined in src/game/navmesh/CNavMesh/fn_710027a41c.cpp.
u16 CNavMesh_FindCellIndexAtPoint(UnkNavMesh* self, const base::math::CVector2D* point, u32 flags);

// Probes the navigation mesh along a sweep from its start point (src/game/UnkTU2568/UnkNavMeshManager.cpp;
// its result type is local there).
struct UnkSweep2D;
struct Vec2_ebfa7c;
struct Result;
bool fn_7100ebfa7c(UnkNavMeshManager* self, const UnkSweep2D* sweep, Result* out, f32 a, u32 flags, f32 b);
