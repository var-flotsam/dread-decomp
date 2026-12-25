#pragma once

// UnkTU2544: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2544,
// 0x7100db464c-0x7100dd1e34). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkBossRush_dccd90;
struct UnkRushRecord_b0195;
struct UnkPropertyName;
struct UnkTunable_71727bd078;
struct UnkRush_b0195;
void fn_7100dcc2cc(UnkRush_b0195* self);
void fn_7100dcc404(UnkRush_b0195* self, bool dread_rush, bool survival, u32 level);
extern UnkTunable_71727bd078 g_unk_71727bd078;  // A tunable of the unit.
extern UnkPropertyName g_unk_71727bd270;
extern UnkPropertyName g_unk_71727bd288;
extern UnkPropertyName g_unk_71727bd2a0;
extern const base::global::CStrId g_unk_71727bdb80 __attribute__((visibility("hidden")));
extern base::global::StrIdBase g_unk_71727bd278;
extern base::global::StrIdBase g_unk_71727bd290;
extern base::global::StrIdBase g_unk_71727bd268;
extern base::global::StrIdBase g_unk_71727bd280;
extern base::global::StrIdBase g_unk_71727bd298;
template <u32 MemberSize>
struct UnkPropertyEx;  // game/UnkTUProperty.h (MemberSize defaults to 0x18)
extern UnkPropertyEx<0x18> g_unk_71727bca40;  // The "BossRushRecord" property.
extern UnkPropertyEx<0x18> g_unk_71727bca80;  // The "DreadRushRecord" property.
extern UnkPropertyEx<0x18> g_unk_71727bcac0;  // The "SurvivalRushRecord" property.
extern UnkPropertyEx<0x18> g_unk_71727bcb00;
namespace unk_static_init {
struct UnkEnumType;  // game_5821e4/UnkStaticInit.h: a reflected enum type object
}
extern unk_static_init::UnkEnumType g_unk_71727bcb40;
extern f32 g_unk_7101aa949c;
extern f32 g_unk_7101aa94a0;
extern f32 g_unk_7101aa94a8;
// Whether the user data has the flag of each rush (boss, dread, survival).
bool fn_7100dc8b88(UnkRush_b0195* self);
bool fn_7100dc8c5c(UnkRush_b0195* self);
bool fn_7100dc8d30(UnkRush_b0195* self);
void fn_7100dcd070(UnkRush_b0195* self);
void fn_7100dcdc18(void* self);
extern base::global::CStrId g_unk_71727bdb88 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71727bdb90 __attribute__((visibility("hidden")));
void fn_7100db8374(UnkRushRecord_b0195* record);
void fn_7100dcb178(UnkRush_b0195* self, u32 level, bool flag);
void fn_7100dcbd88(UnkRush_b0195* self);
extern f32 g_unk_7101aa94a4;
extern void* g_unk_7101aa94b8[];
extern void* g_unk_7101aa9608[];
void fn_7100dcf890(void* self, u32 a, u32 flags);
extern void* g_unk_7101aa9660[];
void fn_7100dccd90(UnkBossRush_dccd90* self);
struct UnkSurvivalConfiguration_b46a3;
void fn_7100dca36c(UnkSurvivalConfiguration_b46a3* self);
extern f32 g_unk_71727bca30;
