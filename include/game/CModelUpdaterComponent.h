#pragma once

// CModelUpdaterComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2719,
// 0x710116ed2c-0x7101174bd0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

struct UnkModelPart_l1f48dc;
struct UnkModelUpdater_ovb0032;
struct UnkEntity;
namespace base::math { struct Matrix44; }
struct UnkEnergyWaveFxComp_b49;
struct UnkFlagTarget;
struct UnkGrappleAnswer_b50;
void fn_7101172764(UnkFlagTarget* target, const char* name);
void fn_7101172780(UnkFlagTarget* target, const char* name);
void fn_71011738f8(UnkEnergyWaveFxComp_b49* comp, void* id, u32 flags);
bool fn_710117364c(void* target, const u64* id, UnkGrappleAnswer_b50* out);
bool fn_7101173964(void* self);
extern void* g_unk_7101cb46a0[];
bool fn_71011735e8(UnkEntity* entity, const void* key, base::math::Matrix44* out, u32 flags);
bool fn_7101171a08(UnkModelUpdater_ovb0032* self, const void* path, const base::global::CRntString* extra);
namespace unk_prop { struct UnkProp; }
// The component's property handler (the multi-model updater's handler passes the keys it does not take).
u32 fn_7101171fcc(UnkModelUpdater_ovb0032* self, unk_prop::UnkProp* p);
extern void* g_unk_7101cb4508[];
char* fn_71011729a8(char* p0);
bool fn_7101173914(char* p0, char* p1);
bool fn_71011735d0(UnkModelPart_l1f48dc* part, const u64* id);
char* fn_7101173c48(char* p0, u32 p1);
