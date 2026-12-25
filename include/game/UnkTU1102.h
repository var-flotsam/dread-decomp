#pragma once

// UnkTU1102: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1102,
// 0x71006e5f24-0x71006ebf9c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/CountedRef.h"
#include "types.h"

struct UnkXParasiteKeyed_8208;
struct UnkTgmRefVector_b205;
struct UnkRefPtrList_b50;
struct UnkActor;
struct UnkXParasiteAI;
struct UnkXParasiteMode_A3_b75;
void fn_71006e9384(UnkXParasiteAI* self, const UnkXParasiteMode_A3_b75* mode);
void* fn_71006eb114(void* owner);  // refl_FindTyped of "SMARTOBJECT".
void fn_71006e892c(UnkXParasiteAI* self);
void fn_71006ea3fc(UnkXParasiteAI* self, bool flag);
void* fn_71006eb1f0(void* h);
void fn_71006ea824(UnkXParasiteAI* self, UnkActor* target);
void fn_71006e9fcc(UnkXParasiteAI* self, UnkActor* target);  // src/game/UnkTU1102/UnkTU1102_Parasite_ovb0252.cpp
extern base::global::CStrId g_unk_717270b8e0 __attribute__((visibility("hidden")));
// Another copy of the handle assignment (base/CountedRef.h), the one this unit's callback sets use.
base::CountedRef* fn_71006eb8cc(base::CountedRef* self, const base::CountedRef* other);
void fn_71006ebe54(UnkRefPtrList_b50* list, u32 capacity);
UnkTgmRefVector_b205* fn_71006e9fb4();
extern void* g_unk_7101a6a1c8[];
void fn_71006e808c(UnkXParasiteAI* self);
extern UnkXParasiteKeyed_8208* g_unk_717270b910[2] __attribute__((visibility("hidden")));
void fn_71006e9778(UnkXParasiteAI* self, const s32* state, f32 time);
void fn_71006ea584(UnkXParasiteAI* self, void* inner);
