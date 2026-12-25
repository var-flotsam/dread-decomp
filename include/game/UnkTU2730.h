#pragma once

// UnkTU2730: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2730,
// 0x7101196284-0x710119acb0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/global/CFilePathStrId.h"
#include "base/UnkNoArg.h"
#include "game/UnkPackRef_b0163.h"
#include "types.h"

struct UnkPackManager_b0163;
struct UnkOwner_b0188;
struct UnkObj_710119770c;
struct UnkGameManagerNamedDef;
struct UnkCallback_kr;
struct UnkCutsceneManager;
// Lists the cutscenes not played yet (game/UnkCutsceneManager.h), from the blackboard's played flags.
void fn_7101198978(UnkCutsceneManager* self);
bool fn_7101196fd8(void*);
bool fn_7101198688(void* gui);
void fn_71011995c0(void* owner, const UnkCallback_kr& callback);
void fn_7101199818(void* manager, void* component);
void fn_71011994e0(void* root, bool value);
void fn_7101199ac4(void* gui, void* target, const u32* mask, f32 a, f32 b);
extern UnkGameManagerNamedDef g_unk_7172a0bb10;  // The definition the cutscene's sub-id is read under.
void fn_71011986c8(void* manager, const base::global::CStrId* actor, bool visible, bool flag);
extern base::global::CStrId g_unk_7172a0bc98;
void fn_7101198450(void* gui, base::reflection::ReflectedObject* entity);
u32 fn_71011986e0(void* manager, const base::global::CFilePathStrId* path);
void fn_71011991c4(void* gui, base::reflection::ReflectedObject* entity);
u32 fn_710119882c(void* manager, const base::global::CFilePathStrId* path);
void* fn_71011986a8(void* gui, const base::global::CStrId* id);
void fn_710119780c(UnkObj_710119770c* self, const base::global::CStrId& id);
// Tells the GUI root about a file-path id.
void fn_710119a110(void* root, const base::UnkStrIdMemberOf<g_file_path_pool>* id);
void fn_7101196bf4(UnkOwner_b0188* self, bool release);
void fn_7101198e88(UnkNoArg, u32 from_index, u32 replacement, u32 to_index, u32 match);
UnkPackRef_b0163 fn_7101199f08(UnkPackManager_b0163* self, const base::global::CFilePathStrId& path);
void fn_7101198c0c(void* gui);
void fn_7101199544(void* gui, u32 id, void* target);
