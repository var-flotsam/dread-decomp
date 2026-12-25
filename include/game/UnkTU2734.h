#pragma once

// UnkTU2734: functions of this translation unit that other files call (tools/tu_map.py unit 2734,
// 0x710119d484-0x710119ea2c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "reflected/base/core/CAsset.h"
#include "types.h"

struct UnkObjectSet;
struct UnkSetObject;
struct UnkSubAreaGuiCache;
struct UnkSweepEntry_b49;
struct UnkSweepList_b49;
struct UnkSweepNode_b49;
struct UnkUnusedArg_b49;
bool fn_710119d5f0(UnkUnusedArg_b49, UnkSweepEntry_b49* entry, bool flag);
UnkSweepNode_b49* fn_710119d7e4(UnkSweepList_b49* self, UnkSweepNode_b49* node);
s32 fn_710119db04(UnkSubAreaGuiCache* self, const base::global::CStrId* name);
bool fn_710119dc88(UnkSubAreaGuiCache* self, void* actor, bool flag);
bool fn_710119daa0(UnkObjectSet* self, UnkSetObject* const* object);
void fn_710119dff8(UnkSubAreaGuiCache* self, base::core::CAsset* def, bool flag);
