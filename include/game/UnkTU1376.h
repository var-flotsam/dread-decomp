#pragma once

// UnkTU1376: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1376,
// 0x71008cac70-0x71008db1d8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkStruct_7172731404;
struct UnkDoorActor_l8da2e4;
struct UnkDoorLife_l8da2e4;
struct UnkDoorLife_l8d0250;
struct UnkDoor_b0251;
struct UnkTimelineUserA5_b61;
struct UnkStruct_7172731438;
struct UnkStruct_71727313d4;
struct UnkStruct_71727313a4;
struct UnkProperty;
struct UnkDoorLife;
struct UnkDoorLifeA5_b61;
struct UnkDoorLife_b44a2;
struct UnkDoorLock;
struct UnkUnit2186Object;
struct UnkDoorShieldLife6_ovb0001;
bool OpenDoorUnlessOpen(void*);
// Sets (or clears) the owner's flag named `name`, or every listed flag whose name contains it unless `exact`;
// whether one was set.
bool fn_71008d0a08(UnkDoorShieldLife6_ovb0001* self, const void* name, bool set, bool exact);
void* fn_71008d89b0(void* owner);
bool fn_71008d498c(UnkDoorLife_b44a2* self, bool open, bool forced, bool always_send);
UnkUnit2186Object* fn_71008d5d2c(void* owner);
void DisableDoorVignettesAndNotifyDoorOpened(UnkDoorLock* door);
void fn_71008d0c24(UnkDoorLifeA5_b61* self, f32 target, f32 speed);
bool IsPlayerOutsideDoorBounds(UnkDoorLife* self);
extern UnkProperty g_unk_7172731160;
extern UnkProperty g_unk_7172731110;  // "StayOpened".
extern UnkProperty g_unk_71727310c0;
extern UnkProperty g_unk_71727310e8;  // "Disabled".
extern UnkProperty g_unk_7172731138;  // "ChangeWhenVisible".
extern UnkProperty g_unk_7172731188;  // "ControlledByUsable".
bool fn_71008d586c(UnkDoorLock*, bool, bool, base::global::CStrId*);
bool fn_71008d564c(UnkDoorLock* door, u32 value, const base::global::CStrId* id);
extern UnkStruct_71727313a4 g_unk_71727313a4;
extern UnkStruct_71727313d4 g_unk_71727313d4;
void fn_71008d2c28(UnkTimelineUserA5_b61* self, const u64* key);
// The door events: opened (+0x0) and registered (+0x80).
extern UnkStruct_7172731438 g_unk_7172731438;
void fn_71008d1944(UnkDoor_b0251* self, bool on);
// The key the door's light colour is set under (fn_71008e7e98); read by both of this unit's light resets.
extern u64 g_unk_710164b098 __attribute__((visibility("hidden")));
void fn_71008d07f8(UnkDoorLife_l8d0250* self);
bool fn_71008d5e08(UnkDoorLock* lock);
extern const u64 g_unk_7172731788 __attribute__((visibility("hidden")));
extern void* g_unk_7101a7e840[];
extern void* g_unk_7101a7ebb8[];
bool fn_71008d0db4(UnkDoorLife_l8d0250* self);
extern UnkProperty g_unk_71727311d8;
void fn_71008d0740(UnkDoorLife_b44a2* self, bool add, base::global::CStrId* key);
bool fn_71008d4e14(UnkDoorLife_b44a2* self);
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_7172731778[2];
bool fn_71008d1e10(UnkDoorLock* door);
bool fn_71008d5e28(UnkDoorLock* door);
extern UnkStruct_7172731404 g_unk_7172731404;
bool fn_71008da2e4(UnkDoorLife_l8da2e4* self, UnkDoorActor_l8da2e4* actor);
extern void* g_unk_7101a7eae0[];
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_7172731720;
