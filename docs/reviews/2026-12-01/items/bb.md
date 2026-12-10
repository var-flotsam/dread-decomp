# (bb)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bb) **Open, from #1012 and #1019 (`CCharClassAIComponent`):** 28 members keep `field_0x..` names (typed and
initialised as refl_Construct sets them, `field_0x238` among them, beside the parsed id words) and
`dynamic_smart_link_rules` and `dynamic_navigation_rules` stay `void*` until the navmesh registry
(fn_7100ec0d20) is read; they gate the 84 functions the census counts through
`CCharClassBehaviorTreeAIComponent`. `CPerceptionRuleSet::field_0x39` (copied, never registered) is the rule
sets' one placeholder.
