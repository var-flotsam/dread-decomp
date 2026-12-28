#pragma once

// CExplosionGfx: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2552,
// 0x7100dded9c-0x7100de277c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "base/reflection/TypeObject.h"
#include "game/CExplosionGfxLayout.h"
#include "base/math/Vector3.h"
#include "types.h"

struct CExplosionGfx;
struct UnkExplosionTarget;
struct UnkReflType;
struct UnkTUHeader;

void fn_7100ddef54();
void fn_7100de1b0c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100de1b18(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727be380;
extern char g_unk_71727be381;
extern char g_unk_71727be4a0;
extern char g_unk_71727be4e8;
UnkReflType* fn_7100dded9c();
UnkReflType* fn_7100ddee78();
extern UnkTUHeader g_unk_71727be710 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_71727be730 __attribute__((visibility("hidden")));
template <> UnkReflType base::reflection::TypeObject<CExplosionGfx::ETransitionOperationMode, UnkReflType>::object asm("g_unk_71727be388");
extern base::reflection::TypeConverter g_unk_71727be4a8;
extern base::reflection::TypeConverter g_unk_71727be4c8;
void fn_7100ddf1c0(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
// Spawns the explosion at a target (a shot effect slot, game/CShotManager/UnkShotEffect_b0011.h): the main burst,
// then uAmount - 1 more (src/game/CExplosionGfx.cpp).
void fn_7100de08f0(CExplosionGfx* self, UnkExplosionTarget* target);
// The largest of fLength and the two vRandomDelay bounds, never below zero.
f32 CExplosionGfx_GetMaxOfLengthAndRandomDelay(const CExplosionGfx* self);
extern char g_unk_7101aa9988[];
void fn_7100de0cb0(CExplosionGfx* self, UnkExplosionTarget* target, const base::math::Vector3* pos, const base::math::Vector3* scale, bool delayed);
