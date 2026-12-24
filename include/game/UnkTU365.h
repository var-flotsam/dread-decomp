#pragma once

// UnkTU365: functions and globals of this translation unit that other files use (tools/tu_map.py unit 365,
// 0x7100288e2c-0x71002ac2f4). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkCountedRef_l2a6d38.h"
#include "game/UnkPoint_ovb0229.h"
#include "game/UnkSortedList_ovb0229.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkNavPortal_l2a554c;
struct UnkSegmentList_l293e30;
struct UnkTileOutlineList;
struct UnkWordObject;
struct UnkNavRegions_ovb0229;
struct UnkCollisionObject;
struct UnkListA_l291390;
struct UnkEntry;
struct UnkSegment2D;
struct UnkPolygonArray_l295550;
struct UnkPolygon_l295550;
struct UnkPart_l291390;
struct UnkList_l289ec0;
struct UnkNameRef_l289ec0;
struct UnkObj_l289ec0;
struct UnkNavGenerator_ovb0229;
struct UnkManager_7100863a8c;
struct UnkShapeTester_A5_b68;
struct UnkVisitResult_b0040;
struct UnkAssignedSlot;
struct UnkBreakablePart;
struct UnkBreakableTarget;
struct UnkTracker;
void fn_71002a5d1c(UnkAssignedSlot* self, const UnkAssignedSlot* other);
UnkBreakableTarget** fn_71002a76a4(UnkBreakablePart* part);
UnkTracker* fn_710028aca8(void* link);
extern UnkManager_7100863a8c* g_unk_71726a4788;  // The collision manager.
extern UnkVisitResult_b0040 g_unk_71726a4778;  // A visit result of value 0.
extern u64 g_unk_71726a4780;  // The guard of g_unk_71726a4778.
extern UnkShapeTester_A5_b68* g_unk_71726a47a0;
extern void* g_unk_7101a20ed8[];
extern void* g_unk_7101a20fa8[];
extern char g_unk_7101a20f48[];
extern char g_unk_7101a20f68[];
extern char g_unk_7101a20f88[];

using UnkPoints_ovb0229 = UnkSortedList_ovb0229<UnkPoint_ovb0229>;
void fn_71002a5fe8(UnkPoints_ovb0229* list, const UnkPoint_ovb0229* point, UnkPoints_ovb0229::Node* node_pos);

using UnkKeys_ovb0229 = UnkSortedList_ovb0229<u32>;
void fn_71002a6124(UnkKeys_ovb0229* list, const u32* value, UnkKeys_ovb0229::Node* pos);

// A dictionary of string ids to counted references: grows its arrays to `new_capacity` entries.
using UnkCountedRefArrays_l2a6d38 =
    base::global::CRntSmallDictionary<base::global::CStrId, UnkCountedRef_l2a6d38>;
void fn_71002a6d38(UnkCountedRefArrays_l2a6d38* self, u32 new_capacity);
UnkObj_l289ec0* fn_7100289ec0(UnkList_l289ec0* self, void* owner, const UnkNameRef_l289ec0* ref);
u32 fn_710028e928(UnkNavGenerator_ovb0229* self, u8* region, u8* part_a, u8* part_b);
void fn_71002916e8(UnkNavGenerator_ovb0229* self, u8* region, u8* part, const base::global::CStrId& name, f32 value);
extern char g_unk_7101a20ff0[];
extern char g_unk_7101a21010[];
u8* fn_71002970ec(UnkNavRegions_ovb0229* regions, u32 index);
void fn_710028b724(UnkNavGenerator_ovb0229* self, UnkCollisionObject* entry, UnkListA_l291390* list, void* extra, f32 value);
bool fn_7100293b58(const UnkSegment2D* segment, UnkEntry* entry);
UnkPolygon_l295550* fn_7100295550(UnkPolygonArray_l295550* self, u32 index);
void fn_7100295d28(UnkNoArg, UnkPart_l291390* part, UnkNavRegions_ovb0229* regions);
extern char g_unk_7101a20f00[];
extern void* g_unk_7101a21030[];
extern char g_unk_7101a21080[] __attribute__((visibility("hidden")));
u64 fn_71002a6bdc(u32 value);
// Chains the segments into closed polygons.
void fn_7100293e30(UnkNoArg, const UnkSegmentList_l293e30* input, UnkTileOutlineList* polygons);
void fn_71002a1778(base::global::CRntVector<UnkWordObject>* self, const UnkWordObject* value);
bool fn_71002a554c(const UnkNavPortal_l2a554c* a, const UnkNavPortal_l2a554c* b);
