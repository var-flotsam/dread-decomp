#pragma once

// CRumbleComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1500,
// 0x71009d9dc0-0x71009dc3bc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHandle.h"
#include "base/global/CStrId.h"
#include "game/UnkHandle.h"
#include "game/UnkHyperBeamEffectHandle.h"
#include "types.h"

struct UnkRumbleRecords;
struct UnkHyperBeamEffectDesc;
struct UnkRumbleDesc_l9dae9c;
struct UnkSoundDef;
struct CRumbleComponent;
struct UnkRumbleParams;
// Starts a rumble and returns its handle (two words, in registers). Every caller passes a third flag that the
// function does not read.
UnkHandle fn_71009dacbc(CRumbleComponent* self, const UnkRumbleParams* params, bool a, bool b, bool unused);
UnkHyperBeamEffectHandle fn_71009da8f4(CRumbleComponent* self, const UnkHyperBeamEffectDesc* desc, const base::global::CStrId* name, bool a, bool b, u32 c);
void fn_71009dae9c(void* self, UnkSoundDef* def, f32* scales, u32 index, UnkRumbleDesc_l9dae9c* out);
void fn_71009dbdb8(UnkRumbleRecords* self, u32 count);
