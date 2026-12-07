// GUI::CChangeMenuStateButton's unit: the boss rush label id of a boss, numbered from 1, out of a
// function-local table built on first use. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

const CStrId& fn_7100af550c(u32 boss) {
    static CStrId s_boss_ids[] = {
        CStrId("BOSSRUSH-BOSSES/CORPIUS", true),    CStrId("BOSSRUSH-BOSSES/KRAID", true),
        CStrId("BOSSRUSH-BOSSES/CU_ARTARIA", true), CStrId("BOSSRUSH-BOSSES/DROGYGA", true),
        CStrId("BOSSRUSH-BOSSES/RCS", true),        CStrId("BOSSRUSH-BOSSES/ESCUE", true),
        CStrId("BOSSRUSH-BOSSES/N57", true),        CStrId("BOSSRUSH-BOSSES/RCS2", true),
        CStrId("BOSSRUSH-BOSSES/GOLZUNA", true),    CStrId("BOSSRUSH-BOSSES/ELITE_CS", true),
        CStrId("BOSSRUSH-BOSSES/CU_FERENIA", true), CStrId("BOSSRUSH-BOSSES/RAVEN_BEAK", true),
    };
    return s_boss_ids[boss - 1];
}
