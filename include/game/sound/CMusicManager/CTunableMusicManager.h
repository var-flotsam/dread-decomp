#pragma once

// CTunableMusicManager: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2637,
// 0x7100fd1c7c-0x7100fdeaa4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMusicSlots_b0019;
struct UnkMusicManager;
struct UnkMusicRequest;
struct UnkMusicKind_l08cdc0;
struct UnkMusicRequest_l08cdc0;
struct UnkTuneMgrView_b0019;
struct UnkMusicMode;
struct UnkArray_fdd2b4;
struct UnkMask;
struct UnkMgr_0xf18;
struct UnkMusicMgr_b0019;
struct UnkNode_0x68;
struct UnkRequest;
struct UnkRequest_7100fd16ec;
struct UnkMusicSlotOwner_fd8720;
// Applies `kind` under `mask` over `time` to every slot.
void fn_7100fd7b44(UnkMusicMgr_b0019* self, UnkMask kind, UnkMask mask, f32 time);
void fn_7100fdb9e0(UnkMgr_0xf18* manager, u32 kind, bool force, f32 a, f32 delay);
void fn_7100fd7af8(void* manager, f32 level, f32 time);
void fn_7100fdcf2c(void* manager, u32 slot, bool active, f32 time);
f32 fn_7100fd7b3c(void* manager);
void fn_7100fd7c3c(UnkMgr_0xf18*, u32, UnkRequest_7100fd16ec*, f32, UnkMask, UnkMask);
void fn_7100fde4d8(UnkArray_fdd2b4*, u32);
// Stops every active entry of slot `index` and empties it.
void fn_7100fd8720(UnkMusicSlotOwner_fd8720* self, u32 index);
void fn_7100fde6c4(UnkNode_0x68*);  // A node's destructor.
bool fn_7100fd90d8(f32 a, f32 b, void* music, const base::global::CRntString* name, u32 c, const UnkMusicMode* d, u32 e, u32 f, void* g);
bool fn_7100fd76d4(void* manager, const base::global::CRntString* name);
extern char g_unk_7101cac1e0[];
f32 fn_7100fdc468(UnkTuneMgrView_b0019* manager, const u64* path);

// Applies `kind` under `mask` over `time` to every slot whose music is `name` (its key compared).
void fn_7100fd82dc(UnkMusicMgr_b0019* self, const base::global::CRntString* name, UnkMask kind, UnkMask mask,
                   f32 time);
bool fn_7100fd6f74(void* music, const base::global::CRntString* name, const u32* mask);
void fn_7100fdbd84(UnkMgr_0xf18* self, u32 flag);
struct UnkMusicRequest_lfd54c4;
void fn_7100fd54c4(void* manager, s32 slot, UnkMusicRequest_lfd54c4& request, UnkMusicKind_l08cdc0 kind);
// Fills the two requests a music id stands for.
void fn_7100fd73a4(UnkMusicManager* self, const base::global::CStrId* id, UnkMusicRequest* first, UnkMusicRequest* second);
bool fn_7100fd63b0(UnkMusicManager* self, u32 index, bool flag);
void fn_7100fd5d7c(UnkMusicSlots_b0019* self, u32 index, const u64* id);
