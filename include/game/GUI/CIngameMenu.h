#pragma once

// CIngameMenu: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1681,
// 0x7100b2c060-0x7100b31c74). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkIngameMenu;
struct UnkStrIdHandle;
struct UnkStateOwner;
void fn_7100b2eaac(UnkStateOwner*, s32, bool, bool);
void fn_7100b30454(UnkIngameMenu* menu, const UnkStrIdHandle& handle);
void fn_7100b2cc40(UnkStateOwner* self);
extern base::global::CStrId g_unk_7172762fd8 __attribute__((visibility("hidden")));
