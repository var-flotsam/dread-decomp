// GUI::CBossRushReport's unit: the text id of a boss's name by its number, counted from 1, from the boss rush list or
// the practice one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

// Statics of this TU that aren't reconstructed (the "binaries" and "sources" ids, a third list's guard and a small
// record): padding that puts this function's guards and lists at their original offsets in the TU's merged globals
// (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x18];
char unk_statics_anchor asm("g_unk_717275c898");
}  // namespace
// CLEANUP(steering): padding: the unit's other statics before this function's guards and between them and its lists
void refl_UnkStaticsUse_7100af4650(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's other statics before this function's guards and between them and its lists
const CStrId& fn_7100af4650(u32 boss, bool practice) {
    static const CStrId s_names[12] asm("g_unk_717275c8e0") = {
        CStrId("#GUI_BOSSRUSH_BOSS_CORPIUS", true),
        CStrId("#GUI_BOSSRUSH_BOSS_KRAID", true),
        CStrId("#GUI_BOSSRUSH_BOSS_CU_ARTARIA", true),
        CStrId("#GUI_BOSSRUSH_BOSS_DROGYGA", true),
        CStrId("#GUI_BOSSRUSH_BOSS_RCS", true),
        CStrId("#GUI_BOSSRUSH_BOSS_ESCUE", true),
        CStrId("#GUI_BOSSRUSH_BOSS_EXPERIMENT_NO_Z57", true),
        CStrId("#GUI_BOSSRUSH_BOSS_TWIN_RCS", true),
        CStrId("#GUI_BOSSRUSH_BOSS_GOLZUNA", true),
        CStrId("#GUI_BOSSRUSH_BOSS_ELITE_CS", true),
        CStrId("#GUI_BOSSRUSH_BOSS_CU_FERENIA", true),
        CStrId("#GUI_BOSSRUSH_BOSS_RAVEN_BEAK", true),
    };
    static const CStrId s_practice_names[12] asm("g_unk_717275c940") = {
        CStrId("#GUI_BOSSRUSH_BOSS_CORPIUS", true),
        CStrId("#GUI_BOSSRUSH_BOSS_KRAID", true),
        CStrId("#GUI_BOSSRUSH_BOSS_CU_ARTARIA_PRACTICE", true),
        CStrId("#GUI_BOSSRUSH_BOSS_DROGYGA", true),
        CStrId("#GUI_BOSSRUSH_BOSS_RCS_PRACTICE", true),
        CStrId("#GUI_BOSSRUSH_BOSS_ESCUE", true),
        CStrId("#GUI_BOSSRUSH_BOSS_EXPERIMENT_NO_Z57", true),
        CStrId("#GUI_BOSSRUSH_BOSS_TWIN_RCS_PRACTICE", true),
        CStrId("#GUI_BOSSRUSH_BOSS_GOLZUNA", true),
        CStrId("#GUI_BOSSRUSH_BOSS_ELITE_CS_PRACTICE", true),
        CStrId("#GUI_BOSSRUSH_BOSS_CU_FERENIA_PRACTICE", true),
        CStrId("#GUI_BOSSRUSH_BOSS_RAVEN_BEAK", true),
    };
    s32 index = boss - 1;
    return practice ? s_practice_names[index] : s_names[index];
}
