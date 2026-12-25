#pragma once

// CAreaFXComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1263,
// 0x71007fdc30-0x7100803c40). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkAreaFXPoint_ovb0081;

// The rectangle the area effect covers: its low corner, then its high corner. Copied field by field (a
// user-written copy), so passed by value in memory.
struct UnkAreaFXRecord_A5_b66 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;

    UnkAreaFXRecord_A5_b66(const UnkAreaFXRecord_A5_b66& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8),
          field_0xc(other.field_0xc) {}
};

struct UnkAreaFXResult_A5_b66;
struct UnkSelf_af41;
UnkAreaFXResult_A5_b66 fn_71007fdc30(UnkAreaFXRecord_A5_b66 record, void* a, void* b);
void CAreaFXComponent_SyncOwnerAngleToStored(UnkSelf_af41* self);
extern base::global::CStrId g_unk_7172721530 __attribute__((visibility("hidden")));
s32 fn_71007fdd80(UnkAreaFXRecord_A5_b66 record, void* target, UnkAreaFXPoint_ovb0081* out);
