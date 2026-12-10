# (bm)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bm) **Open, a survey of `reflection-open` (the coordinator's, read-only, 2026-12-06, on the tree after
#1035; not re-verified for this round).** 7,711 functions; 7,025 have a pad in reach; describing every pad
would free 5,265; 140 leaf classes with only their own pads hold 1,377. **Lesson, confirmed by #1038 and
#1040:** turning a pad into typed `field_0x..` members frees nothing. A placeholder member holds a function
in `reflection-open` exactly as a pad does (`CCharClassAttack`'s six pads, #1038, became 22 rows of which 21
are `field_0x..`; `CCharClassWeaponMovement`'s two pads, #1040, left `field_0x64`; the sub-family table was
the same before and after in both). So `open` to `declared` needs names, or documented-unknown rows (only
the owner's rule allows those, and the coordinator adds them), and names for `CCharClassAttack`'s 21
remaining members need the AI-component members they are compared with named first (#1038 points to the AI
component's floats at +0x13d4, +0x13d8, +0x13dc and +0x1110 and its slot 0x448 as the readers to start
from). Also #1034: naming `CAttack::field_0x14` (`waiting_for_track`) freed 8 functions, not the hundreds
expected, because each of the 41 declared subclasses has its own `pad_0x28`. **Candidates, largest first, the
survey's estimates:** `CMovementComponent` and `CollisionHit` names about 489; the GUI classes under
`CDisplayObject` about 468; `CCharClassAIComponent` with `CPerceptionRuleSet::field_0x39` about 346;
`CLifeComponent` about 219; `CUsableComponent` about 192, with its subclasses. #1035's description lists the
first placeholders it saw in reach at its head: `CCharClassAttack: pad_0x48`, `CMovementComponent:
field_0x100`, `CDisplayObject: pad_0x10`, `CGameLink`'s `UnkGameLinkBase`, `CName`'s `UnkNameHash` (renamed
`PrecomputedHash` in #1037), `CCharClassAIComponent: field_0x15c`, `CBaseTriggerComponent: pad_0x80`.
