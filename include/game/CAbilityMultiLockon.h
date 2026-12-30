#pragma once

// CAbilityMultiLockon: functions and globals of this translation unit that other files use (tools/tu_map.py unit 431,
// 0x71003162a8-0x710031d888). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkWeakTarget;
struct UnkLockOnTarget_A5_b68;
struct UnkMultiLockon_ovb0092;

const base::global::CStrId& fn_71003182d8();  // The ability's id.
extern char g_unk_7101a22fe8[];
extern UnkTunable g_tunable_ability_multi_lockon;
extern void* g_unk_7101a22db8[];  // CAbilityMultiLockon's vtable
extern void* g_unk_7101a23040[];  // the vtable of the member at +0x3f0
void fn_710031c208(UnkMultiLockon_ovb0092*);
extern const base::global::CStrId g_unk_71726af978 __attribute__((visibility("hidden")));
UnkLockOnTarget_A5_b68* fn_710031ca1c(u64 key);
extern void* g_unk_7101a23080[];
UnkWeakTarget* fn_710031cd8c(UnkWeakTarget* target);
