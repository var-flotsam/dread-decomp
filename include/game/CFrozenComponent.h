#pragma once

// CFrozenComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1260,
// 0x71007f8310-0x71007fbc58). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct CFrozenComponent2;
struct UnkFrostbiteComponent;
struct UnkFrostbiteRequest;
struct UnkFrozenCtor_l7f8bc0;
bool fn_71007f9f20(void* component);
bool fn_71007f9fd0(UnkFrostbiteComponent* self);
void fn_71007f9428(UnkFrostbiteComponent* self, u32 state);
bool fn_71007f9fb0(UnkFrostbiteComponent* self);
bool fn_71007fb280(UnkFrostbiteComponent* self, UnkFrostbiteRequest* request);
void fn_71007f8bc0(UnkFrozenCtor_l7f8bc0* self);
bool CFrozenComponent_CacheCharClassAndRegisterStates(void* self, void* arg);
void CFrozenComponent_SetBlendLayerNodeWeight(CFrozenComponent2* self, f32 value);
void fn_71007fa130(UnkFrostbiteComponent* self);
extern char g_unk_7172721120[] __attribute__((visibility("hidden")));
extern void* g_unk_7101a743c8[];  // The frozen state machine's vtable.
extern void* g_unk_7101a740d0[];
