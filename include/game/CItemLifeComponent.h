#pragma once

// CItemLifeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1379,
// 0x71008dff20-0x71008e2d60). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkItemLife_l8e0f30;
struct CBlackboard;
struct UnkItemLifeLists;
struct UnkPowerUpLifeBase_ovb0126;
struct UnkStruct_710024fa0c;
struct UnkStruct_7100233684;
struct UnkProperty;
struct UnkLifeComponent_A5_b71;
struct UnkItemLifeUpdate_ovb0114;
// The update: steps the colour towards its goal and hands it to the target object.
void fn_71008e1174(UnkItemLifeUpdate_ovb0114* self, f32 dt);
void fn_71008e04e8(UnkLifeComponent_A5_b71* self);
void fn_71008e05e8(void* self);
void fn_71008e0adc(UnkPowerUpLifeBase_ovb0126* self, CBlackboard* blackboard);
UnkStruct_710024fa0c* fn_71008e0e54(UnkStruct_7100233684* entity);
void fn_71008e266c(char* self);  // base::refl_StrIdListCtor<..>, instantiated in src/clones (UnkClone_fn_71008e266c).
extern void* g_unk_7101a7f028[];
extern UnkProperty g_unk_7172732320;  // "Dead".
extern UnkProperty g_unk_7172732348;  // "Disabled".
extern UnkItemLifeLists g_unk_7172732378;
void fn_71008e0f30(UnkItemLife_l8e0f30* self);
