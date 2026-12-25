#pragma once

// CActorComponent: functions of this translation unit that other files call (tools/tu_map.py unit 342,
// 0x710024e2e8-0x7100252568). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/reflection/CClass.h"
#include "game/CSpawnPointComponent.h"
#include "types.h"

struct UnkGameManagerIdList;
struct UnkSelf_cu41;
struct UnkPickableItem_A4_b76;
struct UnkBaseComponent;
struct UnkActivatable_b48;
struct UnkLightingComponent3;
struct UnkSmBase_b60;
struct UnkStruct_710024fa0c;
void fn_710024fa0c(UnkStruct_710024fa0c*, bool);  // Enables or disables the component.
bool fn_710024fbc8(void*);
bool fn_710024fb2c(UnkActivatable_b48* self);
void fn_710024f910(UnkLightingComponent3* self);  // Derived classes call it as their base's destructor body.
void fn_710024fb24(void*);
void fn_710024fc08();
void fn_710024facc(UnkSmBase_b60*);
void fn_710024f6d4(UnkBaseComponent* self);
void fn_710024fb28(UnkBaseComponent* self);  // The actor component's base step.
void fn_710024fc0c(UnkPickableItem_A4_b76* self, base::global::CRntFile* file);
void fn_710024fad0(UnkSelf_cu41* self);
base::reflection::ReflectedObject* fn_710024e2e8(UnkGameManagerIdList* list, void* key);
void fn_710024fb64(CSpawnPointComponent* self, f32 time);
