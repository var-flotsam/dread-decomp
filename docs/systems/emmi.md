# E.M.M.I.: senses and states

How an E.M.M.I. notices the player, what it does then and how it gives up, in 2.1.0. The marks
(**proven**, **default**, **observed**, **unresolved**) are defined in [`README.md`](README.md). Lengths are game units, times are
seconds. "811" is `src/game/UnkTU811/`, with `UnkTU811_` left out of its file names; "818" the same for
`src/game/UnkTU818/`; "Emmy" is `src/game/CEmmyAIComponent/`; "bt" is `src/game/behaviortree/`; "L054" and so on are
`src/lifted/lifted_054.cpp`. An offset such as +0x27720 is in the AI component unless a row says otherwise, "cfg" is a
field of `CEmmyConfiguration` and "tunable" one of `CTunableEmmyAIComponent`. Unless marked observed, each field value is its
**default**; each E.M.M.I. has its own configuration, and the data files may replace all of it.

Code this page touches that isn't proved, so what rests on it is marked unresolved: the drafts `fn_7100513898` (chase),
`fn_71005554a0` (the patrol's route), `fn_7100549bcc`, `fn_7100543888`, `fn_7100572130` and `fn_7100116de0` (a point in
one polygon).

## In short

```
  PATROL ---- kind 1 ---> SEARCHING ---- kind 2 ---> CHASE
   |   ^--- search ends ---'     ^--- target lost ---'   ^
   '------------------------ kind 2 ---------------------'
  PATROL_SEARCHING: as PATROL, with a circle of its own; after a time limit, if one is set, back to PATROL
```

- **What it notices has a kind** (+0x14b48): 0 none, 1 indirect, 2 direct. Noise is always indirect and only starts a
  search. In phase 1 it takes sight, or contact, to give the direct one that starts a chase.
- **In phase 2 there is no test**: the player counts as seen, through walls and cloak, wherever they are.
- **During a chase sight, noise and cloak don't count.** The chase circle and the time off camera do, and
  whether it can detect at all.
- **Sight in phase 1 and hearing need `bTargetDetectionEnabled`** (+0x14c14): off while the player is outside the zone
  or can't be reached, but for the Shipyard one. Bombs, doors, hits and contact don't need it.

## Types

| Type | What it is | Mark | Function, file |
|---|---|---|---|
| `CEmmyAIComponent` | the AI (0x2a6f8 bytes), under `CBehaviorTreeAIComponent` | proven | `fn_710053e5c0`, 811 `ConstructEmmyAI_l53e5c0.cpp` |
| `CEmmyProtoAIComponent`, `...Cave...`, `...Magma...`, `...Lab...`, `...Forest...`, `...Sanc...`, `...Shipyard...` | one per E.M.M.I. | proven | `include/reflected/` |
| `CCharClassEmmyAIComponent` | its definition, at +0x29ee0, one subclass each; its virtual at +0xd8 gives the configuration | proven | `fn_710051eaa0`, `src/game/CCharClassEmmyAIComponent/CCharClassEmmyAIComponent_Ctor_b55.cpp` |
| `CEmmyConfiguration`; `CEmmyAIComponent::CTunableEmmyAIComponent` | 136 values, held by the tunables of each subclass (`rConfig`); values all of them share | proven | `src/reflection/CEmmyConfiguration.cpp`, `CEmmyAIComponent_CTunableEmmyAIComponent.cpp` |
| `CEmmyPatrolAction`, `CEmmyPatrolSearchingAction`, `CEmmySearchingAction`, `CEmmyChaseAction` | the actions of the behaviour tree, under `CEmmyStateAction`; the first two under `CEmmyPatrolBaseAction` | proven | `src/reflection/`, `behaviortree_CEmmy...` |
| the vision cone | no name in the reflection; at +0x14780. A second at +0x14880 is for the ice weapon | proven | `fn_71005732dc`, `src/game_s2/fn_71005732dc.cpp` |
| four circles | one per state, from +0x14980 | proven | `fn_71005725f8`, L057; `fn_7100540dd0`, 811 `RefreshLights_l540dd0.cpp` |

`CPerceptionRuleSet` and `CHearingSensor` are left out: every AI's definition holds rule sets, but no E.M.M.I. code
that reads them was found, nor any that makes or asks a hearing sensor.

**Phase** on this page is the flag +0x27720: true is phase 1, false phase 2 (**proven** by the Lua functions
`SetEmmyPhase1` and `SetEmmyPhase2`, `fn_7101080380`, `fn_71010804f0`, L108). It starts as phase 2. The central unit
sets it too: phase 1 in the modes `Default`, `Cave` and `Shipyard`, phase 2 in `Decayed` (`fn_71007749d4`,
`src/game/UnkTU1176/UnkTU1176_Central_ovb0230.cpp`) and in `fn_7100775ac0`, `UnkTU1176_Arrive_l775ac0.cpp` beside it.
**In the zone** (+0x14c35) means that the player's place is in the polygons of the E.M.M.I.'s zone. That this is asked
is proven; the test of one polygon is unresolved (draft `fn_7100116de0`, through `fn_71005528fc`, `src/game_s2/`).

## States

The state is a text in the AI's blackboard. `fn_7100544a34` (811 `SwitchAction_l544a34.cpp`) stores it and refuses only
the state that is already set: every condition is in the callers. The tree's actions react to it; which action runs in
which state is in the data (**unresolved**).

| From, to | When | Mark | Function, file |
|---|---|---|---|
| `PATROL` or `PATROL_SEARCHING` to `SEARCHING` | the kind is 1; or it is 2 while +0x29f25 is set, or for the Forest one in phase 1 | proven | `fn_7100515904`, bt `CEmmyPatrolBaseAction/CEmmyPatrolBaseAction_Update_l515904.cpp` |
| the same to `CHASE` | the kind is 2, and neither exception holds | proven | `fn_7100515904` |
| `PATROL_SEARCHING` to `PATROL` | after cfg `fPatrolSearchMaxTime`, if above 0; -1 is never | proven | `fn_7100516964`, bt `CEmmyPatrolSearchingAction/CEmmyPatrolSearchingAction_Update_A3_b64.cpp` |
| to `PATROL_SEARCHING` | no code asks for it. The parameters of the tree's file are copied to the blackboard when the AI resets, but the same function then sets `PATROL` (`CHASE` for Proto) | unresolved | `fn_71003695b8`, L036 |
| `SEARCHING` to `CHASE` | the kind is 2. Not while +0x29f25 is set, for Forest in phase 1, or until its turn-to-search animation is over | proven | `fn_7100517604`, bt `CEmmySearchingAction/CEmmySearchingAction_Step_l517604.cpp` |
| `SEARCHING` to `PATROL` | the search ends, see "Search". With +0x29f24 set it begins again instead | proven | `fn_7100519b48`, `CEmmySearchingAction_Resume_b63a3.cpp` beside it |
| `CHASE` to `SEARCHING` | the target is lost, see "Chase", and the animation into the chase is over. A grace time after the last notice, for a player in the zone, comes to 0: it needs a pulse of the chase circle, which starts only with a fade time above 0 (`fn_7100572664`, L057), and each update sets that time and the pulse to 0 | proven | `fn_7100512e60`, bt `CEmmyChaseAction/CEmmyChaseAction_Update_l512e60.cpp`; `fn_7100545c8c`, 811 `ChaseName_l545c8c.cpp`; `fn_7100540dd0` |
| any to `PATROL` | phase 1 is set where it was phase 2; the reset, in phase 1; the AI is started again (its virtual at +0x718; Proto goes on to `CHASE`) | proven | `fn_71005590fc`, Emmy `CEmmyAIComponent_Send_b57_2.cpp`; `fn_71005447a0`, 811 `fn_71005447a0.cpp`; `fn_7100545b90`, L054; `fn_71004fcc90`, L04f |
| any to `CHASE` | phase 2 is set where it was phase 1; the reset at its virtual +0x40, which sets phase 2; Lua `ForceStartChase`; the Proto one's other reset | proven | `fn_71005590fc`; `fn_7100548120`, 811 `Reset_l548120.cpp`; `fn_710055b1e8`, Emmy `CEmmyAIComponent_Relax_b59.cpp`; `fn_71004faea8`, `src/game/CEmmyProtoAIComponent/CEmmyProtoAIComponent_StartGroundwalk_l4faea8.cpp` |
| any to `PATROL` | `CEmmyStateOverrideLogicAction`, mode `ShowVisualCone`: also clears +0x29f25 and the kind | proven | `CEmmyStateOverrideLogicAction_ApplyModeToGlobalActorList`, `src/game/CEmmyStateOverrideLogicAction/CEmmyStateOverrideLogicAction_SetUp_b55.cpp` |
| any to `SEARCHING` | +0x29f25 has been set for tunable `fTimeSearchForcedToGoAway` 2.0, and a certain actor exists that isn't registered yet; 1.0 later (`fTimeSearchForcedToGoAwayInSearch`) it is sent there with kind 1. The mode `HideVisualCone` sets +0x29f25, only during a `CCharClassCanBeAbortedTrack` and not for Forest in phase 1 | proven; which actor: unresolved | `fn_710054d16c`, 811 `Update_l54d16c.cpp`; `CEmmyStateOverrideLogicAction_ApplyModeToGlobalActorList` |
| to the empty state; to `SEARCHING` after a grab | defeat, not covered here; with tunable `bAfterGrabGotoSearch` (false) | proven | `fn_7100557ae4`, 811 `Defeat_l557ae4.cpp`; `fn_710050802c`, `src/game/CEmmyGrabSamusAttack/CEmmyGrabSamusAttack_Release_l50802c.cpp` |

Each update turns the text into a number (+0x29efc: 0 empty, 1 `PATROL`, 2 `SEARCHING`, 3 `CHASE`, 4
`PATROL_SEARCHING`) after the tree has run (**proven**: `fn_710054b5f4`, 811 `SyncState_l54b5f4.cpp`).

The Proto AI's `sBehaviorTreePath` in its actor definition (`.bmsad`) selects `emmy.bmtre` (**observed, data**, 2.1.0).
In that tree, find the parallel node with `CEmmyPatrolSearchingAction`. Its sibling `CStringEqualsCondition`
compares blackboard `sState` with raw text `PATROL_SEARCHING` (**observed, data**, 2.1.0). The check reads the
state (`CStringEqualsCondition_CheckBlackboardValueEqualsRawValue`, bt `CStringEqualsCondition/CStringEqualsCondition_Check_A2_b72.cpp`).
The tree's only occurrence of that text is this comparison. No initiating write was found there.

## Sight

| What | Mark | Function, file |
|---|---|---|
| **Phase 2: always seen**, with no test of any kind | proven | `fn_710054b120`, `src/game_s2/fn_710054b2b0.cpp` |
| centre and direction: position and X axis of the joint `C01_Head_SKN` | proven | `fn_71005735b8`, 818 `PathLoad_ovb0258.cpp` |
| radius cfg `fPhase1PerceptionCentralVisionConeRadius` 800, full aperture cfg `fPhase1PerceptionCentralVisionConeAperture` 45 degrees, in every state. In phase 2 1500 and 45, fixed | proven | `fn_7100540dd0` |
| 41 rays from edge to edge of the aperture. **One is enough** that meets a player's collider first | proven | `fn_7100573a60`, 818 `SeesTarget_l573a60.cpp` |
| the rays stop at colliders of kind `GENERIC`, `AI` and `HITTABLE_PLAYER`; with cfg `bVisionConeThroughScenario` (false) at the last only, so walls don't block | proven | `fn_7100573a60`; `fn_7100d4bc00`, `src/game/UnkTU2507/UnkTU2507_ReadShapeKinds_ld4bc00.cpp` |
| the player must be seen for cfg `fPerceptionCentralVisionConeMinTimeToTrigger` 1/6 in all. Out of sight the time runs back, it isn't reset. During a `CCharClassEmmyStopAndSearchTrack` 0.06 is enough; 0 if the player's action has "spider" in its name | proven | `fn_7100573d54`, `fn_71005735b8`, 818 `PathLoad_ovb0258.cpp` |

**What switches it off** (phase 1; all **proven**):

| Condition | Function, file |
|---|---|
| `bTargetDetectionEnabled` is off: it follows "the player is in the zone (+0x14c35) and a path leads to them" each time that changes. For the Shipyard one neither turns it off | `fn_7100544fb8`, 811 `UpdateReach_l544fb8.cpp`; `fn_71005416bc`, `src/game_s2/fn_71005416bc.cpp`; `fn_7100552a34`, 811 `SetQuiet_l552a34.cpp` |
| a `CCharClassIgnorePerceptionTrack` plays; a reason is listed at +0x29418 (a stagger; the player in movement state 3 enters its collider of kind `FLOOR_SLIDE_TUNNEL`) or at +0x29350 (a stagger while on a link); +0x29f26 is set | `fn_710054b120`; `fn_710054efb0`, 811 `Stagger_l54efb0.cpp`; `fn_710054fcd4`, 811 `UpdateSight_l54fcd4.cpp` |
| the player is cloaked, see "Optic camouflage" | `fn_710054abf4`, Emmy `CEmmyAIComponent_Misc_A3_b62.cpp` |
| the cone is off: the player is outside the zone; a reason is listed at +0x2a4f8 (the Sanc one in its zone for `bZipLine004Behavior`; for 2.0 and then 1.5 when it is sent away, see "States"); a `CCharClassEmmyVisionConeOffTrack` plays | `fn_71005735b8`; `fn_7100573734`, 818 `Facing_l573734.cpp` |
| the head is turned away from the body's front: the cone comes on above 0.6 (cosine) and goes off at -0.05 or less (0.6 on a link from a cell it can't walk on to one it can). A `CCharClassEmmyVisionConeOnTrack` skips this and the off track | `fn_7100573734` |

## Hearing and range

`fn_710054a798` (811 `SensePlayer_l54a798.cpp`) decides it: something of the noise list, and the player's collider
touches a circle around the E.M.M.I. Walls don't matter. Only patrol and search ask, after sight failed (**proven**).

| State | Radius, phase 1 | Mark | Function, file |
|---|---|---|---|
| `PATROL`; `PATROL_SEARCHING` | cfg `fPhase1PerceptionPatrolRangeRadius` 900; `fPhase1PerceptionPatrolSearchRangeRadius` 1000 | proven | `fn_7100540dd0`; `fn_71005144fc`, `fn_7100516854`, L051 |
| `SEARCHING` | cfg `fPhase1PerceptionSearchRangeRadius` 2000 | proven | `fn_7100540dd0`; `fn_710054bc28`, Emmy `CEmmyAIComponent_Query_A3_b62.cpp` |
| `CHASE` | cfg `fPhase1PerceptionChaseRangeRadius` 3000, or 15000 with +0x29f24: used to keep the chase, not to hear | proven | `fn_7100540dd0`; `fn_710054b390`, L054 |
| the first three in "search 2" (see "Speeds") | 15000 with cfg `bPerceptionPhase1Search2InfiniteRadius` (true) or +0x29f24. Else only the search's changes, to `fPhase1PerceptionSearch2RangeRadius` 2000 | proven | `fn_7100540dd0` |
| the first three for Sanc; for Forest | 15000 with tunable `bWaveInfiniteDetectionRadius` (true); with `bIceInfiniteDetectionRadius` (false) | proven | `fn_7100540dd0`; `fn_71005001f4`, L050; `fn_71004f2f34`, L04f |
| all four in phase 2 | 15000 | proven | `fn_7100540dd0` |

Here the first Artaria E.M.M.I. means the damaged 01P (Proto). The intact 02SM (Cave) has a separate
configuration. For Proto, check the 2.1.0 tunables (`.btunda`) under `hashTunables`, `Emmy|CTunableEmmyProtoAIComponent`,
then `rConfig`. The following Proto settings match their defaults.
`fn_7100540dd0` (811 `RefreshLights_l540dd0.cpp`) selects the ranges. These are settings in game units,
not measured detection distances. Proto starts or resets in `CHASE` (`fn_71004faea8`). The chase circle
retains a target. It does not test hearing. The first-chase override for Cave below is separate.
Which of these hearing settings is ever effective for Proto in play remains **unresolved**.

- **Observed (data)**, central vision cone radius (`fPhase1PerceptionCentralVisionConeRadius`) 800 game units.
- **Observed (data)**, patrol hearing radius (`fPhase1PerceptionPatrolRangeRadius`) 900 game units.
- **Observed (data)**, patrol search hearing radius (`fPhase1PerceptionPatrolSearchRangeRadius`) 1000 game units.
- **Observed (data)**, search hearing radius (`fPhase1PerceptionSearchRangeRadius`) 2000 game units.
- **Observed (data)**, chase retention radius (`fPhase1PerceptionChaseRangeRadius`) 3000 game units.
- **Observed (data)**, `bPerceptionPhase1Search2InfiniteRadius` true.

For Cave, repeat the same 2.1.0 lookup under `Emmy|CTunableEmmyCaveAIComponent` → `rConfig`.
These three settings differ from Proto. The state and override tests in `fn_7100540dd0` still apply.

- **Observed (data)**, patrol search hearing radius (`fPhase1PerceptionPatrolSearchRangeRadius`) 900 game units.
- **Observed (data)**, chase retention radius (`fPhase1PerceptionChaseRangeRadius`) 2000 game units.
- **Observed (data)**, `bPerceptionPhase1Search2InfiniteRadius` false.

| What counts as noise | Cloaked too | Mark | Function, file |
|---|---|---|---|
| speed above 0.1 as Samus, above 50 as the Morph Ball, in any direction. Jumping, landing and sliding have no test of their own | no | proven; that the second actor is the ball rests on `fn_7100df3984` | `fn_710054a798` |
| a `CCharClassMakingNoiseTrack` on the player's animation; which have one: data | no | proven | `fn_710054a798` |
| a `CCharClassMeleeTrack`; a shot in this update, as Samus | yes | proven | `fn_710092b604`; `fn_710054aae8`, both called by it |
| charging the beam; a power bomb, for tunable `fPowerBombMinTimeToStartCharge` 0.1; the multi lock-on, for `fMinChargeTime` 0.5 | yes | proven | `fn_710083eb28`, `fn_7100300cf4`, called by it |

Follow the external action-set references in the 2.1.0 player actor definition (`samus.bmsad`).
For these observations use only the base set (`samus.bmsas`), the empty prefix and the exact action name.
Check both the main track list and every named child's track list for type `CCharClassMakingNoiseTrack` (`fn_7100b89854`,
`src/game/CAction/CAction_Read_lb89854.cpp`; hearing test `fn_710054a798`). A missing track leaves the speed
and shot tests above intact. Both positive results below are on the main list.
No named child had this track in the six actions checked. Which variant plays for a given input is **unresolved**.

- Running (`run`), **observed (data)** no.
- Landing (`fallend`), **observed (data)** no.
- Sliding (`floorslide`), **observed (data)** no.
- Shooting (`relaxshotfire`), **observed (data)** no.
- The transition `run2mb`, **observed (data)** yes.
- The turn `relaxshotturn`, **observed (data)** yes.

- **In the circle but silent: nothing is recorded.** Entering and leaving the circle only sends an event to the game
  manager (**proven**: `fn_710054a798`, `fn_710054d16c`).
- What switches it off: cfg `bPlayerNoiseEnabled`, `bTargetDetectionEnabled`, a stagger while on a link (+0x29350) and
  a `CCharClassIgnorePerceptionTrack`; not any other stagger (**proven**: `fn_710054a798`, `fn_710054efb0`).

**Other things it notices** (**proven**), of kind 1 unless the row says otherwise. Bombs and doors not while the kind is
2, nor within 2.0 of a notice of kind 1:

| What | Where it goes | Function, file |
|---|---|---|
| a bomb goes off in the zone and in the state's circle (as drawn: it grows when a search starts) | the bomb | `fn_7100558ed8`, 811 `Track_l558ed8.cpp` |
| an event at the central unit nearer than cfg `fDetectDoorOpenedDistance` 10000; by `iDetectDoorOpenedMode` all (2), some (1) or none. That it is a door opening rests on those names | its place, if the player is in the circle or it isn't on patrol. Else the patrol only walks there, without a change of state | `fn_7100558bcc`, 811 `AttackNear_l558bcc.cpp`; `fn_7100516248`, `CEmmyPatrolBaseAction_Reset_b54.cpp` |
| a hit by the player or a missile, unless the kind is 2 | the player, at any distance, but only while the E.M.M.I. is on camera | `fn_71005542c0`, 811 `AnswerHit_l5542c0.cpp` |
| `CCharClassCallEmmyEvent` with one E.M.M.I., the player in its zone, 1.0 (`fMinTimeSinceLastTargetPerception`) after the last notice of the same target, and not while the kind is 2 | the player | `fn_7100b9d9b8`, `src/game/CCharClassCallEmmyEvent/CCharClassCallEmmyEvent_Call_lb9d9b8.cpp` |
| Forest, phase 1: the player in its second cone, the ice weapon's (tunables `fIceIceConeRadius` 1600, `fIceIceConeAperture` 10 degrees), with the tests of "Sight". Not in `CHASE`, nor while the kind is 2, nor on patrol unless `bIceUseInPatrol` (false), nor in water without `bIceUseInWater` (true); the cone is off from 0.3 to `fIceTimeBetweenFire` 3.0 of its timer. What its other tests, of the game manager and the player's movement (+0x18b0, +0x18b8), mean: unresolved | the player | `fn_71004f37bc`, `src/game/UnkTU785/UnkTU785_UpdateMarker_l4f37bc.cpp`; `fn_71005472d4`, L054 |
| `AddLastTargetPerception`; Lua `ForceStartChase`; the central unit's `fn_7100774fc8`, not for Proto | any kind, any place; kind 2, the player; beside a certain actor | `CEmmyAIComponent_InvokeAddLastTargetPerception`, Emmy `CEmmyAIComponent_PropSetters_A3_b65.cpp`; `fn_710055b1e8`; `fn_7100558e14`, 811 `fn_7100558e14.cpp` |
| a grab that ends with the E.M.M.I. staggered | the player | `fn_710050802c`, see "States" |
| **contact: its attack hits a living player: kind 2.** Only if the central unit's state is 2 or 6; the other conditions belong to the grab | the player | `fn_710056a8d0`, `src/game/UnkTU812/UnkTU812_Hit_l56a8d0.cpp` |

## Optic camouflage

"Cloaked" is `CAbilityOpticCamouflage` in its state 6, or 7 with its linked object in 6 (**proven**: `fn_7100df5740`,
`src/game_aca57c/fn_7100df5308.cpp`).

| What | Mark | Function, file |
|---|---|---|
| hides from sight in phase 1 only. Not while charging the beam, a power bomb or the multi lock-on | proven | `fn_710054abf4`, `fn_710054b120` |
| hides from hearing: speed and the noise track. The other noises are heard | proven | `fn_710054a798` |
| **Only the Shipyard one ignores it, and only for hearing** (definition +0x602). Its sight is fooled like the others' | proven | `fn_710054a798`; `fn_7100503f10`, `src/game/CCharClassEmmyShipyardAIComponent/fn_7100503f10.cpp` |
| hides from contact: outside `CHASE` the collider "collision_head" doesn't hit a cloaked player. With tunable `iMode` 1 or 2 (0) nothing hits | proven; whose head collider: unresolved | `fn_710056a6a8`, `src/game/UnkTU812/UnkTU812_CanHit_l56a6a8.cpp` |
| doesn't erase what was noticed, and doesn't end a chase | proven | `fn_7100541de4` and what calls it; `fn_7100512e60` |
| bends a search: if its route ends blocked, on the player's side, it takes the other way | proven | `fn_710051a00c`, bt `CEmmySearchingAction/CEmmySearchingAction_CheckPath_l51a00c.cpp` |

## What it remembers

| What | Mark | Function, file |
|---|---|---|
| the record: kind +0x14b48 (`ETargetPerceptionType`), time +0x14b4c, place +0x14b50, and the point to walk to, +0x14ba8 | proven | `fn_7100546d18`, 811 `Track_l546d18.cpp`; `fn_71005479a0`, 811 `Approach_l5479a0.cpp` |
| a new notice replaces the old one, an indirect one a direct one too. An indirect one in the same place (0.001) is dropped during a `CCharClassEmmyStopAndSearchTrack` | proven | `fn_7100546a30`, 811 `Retarget_l546a30.cpp` |
| **no notice while the player touches an E.M.M.I. door's collider**, but by a bomb, an event at the central unit, `fn_7100774fc8` or `AddLastTargetPerception`, which don't ask | proven | `fn_7100547428`, L054; `fn_710054782c`; `fn_7100558ed8`; `fn_7100558bcc` |
| it doesn't expire. It is cleared when a search arrives or ends, by the reset and by the state override | proven | `fn_7100541de4`, L054 |
| a lost chase turns kind 2 into 1 and keeps the place, so the search starts there | proven | `fn_71005480dc`, Emmy `CEmmyAIComponent_SetPhase.cpp` |

## Search

| Step | Mark | Function, file |
|---|---|---|
| each update it looks (kind 2; not with +0x29f25 set, nor Forest in phase 1), then listens (kind 1), and a new notice sends it to the new place | proven | `fn_7100517604` |
| 1. It plays its turn to search, then walks to the remembered place | proven | `fn_7100517604` |
| 2. It has arrived when within 100, or when the place is within 22.8 degrees of the cone's direction, at half its radius or less, with nothing between, both only if nothing was noticed in this update, or with +0x29f25; or within 10 of the path's end; or on the link to the path's last cell when an uncloaked player is over 100 from the place. An uncloaked player must not be in the cone, nor in one of half the radius all round. Never with +0x29f24; +0x29f26, +0x29418, a grab and some links delay it | proven | `fn_7100517604`; `fn_710054b06c`, Emmy `CEmmyAIComponent_Near_A3_b64.cpp`; `fn_7100573918`, 818 `LineOfSightCheck_l573918.cpp` |
| 3. The notice is cleared, and it may stop and look (cfg `bSetStopAndSearchAnimInLastPerception`, true, or when the route turns back) | proven | `fn_7100519048`, `CEmmySearchingAction_Begin_l519048.cpp`; `fn_71005193a0`, `CEmmySearchingAction_StartStop_l5193a0.cpp` |
| 4. It plans **one route, to where the player really is now**, not to where they were noticed | proven | `fn_7100519cec`, `CEmmySearchingAction_FindPath_l519cec.cpp` |
| 5. The route is then bent. One that turns back at once is made anew from its first step, if another way fits. Otherwise, with chance 1 - cfg `fTargetLostNavMeshFindProbability` (0.2), it is rebuilt straight on from the last junction before the player; with cfg `fTargetLostRouteFindInternalNodeProbability` below 1.0 (its default) the junctions before that one can bend it too. A route kept as it is goes one node past the player | proven | `fn_710051a00c`; `fn_710051aaec` |
| 6. It walks the route and goes back to patrol. There is no time limit | proven | `fn_7100517604`; `fn_710051857c`, `CEmmySearchingAction_Search_ovb0068.cpp` |

It **ends** when the route is walked, fails or can't be made; or when the player has been outside the zone for more than
tunable `fTimeTargetOutOfEmmyZoneToEndSearch` 4.0 while there is still a notice to follow (**proven**: `fn_7100517604`).
Not while +0x29f24 or, but for Forest in phase 1, +0x29f25 is set (**proven**: `fn_710051857c`).

## Chase

**The target is lost** when it has no collider, or when all of these hold (**proven**: `fn_7100512e60`; `fn_7100513174`,
bt `CEmmyChaseAction/fn_7100513174.cpp`):

- The chase has lasted more than 5.0, fixed; for the Sanc one 7.5 while it hasn't been on camera in this chase. This
  isn't asked when it can't perceive (`fn_710054aa5c`: detection off, a stagger on a link, the ignore
  track). The times start at 0 with the chase (`fn_7100511be4`, bt `CEmmyChaseAction/fn_7100511be4.cpp`).
- No attack of its grab component runs, and the place isn't in an area of a kind that an E.M.M.I. without
  `bCanUseTunnels` gives up on (`fn_710054cfa4`).
- **Either** the player's collider is outside the chase circle or it can't perceive, **or** the E.M.M.I. has been off
  camera for cfg `fTimeOutOfCameraToEndChase` 2.5 and the circle is smaller than 15000.

| What else | Mark | Function, file |
|---|---|---|
| **in phase 2 a chase can't be lost** but for a missing collider: the circle always holds the player. With +0x29f24 in phase 1 the circle is 15000, so the time off camera doesn't count | proven | `fn_710054b390`; `fn_7100540dd0` |
| until then the record follows the player each update, if the central unit's state is 2 or 6 or it is the Proto one, and a flag of the player's movement (+0x7b9) is clear | proven; what these stand for: unresolved | `fn_7100512e60` |
| out of the zone or out of reach: neither is asked for as such, but in phase 1 both turn detection off (not for Shipyard), which counts as outside the circle, with no minimum time | proven | `fn_710054b390`; `fn_7100544fb8` |
| a player who stays in place, with cfg `bStallingDetectionEnabled`: it gets faster (`bStallingSpeedIncreaseEnabled`) or picks another place (`bTunnelStallingPreventionEnabled`); all three are false. The chase doesn't end | proven | `fn_7100542988`, 811 `WatchPlayer_l542988.cpp` |
| a chase makes the next searches "search 2", from its start | proven | `fn_7100511be4`; `fn_710054b44c`, L054 |

## Speeds

`fn_710054bf1c` (811 `Speed_l54bf1c.cpp`) picks one; Lab has its own (below). It is a factor, not a length per second;
with no state it is cfg `fPhaseDisplacementFactor` 1.0.

| State | Condition | cfg field, default | Mark |
|---|---|---|---|
| any | out of camera, phase 1 | `fPhase1OutOfCameraSpeed` 3.0 | proven |
| any | out of camera, phase 2, head protector on; destroyed | `fPhase2ProtectorOnOutOfCameraSpeed` 3.0; `fPhase2ProtectorDestroyedOutOfCameraFarSpeed` 4.0 | proven |
| `PATROL`; `PATROL_SEARCHING`; `SEARCHING` | the last two: search; search 2 | `fPhase1PatrolSpeed`; `fPhase1PatrolSearchSpeed`, `fPhase1PatrolSearch2Speed`; `fPhase1SearchSpeed`, `fPhase1Search2Speed`: all 0.8 | proven |
| `CHASE` | phase 1 | `fPhase1ChaseSpeed` 1.5. With `bPhase1ChaseSpeedModulation` (false) and a path: from `fPhase1CloseChaseSpeed` 1.35 at a path of `fPhase1CloseDistChaseSpeed` 300 or less, in a straight line to it at `fPhase1FarDistChaseSpeed` 800 or more (these two are lengths) | proven |
| `CHASE` | phase 2, protector on; destroyed | `fPhase2ProtectorOnChaseSpeed` 0.8; `fPhase2ProtectorDestroyedChaseFarSpeed` 0.8 | proven |
| `CHASE` | phase 2, destroyed, and the chase is in its mode for level ground to the target (`fn_710054c504`, 811 `CanWalkToTarget_l54c504.cpp`; Proto takes it without the test). It changes with a delay: `fn_710051270c`, bt `CEmmyChaseAction/CEmmyChaseAction_Chase_l51270c.cpp`; `fn_7100511f04`, `CEmmyChaseAction_SetState_l511f04.cpp` beside it | `fPhase2ProtectorDestroyedChase2FeetFarSpeed` 0.9; `...2FeetCloseSpeed` 0.3 nearer than `fPhase2ProtectorDestroyedFarDistance` 300 across | proven |

The other two choices: **the protector** (+0x29ef0) is 0 on, 1 destroyed. **"Search 2"** (+0x29eec) is 1 from the start
of a chase or after a defeat, and 0 again when the player leaves the zone in phase 1, when phase 1 is set, or with a
reset or Lua `ResetEmmyPhase1Mode` (**proven**: `fn_7100552a34`, `fn_71005447a0`, `fn_7100544a24`, L054).

| On top, in this order | Mark | Function, file |
|---|---|---|
| x `fPhase2ProtectionHeadImpactedSpeedFactor` 0.5 for 0.1 after a hit on the protector, while it is on | proven | `fn_710054bf1c` |
| x 2.0 in a `CCharClassEmmyTunnelTransitionTrack` during a chase, 1.3 with the protector destroyed (tunables `fTunnelWalkTransitionSpeedChase...`), eased over 0.2; each phase has a switch, cfg `bFasterChaseTunnelTransitionEnabledPhase1` and `...Phase2` (true) | proven | `fn_710054d16c` |
| / a ratio, 1.0 but on a link with two `CCharClassEmmySmartLinkInvalidZoneTrack` | proven | `fn_710054bf1c`; `fn_710055b6ec`, 811 `SmartLinkZoneSpeed_l55b6ec.cpp` |
| 1.0 instead of all this during a `CCharClassIgnoreEmmySpeedOverrideTrack`, unless out of camera | proven | `fn_71005414c8`, 811 `Vectors_ovb0194.cpp` |
| x `fWaterSpeedFactor` 0.7 in water; x 2 for the Sanc one in some actions while the player hangs on certain magnets; at most 4.0; within the limits of a `CCharClassEmmyClampPhaseDisplacementFactorTrack` | proven; that the flag +0x14510 is water rests on the field's name | `fn_71005414c8`; `fn_71004ffedc`, `src/game/CEmmySancAIComponent/CEmmySancAIComponent_Hang_ovb0133.cpp` |
| + up to 0.8, or 2.5 on a link, by 0.03 a second, while the player stalls, and down again as fast; at most 4.0. Off by default, see "Chase" | proven | `fn_71005421d8`, 811 `Update_l5421d8.cpp` |

"Out of camera" (`fn_710054bcb8`, 811 `IsOutOfView_l54bcb8.cpp`, **proven**) means that a flag of its model allows it
(`fn_7100d7b184`; its meaning: unresolved), the state's whole circle is off camera and the target farther than
`fPhase1OutOfCameraSpeedDeactivateDistance` 1000 or, in phase 2, 1800; with `bOutOfCameraSpeedDeactivateInMiniMap`
(true) also more than 2700 across and 1500 up or down. No target counts as far.

## Differences between the E.M.M.I.

Only in code; each also has its own configuration. All **proven**; slots from the virtual tables.

| E.M.M.I. | What differs | Function, file |
|---|---|---|
| Proto | always ends in `CHASE` when it starts or resets; renews the chase in any state of the central unit; "out of camera" is only the first of its conditions, the flag | `fn_71004faea8`; `fn_7100512e60`; `fn_71004fc7e4`, L04f |
| Cave, Magma | nothing about senses, states or speeds was found but +0x29f24, which Cave sets before its first chase: a chase circle of 15000, and searches that don't end | `fn_71004f0c90`, `src/game/CEmmyCaveAIComponent/CEmmyCaveAIComponent_Start_b49.cpp` |
| Lab | out of water, speeds of its own: tunables `fSpeedBooster...` 0.8 in `PATROL`, 2.1 in `PATROL_SEARCHING`, `SEARCHING` and a phase 1 `CHASE`; the other rows have fields too, with much the same defaults. The tunnel's factor and the link's ratio don't apply to them | `fn_71004f7ca4`, `src/game/CEmmyLabAIComponent/CEmmyLabAIComponent_Speed_l4f7ca4.cpp`; `fn_71004f710c` |
| Forest | in phase 1 it never starts a chase from what it notices, only searches; its cone isn't drawn. On patrol it sees all the same; while searching it only listens, and has its second cone | `fn_71004f2f34`, L04f; `fn_7100515904` |
| Sanc | hears at any distance (15000); the 7.5 above (definition +0x603); 0.5 instead of 2.5 off camera with `bZipLine004Behavior` | `fn_71005001f4`; `fn_71004fe700`, L04f; `fn_71004ffc1c`, L04f |
| Shipyard | always counts the player as reachable (+0x601), hears through the cloak (+0x602), plans no patrol route (+0x600: unresolved, draft) | `fn_7100503f10`; `fn_7100544fb8`; `fn_710054a798` |

## Unresolved

- What starts `PATROL_SEARCHING`; the patrol's route (draft `fn_71005554a0`).
- Which other animations carry the noise, stop-and-search, ignore and cone tracks, and the values each E.M.M.I. ships with.
- What sets +0x14be0, a time during which a player in a tunnel is forgotten: no code that raises it was found.

## Check

[`emmi_cone.cpp`](emmi_cone.cpp) runs the matched code of the cone's rays on a PC, without game files, and fails when
this is wrong: 41 rays, 1.125 degrees apart at 45 degrees, centred on the direction and as long as the radius; the two
sets of kinds they stop at; none with the cone off or the player out of range. The look "all round" passes 220 as
radians, so its rays fall into 8 bundles about 45 degrees apart. From the repository's root:

```
clang++ -std=c++17 -w -Iinclude -o /tmp/cone docs/systems/emmi_cone.cpp \
  src/game/UnkTU818/UnkTU818_SeesTarget_l573a60.cpp && /tmp/cone
```
