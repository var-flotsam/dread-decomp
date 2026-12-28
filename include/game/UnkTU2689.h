#pragma once

// UnkTU2689: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2689,
// 0x71010d4ac0-0x71010def48). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkPlayerMovementD_b0204;
struct UnkMoveCopy_b0204;
struct UnkMoveSource_b0204;

namespace base::reflection {
struct UnkTunable;
}
extern base::reflection::UnkTunable g_tunable_player_movement;  // CPlayerMovement's tunable.

struct UnkMorphBallMovement_01d8;
struct UnkForcedMovementTarget_A5_b68;
struct UnkHitInfo_b152;
struct UnkMorphBallMovement_b49a4;
struct UnkMove_b152;
struct UnkPlayerMovementCache;
void fn_71010db850(UnkForcedMovementTarget_A5_b68* p, void* q);
void* fn_71010d7aac(UnkPlayerMovementCache* self);
void CPlayerMovement_Reset(UnkMorphBallMovement_b49a4* self, u32);
bool fn_71010d9638(UnkMove_b152* self, UnkHitInfo_b152* hit, u64* out);
void fn_71010db848(UnkForcedMovementTarget_A5_b68* self, const base::global::CStrId* name, const void* params);
void fn_71010d7874(void* p);
f32 fn_71010d6858();
void fn_71010d7b28(UnkMorphBallMovement_01d8* self, f32 dt);
void* fn_71010d7a6c(UnkPlayerMovementCache* self);
void fn_71010da468(UnkMoveCopy_b0204* self, UnkMoveSource_b0204* source);
extern base::global::CStrId g_unk_7172a03e18 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172a03e40 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164cef8;  // reached through the GOT
extern const u64 g_unk_710164cf00;  // reached through the GOT
void fn_71010d7d0c(UnkPlayerMovementD_b0204* self, u32 kind);
void fn_71010d80e8(UnkPlayerMovementD_b0204* self, u32 kind);
void fn_71010d9f88(UnkPlayerMovementD_b0204* self);
void fn_71010da220(UnkPlayerMovementD_b0204* self, f32 a, f32 b, f32 c);
extern const base::reflection::CClass g_unk_7172a03fd0 __attribute__((visibility("hidden")));
