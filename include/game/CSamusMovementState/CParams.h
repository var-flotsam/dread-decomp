#pragma once

// CParams: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1468,
// 0x71009b0300-0x71009b31a8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSamusMovementState/Update.h"
#include "types.h"

struct UnkSlideState_ovb0004;
struct UnkStandState_ovb0103;
struct UnkSamusParams_l9b06dc;
struct CSamusAirMovementState;
struct UnkSamusGroundState;
void fn_71009b2170(UnkSamusGroundState* self, const u32* state);
void fn_71009b0ce4(CSamusAirMovementState* self, void* arg);
extern void* g_unk_7101a87850[];
void fn_71009b06dc(UnkSamusParams_l9b06dc* self);
// Defined in this unit and called from other units' files (placeholder name).
void fn_71009b0800(void*);
void fn_71009b170c(UnkStandState_ovb0103* self);

// A request's words as fn_71009b0580 copies them: the 64-bit id and the seven words after it as one 4-aligned
// block, then two more words.
struct UnkParamHead_b42 {
    u32 id[2];
    u32 words[7];
};

struct UnkParamBlock_b42 {
    UnkParamHead_b42 head;
    u32 field_0x24;
    u32 field_0x28;
};

struct UnkParamHolder_b42 {
    u8 pad_0x0[0x8];
    UnkParamBlock_b42 block;  // 0x8
};

// Takes the block unless its id is -1.
void CSamusMovementState_CopyBlockUnlessIdUnset(UnkParamHolder_b42* self, const UnkParamBlock_b42* block);
void fn_71009b1ae8(UnkSlideState_ovb0004* self, const u64* event);
