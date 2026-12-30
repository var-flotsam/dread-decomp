#pragma once

// UnkTU2506: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2506,
// 0x7100d46804-0x7100d4bbfc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkGroupArray_ovb0244;
struct UnkRefCountedU_ovb0244;
struct UnkHandleGroup_ld4ae50;
// The array of handle groups, keyed by handle.
using UnkHandleGroupArray_ld4ae50 = base::global::CRntSmallDictionary<UnkRefCountedU_ovb0244*, UnkHandleGroup_ld4ae50>;
// Reserves room for capacity groups.
void fn_7100d4ae50(UnkHandleGroupArray_ld4ae50* self, u32 capacity);
struct UnkCollisionObject;
struct UnkManager_7100863a8c;
struct UnkStruct_71007e44b8;
struct UnkTU2506Owner_ld46ca0;
struct UnkCollider_ld46ca0;

extern char g_unk_7101aa87e8[];
void fn_7100d46c60(UnkManager_7100863a8c* self, UnkCollisionObject* entry);
void fn_7100d476e4(UnkManager_7100863a8c* self, void* obj);
void* fn_7100d475ec(UnkStruct_71007e44b8* self, const base::global::CStrId* name, u32 flag);
void fn_7100d46804(UnkManager_7100863a8c* self);
void fn_7100d4b0f4(UnkGroupArray_ovb0244* self, u32 capacity);
char* fn_7100d4b2fc(char* p0, char* p1);
// Detaches a collider group from the owner before its entry is released.
void fn_7100d47038(UnkTU2506Owner_ld46ca0* self, UnkCollider_ld46ca0* collider);
struct UnkBounds_ld47a40;
struct UnkShape_ld47a40;
struct UnkShapeGroups_ld47a40;
struct UnkWorld_ld47a40;
// Runs the pair test of a shape against every other shape.
void fn_7100d497b0(UnkWorld_ld47a40* self, UnkShapeGroups_ld47a40* groups, f32 time, UnkShape_ld47a40* shape, u16 flags,
                   u32 layers, u32 value, const UnkBounds_ld47a40* bounds);
