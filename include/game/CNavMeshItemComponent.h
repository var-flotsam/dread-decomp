#pragma once

// CNavMeshItemComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1482,
// 0x71009bd8c0-0x71009c53ec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkWaterPlatformNavItem_laa55a4;
struct UnkWaterPlatformSource_laa55a4;
struct UnkNavRefreshList;
struct UnkMapNamedDef_ovb0203;
struct UnkNavMeshNamedDef_b49;
struct UnkSourceDesc;
struct UnkOwner;
struct UnkSource;
struct UnkSourceList;
void fn_71009c0f1c(void* object, u64 id);
void fn_71009c172c(void* self);
void fn_71009bfda8(UnkOwner* self, UnkSource* src);
void fn_71009bffdc(UnkOwner* self, bool arg);
void fn_71009c0974(void*, bool);

// The element at `index`, growing the list when it is growable (base::global::CRntVector::GrowAt).
UnkSource*& fn_71009c0bf0(UnkSourceList* self, u32 index);
extern void* g_unk_7101a889c8[];

// The descriptor whose id fn_71009c28b8 looks for (a global pointer in .bss).
extern __attribute__((visibility("hidden"))) UnkSourceDesc* g_unk_717273ee10;

extern void* g_unk_7101a887d0[];  // The component's vtable (the second one at +0x198).
extern void* g_unk_7101a88970[];
extern UnkNavMeshNamedDef_b49 g_unk_717273e3e0;
extern UnkMapNamedDef_ovb0203 g_unk_717273e258;

namespace unk_static_init {
struct UnkEnumType;
}
// The reflected enum type of the enabled occluder colliders map (TEnabledOccluderCollidersMap).
extern unk_static_init::UnkEnumType g_unk_717273e7f0;
base::reflection::ReflectedObject* fn_71009c0e24(void* owner, u64 id);
extern UnkPropertyEx<> g_unk_717273e210;
// An array of entries, each holding the object to refresh at +0x10.
UnkNavRefreshList* fn_71009c0ba4();
UnkWaterPlatformSource_laa55a4* fn_71009c0bbc(UnkWaterPlatformNavItem_laa55a4* self, u32 index);
