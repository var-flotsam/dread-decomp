#pragma once

// UnkTU2661: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2661,
// 0x71010626f0-0x7101073b80). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCutscene_l0694f4;
struct UnkCutscene_l06a57c;
struct UnkAccessPointTarget_ovb0085;
struct UnkSlotOwner_b0181;
struct UnkCutsceneEntry_b0181;
struct UnkCutsceneEntry_A5_b65;
struct UnkCutscene;
struct UnkCutsceneObject_cs;
struct UnkVec3_cs;
u32 fn_7101068c80(UnkCutsceneObject_cs* object, void* entry);
void fn_710106bcfc(UnkCutsceneObject_cs* object, const UnkVec3_cs& pos);
extern void* g_unk_7101cac988[];
void* fn_710106cf74(UnkCutsceneObject_cs* object, const base::global::CStrId* name);
void fn_710106838c(void* p);
void fn_710106b2bc(UnkCutscene* self, f32 frame);
UnkCutsceneEntry_A5_b65* fn_710106b284(void* object, u32 id);
extern void* g_unk_7101cac9b0[];
void fn_71010661a0(UnkSlotOwner_b0181* self, u8* a, u8* b);
void* fn_7101066438(UnkCutsceneEntry_b0181* entry);
bool fn_71010692a0(UnkAccessPointTarget_ovb0085* self, bool flag);
void fn_7101069a6c(UnkCutscene_l0694f4* self, f32 frame, bool a, bool b);
void fn_710106a57c(UnkCutscene_l06a57c* self);
