#pragma once

// CEmmyGrabSamusAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 800,
// 0x7100504d5c-0x7100511964). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkVec3Bits.h"
#include "types.h"

struct UnkColorIn_710050f26c;
struct UnkColor_710050f26c;
struct UnkEmmyGrabAttack_A3_b67;
struct UnkGrabArg_b61;
struct UnkGrabAttack_A3_b68;
struct UnkGrabAttack_b58a3;
struct UnkGrabAttack_b59a3;
struct UnkGrabFx4_b61;
struct UnkGrabInputArg_b61;
struct UnkGrabId_b59a3;
struct UnkInlineStr50;
struct UnkSelf;
struct UnkSelf_710050ccc8;
struct UnkStrId_71005077f8;
struct UnkStruct_71005077f8;
struct UnkStruct_710050f26c;
void fn_710050f26c(UnkStruct_710050f26c* self, f32 time, const UnkColorIn_710050f26c* color, f32 time2, const UnkColor_710050f26c* color2, f32 offset);
void fn_71005068c8(UnkEmmyGrabAttack_A3_b67* self, f32 a, f32 b, f32 c, bool d, bool e);
UnkStrId_71005077f8 CEmmyGrabSamusAttack_BuildAnimationIdForKind(UnkStruct_71005077f8* self, u32 kind);
void fn_7100507d24(UnkGrabAttack_b58a3* self);
bool fn_710050a500(UnkGrabAttack_b59a3* self, const UnkGrabId_b59a3* id);
void fn_710050afd0(UnkGrabFx4_b61* self, UnkGrabArg_b61* arg);
void fn_710050cd98(UnkSelf_710050ccc8* self);
void fn_710050d150(UnkGrabAttack_A3_b68* self);
extern UnkGrabArg_b61 g_unk_71726de5a0 __attribute__((visibility("hidden")));
extern UnkGrabInputArg_b61 g_unk_71726de5d0 __attribute__((visibility("hidden")));
extern void* g_unk_7101a479c8[];
// Builds an array of four inline strings in `storage` and copies up to four of `strs` into it.
void fn_7100505000(void* storage, const UnkInlineStr50* strs, u64 count);
extern base::global::CStrId g_unk_71726de5c8 __attribute__((visibility("hidden")));
// The place of a grab, as fn_710050747c finds it.
struct UnkGrabSide_l50747c {
    f32 values[6];
};
struct UnkGrabSpotHead_l50747c {
    bool found;         // 0x0
    UnkVec3Bits point;  // 0x4
    f32 field_0x10[9];
    UnkGrabSide_l50747c side_a;  // 0x34
    UnkGrabSide_l50747c side_b;  // 0x4c
    u32 field_0x64;
};
struct UnkGrabSpot_l50747c {
    UnkGrabSpotHead_l50747c head = UnkGrabSpotHead_l50747c();
    f32 field_0x68 = 1.0f;
    f32 field_0x6c[7] = {};
    u64 field_0x88;  // unset in the original when the search returns
};
static_assert(sizeof(UnkGrabSpot_l50747c) == 0x90, "layout");
struct UnkGrabOwner_l50747c;
UnkGrabSpot_l50747c fn_710050747c(UnkGrabOwner_l50747c* self, f32 a, f32 b, f32 c, bool allow);
struct UnkGrabSm_b61;
void CEmmyGrabSamusAttack_UpdateEffectsFromCountdown(UnkGrabSm_b61* self);
