#pragma once

// UnkTU1689: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1689,
// 0x7100b37360-0x7100b49730). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkMapMenuController_ovb0203;
struct UnkMapTimersController_b43a3;
struct UnkIdsArraysRecord;
struct UnkIdValuesArray;
struct UnkMapMenuControllerClose;
void fn_7100b3e5ac(UnkMapMenuControllerClose* self, s32 entry, u32 mode);
void fn_7100b48af4(UnkIdValuesArray* self, u32 capacity);
extern void* g_unk_7101a9c8e0[];  // The base's vtable.
extern void* g_unk_7101a9ca40[];
extern void* g_unk_7101a9cb48[];  // The object's vtable.
extern base::global::CStrId g_unk_7172763d98 __attribute__((visibility("hidden")));
extern UnkPropertyEx<> g_unk_71727639d0;
extern void* g_unk_7101a9c888[];  // The vtable of a second class with the pointer and a string id.
void fn_7100b47fb0(UnkIdsArraysRecord* self);
void fn_7100b3feb8(UnkMapTimersController_b43a3* self, s32 mode, bool come_back);
// The marker kinds' names, one per kind.
extern base::global::StrIdBase g_unk_7172763cc8;
extern base::global::StrIdBase g_unk_7172763cd0;
extern base::global::StrIdBase g_unk_7172763cd8;
extern base::global::StrIdBase g_unk_7172763ce0;
extern base::global::StrIdBase g_unk_7172763ce8;
extern base::global::StrIdBase g_unk_7172763cf0;
extern base::global::StrIdBase g_unk_7172763cf8;
extern base::global::StrIdBase g_unk_7172763d00;
extern base::global::StrIdBase g_unk_7172763d08;
void fn_7100b45cf8(UnkMapMenuController_ovb0203* self, f32 a, f32 b, f32 c);
extern base::global::CStrId g_unk_7172763d90[2] __attribute__((visibility("hidden")));
// Changes the marker under the cursor (none for an empty id); `item_index` is the item among those at one place.
struct UnkMapMenuController;
void fn_7100b43b30(UnkMapMenuController* menu, const base::global::CStrId* id, u32 item_index);
