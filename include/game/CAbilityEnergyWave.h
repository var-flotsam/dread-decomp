#pragma once

// CAbilityEnergyWave: functions and globals of this translation unit that other files use (tools/tu_map.py unit 429,
// 0x71002fd4b0-0x7100306910). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkStrIdHandle;
struct CAbilityComponent;
struct CAbility;  // game/CAbilityLayout.h
struct CAbilityComponent;  // game/CAbilityLayout.h
struct WeakHandle;
struct UnkWeakTarget;
struct UnkEmmyRegistry_b55;
struct UnkAbility;
struct UnkAbilitySet;
struct UnkHitFlags_b152;
struct UnkScriptCaller;
bool fn_7100305088(UnkScriptCaller* self, const char* name, const char* fmt, ...);
void fn_71002fda50(CAbilityComponent* self, bool all, bool force_off);
UnkAbility* fn_71003013ec(UnkAbilitySet* set, const base::global::CStrId& id);
UnkAbility* fn_71003012f8(UnkAbilitySet* set, const base::global::CStrId& id);
void fn_71002fe318(CAbilityComponent* self);
// Takes the amount, or what is left if that is less, from the special energy component (+0xe8's target).
void fn_710030171c(CAbilityComponent* self, f32 amount);
// Tells every ability of the component but `except` in state 3 or more about `except` (vtable slot 0x138).
void fn_71003020f0(CAbilityComponent* self, CAbility* except);
UnkHitFlags_b152 fn_7100301c0c(void*, void*, void*);
extern void* g_unk_71726af0b0;  // The shot manager (built by fn_7100ed4454).
extern UnkEmmyRegistry_b55* g_unk_71726af0a8;
extern void* g_unk_7101a22858[];
extern void* g_unk_7101a22878[];
UnkWeakTarget* fn_7100302014(void* owner);
UnkWeakTarget* fn_7100303054(void* owner);  // The owner's CSpecialEnergyComponent, or null.
// Points the handle in `holder` at the weak handle of that component, unless it still has a target.
void fn_71002fd814(void* owner, WeakHandle** holder);
// The ability's tunables (CAbilityEnergyWave::CTunableAbilityEnergyWave).
struct UnkTunableValue_ovb0262g;
extern UnkTunableValue_ovb0262g g_tunable_ability_energy_wave;
void fn_71002fe5f8(CAbilityComponent* self, f32 dt);
void* fn_7100300bd0(void*, u32);
// A key the component's code passes to fn_71011738f8: with true in fn_7100301ac8, with false when it resets.
extern char g_unk_7101648d28[];
// The timeline key that selecting an ability (fn_71003010e0) can play on the component's owner.
extern const u64 g_unk_7101648d18;
extern void* g_unk_7101a22898[];  // CAbilityEnergyWave's vtable
void fn_7100301860(CAbilityComponent* self, const UnkStrIdHandle& handle);
struct CAbilityEnergyWave;  // game/CAbilityLayout.h
// Switches the wave's three effects off, fades out what its handle holds and clears the handle. The tag and
// the flag are not read.
void fn_71003053c4(CAbilityEnergyWave* self, UnkNoArg, bool);
// Blocks the component's abilities for `blocked_time` seconds; not above 0, for none.
void fn_7100301a08(CAbilityComponent* self, f32 blocked_time);
void fn_7100302180(CAbilityComponent* self);
