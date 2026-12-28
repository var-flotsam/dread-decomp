#pragma once

// CAbilitySpeedBooster: functions and globals of this translation unit that other files use (tools/tu_map.py unit 435,
// 0x710033a318-0x710033fa28). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSpeedBoosterAbility_ovb0088;
struct UnkV4_b47;
struct UnkAbility;
struct UnkSmAbility2_A2_b63;
struct UnkUnit435Self;
void fn_710033cd50(UnkUnit435Self* self, u32 arg);
struct UnkAbility_2f8da8;
const base::global::CStrId& fn_710033b6a4();  // The ability's id.
bool fn_710033c4cc(const UnkAbility_2f8da8* self);  // Whether the ability is in state 6.
bool fn_710033c174(UnkSmAbility2_A2_b63*);
extern char g_unk_7101a239c8[];  // The value holders' vtable.
bool fn_710033cf20(UnkAbility* ability);
extern const u8 g_unk_7101649054[] __attribute__((visibility("hidden")));
extern const UnkV4_b47 g_unk_7101649044 __attribute__((visibility("hidden")));  // the model colour reset
namespace base {
namespace reflection {
struct UnkTunable;
}  // namespace reflection
}  // namespace base
extern base::reflection::UnkTunable g_tunable_ability_speed_booster;  // CTunableAbilitySpeedBooster
extern const u64 g_unk_7101648ff8;
extern const u64 g_unk_7101649028;
extern const u64 g_unk_7101649030;
extern char g_unk_7101a23798[];  // the ability's vtable
extern char g_unk_7101a23a20[];  // the vtable of the state machine at +0x3a8
void fn_710033c350(UnkSpeedBoosterAbility_ovb0088* self);
