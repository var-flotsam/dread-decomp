#pragma once

// UnkTU365: functions and globals of this translation unit that other files use (tools/tu_map.py unit 365,
// 0x7100288e2c-0x71002ac2f4). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkCountedRef_l2a6d38.h"
#include "game/UnkPoint_ovb0229.h"
#include "game/UnkSortedList_ovb0229.h"
#include "types.h"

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
extern UnkManager_7100863a8c* g_unk_71726a4788;  // The manager instance.
extern UnkVisitResult_b0040 g_unk_71726a4778;  // The "skip" result.
extern u64 g_unk_71726a4780;  // A guard.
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
void fn_710028e928(UnkNavGenerator_ovb0229* self, u8* region, u8* part_a, u8* part_b);
void fn_71002916e8(UnkNavGenerator_ovb0229* self, u8* region, u8* part, const base::global::CStrId& name, f32 value);
extern char g_unk_7101a20ff0[];
extern char g_unk_7101a21010[];
