#pragma once

// CInputComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1326,
// 0x710087043c-0x71008748b8). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkInputComponentState;
struct UnkWeakTarget;
struct UnkEnergyWaveTargetComp_b49;
struct UnkInputComponent;
// Has the component's input ignored for the id at `arg` (`ignore` set), or no longer for it; `reset` calls
// fn_7100872268 first.
void fn_7100872460(UnkInputComponent* self, bool ignore, bool reset, void* arg);
bool fn_710087238c(UnkInputComponent*);
bool fn_7100872860(UnkEnergyWaveTargetComp_b49* comp, void* link);
void fn_7100872268(UnkInputComponent* self);
void fn_7100872858(void* p, void* q);
extern void* g_unk_7172729910;  // What input listeners register with (base/input/InputListener.h).
// Calls every callback of the deferred set `callbacks` with *arg, then applies the set's pending changes.
void fn_7100874460(void* callbacks, UnkWeakTarget** arg);
void fn_7100872908(void*, void*);
void fn_71008724b4(f32 time, UnkInputComponent* self, void* arg, bool reset);
void fn_7100871d7c(UnkInputComponentState* self);
extern void* g_unk_7101a7a568[];
extern void* g_unk_7101a7a710[];
extern char g_unk_7101a7a730[];
bool fn_71008723f4(void* object, const base::global::CStrId* id);
