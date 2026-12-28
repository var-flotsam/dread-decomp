#pragma once

// CCutsceneComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1208,
// 0x71007a11ec-0x71007ae904). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkCutsceneOwner_A5_b69;
struct UnkSideFound_b49;
struct UnkTriggerListElement;
struct UnkElem_0x88;
struct UnkCutsceneEntry_A5_b68;
struct UnkCutsceneComponent_b49a3;
// Loads the component's pack when it holds none (src/game/CCutsceneComponent/CCutsceneComponent_LoadPack_l7a6758.cpp).
void fn_71007a6758(UnkCutsceneComponent_b49a3* self);
void fn_71007a8280(void* object);
void fn_71007a8eec(void* self);
void fn_71007abba4(UnkCutsceneEntry_A5_b68* dst, UnkCutsceneEntry_A5_b68* src);
extern base::reflection::CType g_unk_7172719170;
UnkElem_0x88& fn_71007a6b58(base::global::CRntVector<UnkElem_0x88>* v, u32 index);
void fn_71007a8db0(UnkElem_0x88* elem);
const base::reflection::CType* fn_71007adf30();
UnkTriggerListElement** fn_71007a804c(void* list, u32 index);
extern void* g_unk_7101a6ff40[];
extern char g_unk_7101a70078[];
void fn_71007aa604(void* component);
void fn_71007a9268(UnkSideFound_b49* found, void* object);
bool fn_71007aa610(void* self);
void fn_71007a95f8(UnkCutsceneOwner_A5_b69* self, u32 index, bool a, bool b, bool c);
