#pragma once

// CInventoryComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2710,
// 0x710113f978-0x7101149edc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkRecord_7101147868.h"
#include "types.h"

struct UnkInventory_7101147868;
struct UnkInventory;
class CGameBBPropID;
struct UnkObject_7101141558;
struct UnkStrIdHandle;
void CInventoryComponent_DeleteAndClearItemAmounts(UnkObject_7101141558*);
void fn_71011437bc(void* service, const UnkStrIdHandle& handle);
extern void* g_unk_7101cb33c8[];  // The class's vtable.
extern u64 g_unk_7172a092b0 __attribute__((visibility("hidden")));
f32 fn_7101142928(UnkInventory*, const CGameBBPropID&);
void fn_7101142a28(UnkInventory* inventory, const CGameBBPropID& item, f32 amount, bool a, bool b, bool c, f32 extra);
bool fn_71011428bc(UnkInventory* inventory, const CGameBBPropID& item);
extern base::global::CStrId g_unk_7172a092b8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092c0 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092c8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092d0 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092d8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092e0 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092e8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092f0 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a092f8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09300 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09308 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09310 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09318 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09320 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09328 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09330 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09338 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09340 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09348 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09350 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09358 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09360 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09368 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09378 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a09380 __attribute__((visibility("hidden")));
s32 fn_71011442a0(UnkInventory* inventory, const CGameBBPropID& item, s32 flag);
f32 fn_7101142988(UnkInventory* inventory, const CGameBBPropID& item, f32 fallback);
void fn_71011406b4(UnkInventory* inventory, const CGameBBPropID& item, s32 amount, bool a, bool b, bool c, f32 extra);
void fn_7101148b6c(UnkInventory_7101147868* self, base::global::CRntVector<UnkRecord_7101147868>* records);
extern base::global::CStrId g_unk_7172a093a8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a093b0 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a093b8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a093c0 __attribute__((visibility("hidden")));
