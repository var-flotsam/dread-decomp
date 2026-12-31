// GUI::CChangeMenuStateButton's unit: the boss rush label id of a boss, numbered from 1, out of a
// function-local table built on first use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

// Statics of this TU that aren't reconstructed: padding that puts the guard and the table at
// their original offsets in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x10];
alignas(8) char unk_statics_6[0x60];
alignas(8) char unk_statics_7[0x60];
char unk_statics_anchor asm("g_unk_717275c898");
}  // namespace
void refl_UnkStaticsUse_7100af550c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's other statics ahead of the guard and the table
const CStrId& fn_7100af550c(u32 boss) {
    static CStrId s_boss_ids[12] asm("g_unk_717275c9a0") = {
        CStrId("BOSSRUSH-BOSSES/CORPIUS", true),    CStrId("BOSSRUSH-BOSSES/KRAID", true),
        CStrId("BOSSRUSH-BOSSES/CU_ARTARIA", true), CStrId("BOSSRUSH-BOSSES/DROGYGA", true),
        CStrId("BOSSRUSH-BOSSES/RCS", true),        CStrId("BOSSRUSH-BOSSES/ESCUE", true),
        CStrId("BOSSRUSH-BOSSES/N57", true),        CStrId("BOSSRUSH-BOSSES/RCS2", true),
        CStrId("BOSSRUSH-BOSSES/GOLZUNA", true),    CStrId("BOSSRUSH-BOSSES/ELITE_CS", true),
        CStrId("BOSSRUSH-BOSSES/CU_FERENIA", true), CStrId("BOSSRUSH-BOSSES/RAVEN_BEAK", true),
    };
    return s_boss_ids[boss - 1];
}
