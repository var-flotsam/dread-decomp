#pragma once

// CNavMesh: functions and globals of this translation unit that other files use (tools/tu_map.py unit 355,
// 0x7100274548-0x71002810b0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/navmesh/UnkNavMeshIdList.h"
#include "types.h"

struct UnkNavMesh_l27d180;
struct UnkNavBoxA710;
struct UnkNavMeshCell;
struct UnkNavMesh_l274b48;
struct UnkNavTablesE93c;
struct UnkNavWidthsCd40;
struct UnkNode_71002b5698;
struct UnkNavTablesE5a0;
struct UnkElem;
struct UnkNavMesh;
struct UnkDirectionFilter;
struct UnkNavMeshHits;
struct UnkNavMeshSideSegment;
template <class R, class... A>
struct UnkNavMeshCallback;
struct UnkNavLoadCell;
struct UnkOwner_710027a41c;
bool fn_710027a5f0(UnkOwner_710027a41c* self, const base::math::CVector2D* point, u16 index);
void fn_7100279600(base::global::CRntVector<UnkNavLoadCell>* self, u32 capacity);  // The cell array's reserve.
void fn_710027ebe4(base::global::CRntVector<UnkNavMeshEdge>* self, const base::global::CRntVector<UnkNavMeshEdge>* other);
u32 fn_710027a320(UnkNavMesh* mesh);
// Sends a cell's 16-bit id to one of the mesh's two deferred callback sets (+0x90 when `first`, else +0x110);
// a cell calls it when its flag changes (src/game/UnkNavMeshCell_SetFlag.cpp).
void CNavMesh_NotifyCellFlagChanged(UnkNavMesh_l27da54* self, const u16* value, bool first);
void fn_710027e258(void* self, const void* other);
extern char g_unk_7101a20e58[];

// The nearest side to `point` that passes the filters, added to `out` (src/game/navmesh/CNavMesh.cpp).
bool fn_710027b780(UnkNavMesh* mesh, const base::math::CVector2D* point, u32 flags, u64 filter_arg, u32 filter_arg2,
                   u32 filter_arg3, UnkDirectionFilter* direction, UnkNavMeshHits* out,
                   const UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>& filter,
                   const UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>& verdict);

// The mesh's vertex `index`, an 8-byte 2D point (src/game/navmesh/CNavMesh/fn_710027a410.cpp).
Vec2_ebfa7c* CNavMesh_GetVertex(UnkNavMesh* mesh, u16 index);
bool fn_710027c460(UnkNavMesh* self, u16 cell, u8 side, bool forward, const base::math::CVector2D* widths, u32 flags, u16* out_cell, u8* out_side);
bool fn_710027df74(void* obj, UnkElem* elem);
// The table clears (CNavMesh_Misc_ovb0018.cpp, UnkNavLoadMapClear_A1_b76.cpp, src/clones/).
void fn_710027e5a0(UnkNavTablesE5a0* self);
void fn_710027e18c(UnkNavMesh* navmesh, UnkNode_71002b5698* link);
bool fn_710027ce50(UnkNavMesh* self, u16 cell, u8 side, bool forward, UnkNavWidthsCd40 widths, u32 flags, f32 limit, u16* out_cell, u8* out_side, const u16& start_cell, const u8& start_side);
f32 fn_710027d34c(UnkNavMesh* self, const u16* cell, const u8* side, u32 flags, f32 width);
void fn_710027e93c(UnkNavTablesE93c* self);
bool fn_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, u32 flags, bool all, bool flood, UnkNavMeshIdList<1024>* out);
bool fn_710027cd40(UnkNavMesh* self, u16 cell, u8 side, bool forward, const UnkNavWidthsCd40* widths, f32 limit, u32 flags, u16* out_cell, u8* out_side, bool* out_forward);
void fn_7100274df0(UnkNavMesh_l274b48* self);
void fn_710027a24c(UnkNavMesh* navmesh);
bool fn_710027a710(UnkNavMesh* navmesh, const UnkNavBoxA710* box, UnkNavMeshCell* cell, bool all);
void fn_7100274b48(UnkNavMesh_l274b48* self);
bool fn_710027d180(UnkNavMesh_l27d180* mesh, const u16* cell, const u8* side, bool forward, u32 flags);
