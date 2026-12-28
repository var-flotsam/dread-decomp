#pragma once

// SGUISoundEventsSelector: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2625,
// 0x7100fc87ec-0x7100fcd378). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "types.h"

struct UnkStateKey;

extern void* g_unk_7101cabad0[];  // The base class's vtable.
extern void* g_unk_7101caba40[];  // The selector's vtable.

struct UnkStateSink;  // The owner of the GUI's sound selector (g_unk_717275c380).
struct UnkStateKey;   // What names the event: the callers pass the address of a reflected type object.
extern UnkStateKey g_unk_71729f0188;  // The focus sound's event.
// Plays the sound the selector picks for the event `key` names, for the object `state`; the empty handle
// (no reference, serial -1) when it picks none.
base::snd::SoundHandle fn_7100fc9d78(UnkStateSink* sink, UnkStateKey* key, void* state);
namespace unk_static_init {
struct UnkEnumType;  // game_5821e4/UnkStaticInit.h: a reflected enum type object
}  // namespace unk_static_init
extern unk_static_init::UnkEnumType g_unk_71729f02b0;  // The HUD ammo counters' fill sound event.
// Sound events the menus play (the unit's statics, built by fn_7100fcbf50).
extern unk_static_init::UnkEnumType g_unk_71729f01a0;
extern unk_static_init::UnkEnumType g_unk_71729f01a8;
extern unk_static_init::UnkEnumType g_unk_71729f01b0;
extern unk_static_init::UnkEnumType g_unk_71729f01d0;
extern unk_static_init::UnkEnumType g_unk_71729f01e8;  // The "OnDeleteGame" sound event.
extern unk_static_init::UnkEnumType g_unk_71729f01f0;  // A profile button's sound event: an empty slot.
extern unk_static_init::UnkEnumType g_unk_71729f01f8;  // A profile button's sound event: a used slot.
extern unk_static_init::UnkEnumType g_unk_71729f0200;  // The map menu's zoom sound event.
extern unk_static_init::UnkEnumType g_unk_71729f0208;  // The map menu's scroll sound event.
extern unk_static_init::UnkEnumType g_unk_71729f0228;
extern unk_static_init::UnkEnumType g_unk_71729f0240;
extern unk_static_init::UnkEnumType g_unk_71729f0278;
extern unk_static_init::UnkEnumType g_unk_71729f0248;  // The global map's open sound event.
extern unk_static_init::UnkEnumType g_unk_71729f0298;  // The gamma slider's sound event.
extern UnkStateKey g_unk_71729f0178;
extern UnkStateKey g_unk_71729f0180;
extern void* g_unk_7101caba70[];  // the sound list's vtable group (two address points)
namespace unk_static_init {
struct UnkEnumType;
}
extern unk_static_init::UnkEnumType g_unk_71729f02a0;
void fn_7100fca440(char* p0);
