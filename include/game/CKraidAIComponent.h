#pragma once

// CKraidAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 921,
// 0x71005fac70-0x71006023bc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkKraidAI_l5f7058;
struct UnkKraidAI_ovb0118;

bool fn_71005ff8c0(base::reflection::ReflectedObject* ai);
extern base::global::CStrId g_unk_71726f3778 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726f3788 __attribute__((visibility("hidden")));
bool fn_71005fdb70(UnkKraidAI_ovb0118* ai);
namespace unk_flag_list {
struct UnkFlagListKey;
}  // namespace unk_flag_list
extern unk_flag_list::UnkFlagListKey g_unk_71726f37a0 __attribute__((visibility("hidden")));
extern void* g_unk_7101a54408[];  // the component's vtable
base::math::Vector3 fn_71005fd8c0(UnkKraidAI_l5f7058* kraid);
