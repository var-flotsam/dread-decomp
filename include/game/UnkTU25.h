#pragma once

// UnkTU25: functions and globals of this translation unit that other files use (tools/tu_map.py unit 25,
// 0x7100018a44-0x710001f9ac). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkKey_l01a39c;
struct UnkPair_l01a39c;
struct UnkStrIdPathPairVec_b45a1;
struct UnkInlineString;
struct UnkPathPairTemp_b45a1;
UnkPathPairTemp_b45a1 fn_710001ab24(void* path);
void fn_710001e4e8(UnkStrIdPathPairVec_b45a1* self, u32 capacity);
extern base::reflection::CType g_type_base_core_AssetID;
extern char g_unk_7101d4e570[] __attribute__((visibility("hidden")));
UnkPair_l01a39c fn_710001a39c(const UnkKey_l01a39c* key);
