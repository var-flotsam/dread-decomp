#pragma once

// CCharClassEventScenarioComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1251,
// 0x71007dff10-0x71007e5b64). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkScenarioTimer_ovb0097;
struct UnkGroups_l7e1730;
struct UnkEventScenario_l7e2a88;
struct UnkScenarioIdList_ovb0097;
struct UnkObj_71007e44b8;
struct UnkStruct_71007e44b8;
struct UnkProperty;
struct UnkEventScenario_b49a2;
struct UnkWeakTarget;
UnkWeakTarget* fn_71007e4924(void* owner);
void fn_71007e2ecc(UnkEventScenario_b49a2* self, u32 mode, bool force, f32 phase, f32 phase_range,
                   f32 time_min, f32 time_max);
extern UnkProperty g_unk_717271f350;
UnkObj_71007e44b8* fn_71007e44b8(UnkStruct_71007e44b8* self, void* owner, const base::global::CStrId* name, u32 index);
extern void* g_unk_7101a73408[];
void fn_71007e572c(UnkScenarioIdList_ovb0097* self, u32 n);
void fn_71007e35fc(UnkEventScenario_l7e2a88* self, f32 time);
UnkScenarioTimer_ovb0097& fn_71007e45dc(base::global::CRntVector<UnkScenarioTimer_ovb0097>* self, u32 index);
u32* fn_71007e47d4(void* self, u32 index);
void fn_71007e58a0(base::global::CRntVector<UnkGroups_l7e1730>* self, u32 n);  // Sets the count.
