#pragma once

// CCharClassVulkranAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1083,
// 0x71006d85b0-0x71006db2b4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/StringPool.h"
#include "types.h"

struct UnkVulkranAnim_b65a4;
struct UnkVulkranAnims_b65a4;
struct UnkVulkranAnims_ovb0120;

extern void* g_unk_7101a687e8[];
UnkVulkranAnim_b65a4** fn_71006dac28(UnkVulkranAnims_b65a4* anims);
UnkVulkranAnim_b65a4** fn_71006dac34(UnkVulkranAnims_b65a4* anims);
base::global::StringPoolEntry** fn_71006dac40(UnkVulkranAnims_ovb0120* anims);
base::global::StringPoolEntry** fn_71006dac4c(UnkVulkranAnims_ovb0120* anims);
