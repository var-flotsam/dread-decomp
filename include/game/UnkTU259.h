#pragma once

// UnkTU259: functions and globals of this translation unit that other files use (tools/tu_map.py unit 259,
// 0x71001c6960-0x71001d948c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkGfx_l1ccdd8;
struct UnkTargetInfo_b0154t;
struct UnkGfxN_b0154;
struct UnkGfxO_b0154;
struct UnkGfxJ_b0154;
struct UnkGfxResolutionScale;
namespace base::core {
class CAsset;
}  // namespace base::core
struct UnkGraphicsSystem;
struct UnkGlobal_710b372a98;
struct UnkMaskedEntry_b67a1;
struct UnkRenderTargetA1;
struct UnkDrawGather259;
void fn_71001cdba4(UnkRenderTargetA1* target, void* block);
void fn_71001cb604(UnkRenderTargetA1* target, u32 a, void* b, void* c, void* d, void* e);
void fn_71001cdd18(UnkRenderTargetA1* target);
void fn_71001cdd70(UnkRenderTargetA1* target);
void fn_71001cdd74(UnkRenderTargetA1* target, void* block);
void fn_71001cde48(UnkRenderTargetA1* target);
// Runs one draw pass (`pass`: 1, 0xe, 0x10, 0x1f, ...); `full` runs the per-object pass. The last
// argument is never read.
void fn_71001cde84(UnkRenderTargetA1* target, u32 pass, bool full, bool unused);
void fn_71001cafa0(UnkGraphicsSystem* self, bool enable, bool refresh, s32 program_key);
void fn_71001cc550(UnkRenderTargetA1* target, u32 a, u32 b, u32 c);
void fn_71001cc570(UnkRenderTargetA1* target);
void fn_71001ce704(UnkRenderTargetA1* target, u32 value);
void fn_71001ced08(UnkRenderTargetA1* target, u8 value);
void fn_71001d0b70(UnkRenderTargetA1* target, void* p, u32 n, s32 a, s32 b);
void fn_71001d0d10(void* self, UnkMaskedEntry_b67a1* entry);
void fn_71001d1e78(UnkRenderTargetA1* target, f32 a, f32 b, f32 c, f32 d);
extern u32 g_unk_716e554938;
extern u32 g_unk_716e554910;
void fn_71001d0638(UnkGlobal_710b372a98* gfx, void* item, void* a, u32 b);
f32 fn_71001d7320(UnkGlobal_710b372a98* self);
void fn_71001cdd6c(UnkRenderTargetA1* target, base::global::CStrId id);
// Registers a texture under a name in the graphics system, which the definition lays out as UnkAssetOwner_l1cae0c.
struct UnkAssetOwner_l1cae0c;
void fn_71001cae0c(UnkAssetOwner_l1cae0c* self, const base::global::CStrId* name, base::core::CAsset* texture, void* a);
struct UnkGraphicsSystem_l1cc608;
bool fn_71001cc608(UnkGraphicsSystem_l1cc608* self, void* program);
void fn_71001c9048(UnkGlobal_710b372a98* self);
extern bool g_unk_7101a1e60c;
extern __attribute__((visibility("hidden"))) UnkGfxResolutionScale g_unk_7101a1e75c;
extern u64 g_unk_716e554928;
extern u64 g_unk_716e554930;
extern bool g_unk_716e595b6c[] __attribute__((visibility("hidden")));
void fn_71001ce148(UnkGfxN_b0154* self);
// Fill the active list of draw entries, sorted by sort codes made anew when the flag is set
// (game/UnkDrawGather259.h).
void fn_71001ce2f0(UnkDrawGather259* self, bool repack);
void fn_71001cf790(UnkDrawGather259* self, bool fromSources);
// Draws the masked draw-list entries (the graphics system as its definition lays it out).
struct UnkGfx_l1ce514;
void fn_71001ce514(UnkGfx_l1ce514* self);
void fn_71001cf9ec(UnkGfxJ_b0154* self);
void fn_71001cfe44(UnkGfxJ_b0154* self);
extern __attribute__((visibility("hidden"))) u8 g_unk_716e595bb8[];
extern f32 g_unk_7101a1e720[] __attribute__((visibility("hidden")));
f32 fn_71001d0a34(UnkRenderTargetA1* target);
f32 fn_71001d0a70(UnkRenderTargetA1* target);
f32 fn_71001d0a7c(UnkRenderTargetA1* target);
bool fn_71001cb51c(UnkRenderTargetA1* target);
bool fn_71001d206c(UnkRenderTargetA1* target);
void fn_71001d44bc(UnkRenderTargetA1* target, void* a);
f32 fn_71001d08f4(void* obj);
struct UnkHandle;
extern UnkHandle* g_unk_716e595ed0;
extern UnkHandle* g_unk_716e595ed8;
extern UnkHandle* g_unk_716e595ee0;
void fn_71001d0ae4(UnkRenderTargetA1* target);
void fn_71001d1880(UnkRenderTargetA1* target, void* p, u32 n, u32 a);
void fn_71001d1ec8(UnkRenderTargetA1* target, f32 value);
extern __attribute__((visibility("hidden"))) u8 g_unk_716e595bf8[];
struct UnkGfxR_b0154;
struct UnkViewport_b0154r;
bool fn_71001d48cc(UnkRenderTargetA1* target, void* program, f32 alpha);
void fn_71001d4dbc(UnkGfxR_b0154* self, void* object, UnkViewport_b0154r* viewport);
f32 fn_71001d0ac0(UnkRenderTargetA1* target);
void fn_71001d1ed0(UnkRenderTargetA1* target, u32 value);
namespace base::math {
struct CVector4D;
}  // namespace base::math
void fn_71001d09a8(UnkRenderTargetA1* target, const base::math::CVector4D& v);
void fn_71001d09b8(UnkRenderTargetA1* target, f32 a, f32 b);
void fn_71001d09d0(UnkRenderTargetA1* target, f32 a);
void fn_71001cb588(UnkGlobal_710b372a98* self);
void fn_71001ccdd8(UnkGfx_l1ccdd8* self);
void fn_71001cf5e4(UnkRenderTargetA1* target, s32 mode);
void fn_71001d09fc(UnkRenderTargetA1* target, u8 value);
void fn_71001d0acc(void* object, f32 value);
extern __attribute__((visibility("hidden"))) bool g_unk_7101a1e838;
extern UnkTargetInfo_b0154t g_unk_716e595ef8;
