# (bd)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bd) **Open, classes `gen_fields.py` still holds back (#1013, #1017):** `CBossRushManager::CTunableBossRushManager`
(its configuration types `CBossRushSurvivalConfiguration` and `CBossRushDebugTime` have no spelling),
`CCharClassCooldownXBossLavaDropsAttack`, `CChozoCommanderAIComponent`, `CCutsceneComponent` and
`CDaivoAIComponent` (a member type not spelled yet); `CExplosionGfx`'s 17 rows stay out and it keeps its
hand-written layout (`game/CExplosionGfxLayout.h`).
