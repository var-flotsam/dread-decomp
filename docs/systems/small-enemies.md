# Dropter, Kreep and RockDiver

What starts a dive, where to leave room for it and what happens at a wall, from the code of 2.1.0.
Read the [marks and file kinds](README.md#where-data-takes-over) first. **Proven** describes a path through
code when called. **Default** comes from reflection. The actor definition (`.bmsad`) or tunables can change it.
**Unresolved** includes which path a particular tree (`.bmtre`) takes. No values here were measured in play.

Lengths are game units, times seconds, dt the time passed to a step. Offsets are hexadecimal. Prefix each
seven-digit address with `fn_710` (or find that address in `data/functions/` for a named function).
File names omit `.cpp`. A, D, R and S stand for the directory and file prefix under `src/game/` of
`CDropterAIComponent`, `CDropterDiveAttack`, `CRockDiverAIComponent` and `CRockDiverSpawnPointComponent`.
For example D Aim_l4ea344 means `CDropterDiveAttack/CDropterDiveAttack_Aim_l4ea344.cpp`.
L04e means `src/lifted/lifted_04e.cpp`, C01 means `src/clones/clones_01.cpp`, Stat means
`src/reflection_statics/statics_00.cpp` and Ref means `src/reflection/`.
A slot identifies a call. Where a row says **if** or **candidate**, the call and the function body are
proven separately. The class names and slot counts in `data/vtable_classes.csv` do not show that binding.

## In short

- Leave room behind a Dropter too. For a centred circle the level back sweep reaches about 146 units behind it.
- The ice blast tests Samus on each request for explosion state 1. The first hold wins. Dive state 1 is separate.
- RockDiver uses the first path point for aim and squared distance to the **last** for its wing blend value.

## Types

| Mark | Type | What the code connects | Where |
|---|---|---|---|
| proven | `CDropterAIComponent`, a `CBehaviorTreeAIComponent` | After base setup, checks the definition type and caches it at +14738. Adds the embedded attack at +146c8 to the list and passes it `oDropterDiveAttackDef`. Requires a usable definition. | 04ebee8 Ref CDropterAIComponent, 04ec294 A/fn_71004ec294, 04e8ea0 C01 |
| proven | `CDropterDiveAttack`, a `CAttack` | Its definition is a `CCharClassDropterDiveAttack` nested in `CCharClassDropterAIComponent`. Dive state is at attack +64, explosion state at AI +14864. | 04e8bd4 Ref CDropterDiveAttack, 04eb3c4 Ref CCharClassDropterAIComponent, 04e9b20 D SetState_l4e9b20, 04ec714 A SetState_l4ec714 |
| proven | `eSubspecies` at definition +620 | 0 Dropter, 1 Sharpaw, 2 Iceflea, 0x7fffffff Invalid. The ice explosion switch is a separate field at +50c. | 04eafa0 C01, 04eb3c4 Ref CCharClassDropterAIComponent |
| default | Subspecies and switch | `eSubspecies` Invalid and `bWantsIceExplosion` false. | 04eb3c4 Ref CCharClassDropterAIComponent |
| proven | `CRockDiverAIComponent`, a `CBehaviorTreeAIComponent` | The cast from +10 supplies the `CCharClassRockDiverAIComponent` pointer at +146c8. The distinct `CRockDiverSpawnPointComponent` derives from `CSpawnPointComponent`. | 06630bc Ref CRockDiverAIComponent, 0663340 C02, 0a1af14 Ref CRockDiverSpawnPointComponent |
| proven | Actor components | Life +1b8, player life +1c0, enemy life +1d0, player movement +200, animation +220, AI +240, AI attack +278 and frozen +2c8 are separate cache entries. | 0d78a30 `src/game_s7/fn_7100d78a30.cpp`, `data/reflection_types.csv` |
| proven | Hit before damage | On the enemy life path with an AI definition passing +50, after any +58 ice checks, a present AI gets +240. A nonzero reply stops this hit before ordinary damage. Zero still permits later vetoes. | 115b17c CEnemyLifeComponent_TakeDamage_l15b17c |
| proven | Killing hit | The enemy death path passes the hit to AI +3f0 when AI is present. The Dropter and RockDiver candidates below have different effects. | 115c2b4 CEnemyLifeComponent_Die_l15c2b4 |

The class bases above are also in `data/reflection_types.csv`. For tunable files below, Life and Attack are
Ref `CCharClassLifeComponent_CTunableCharClassLifeComponent` and
`CCharClassAttackComponent_CTunableCharClassAttackComponent`.

| Mark | Tunable | Points by name | Where |
|---|---|---|---|
| default | `fLife…` | Dropter 100, Sharpaw 400, Iceflea 200, RockDiver 50, Kreep 100 | 08b4f88 Life |
| default | `fDamage…Default` and `fDamage…DiveAttack` | Default 20 for each of the five, DiveAttack 40 for Dropter, Sharpaw and Iceflea | 077f768 Attack |
| default | `fDamageIcefleaFreezeTick` | 40 points per request on the Dropter hold path below | 077f768 Attack |
| proven | Warning radius lookup | Subspecies 0 reads the Dropter field, 1 the Sharpaw field, all others the Iceflea field. This lookup alone does not establish when a warning appears. | 04eeb70 L04e, 0418600 L041, 04172e8 Ref CCharClassBlockableWarningRadius_CTunableCharClassBlockableWarningRadius |
| default | Blockable attack warning radii | 700 for all three fields | 04172e8 Ref CCharClassBlockableWarningRadius_CTunableCharClassBlockableWarningRadius |
| unresolved | Actual life and damage | The fields and the attack setup do not identify the shipped life and hit keys. Check the actor definitions and their action hits before assigning those points. | 08b4f88 Life, 077f768 Attack, 04ec294 A/fn_71004ec294 |

## Dropter before the dive

Write A for the owner's present position in the formulas, T for the rounded target point, L for their 3D
distance. D here is the XY part of T − A divided by (its XY length + 0.0001), with z zero. Even when z differs,
the sweeps use XY. See [collision masks](colliders.md#masks).

| Mark | Test | Result | Where |
|---|---|---|---|
| proven | Shared attack test | Must pass first. A conflicting forced attack name can veto. So can a zero from definition +20, but if it uses 03646f4 it always gets 1. The distance tests use +28 and +30. | 04e8f00 L04e, 0360b84 CAttack_CanStartBase_l360b84, 03646f4 L036 |
| default | Selected base switches | Target reachable, on floor and detected checks off. Target not invulnerable, in frustum and in sub-area checks on. The base fields `fMinDistance` and `fMaxDistance` both default to −1. | 0362ef4 Ref CCharClassAttack |
| proven | Target and area gates | With AI outside a blind attack, the reachability, floor and detection switches can require a reachable target, floor distance at most four target radii and detection. The invulnerability veto needs a target with life and also skips blind attacks. With the sub-area check on, the owner must belong to the current sub-area. | 0360b84 CAttack_CanStartBase_l360b84 |
| proven | Range | For each nonnegative bound add target radius (zero without a target). A negative return disables that bound. If +28/+30 select 03646fc/0364704, they read `fMinDistance`/+40 and `fMaxDistance`/+44, so neither limits range by default. View time, facing and preset tests can still apply. | 0360b84 CAttack_CanStartBase_l360b84, 03646fc and 0364704 L036, 0362ef4 Ref CCharClassAttack |
| proven | Iceflea | A Dropter AI at owner +240 with subspecies 2 and explosion state other than 3 refuses. This extra veto requires the type check to pass. The remaining test is the two sweeps. | 04e8f00 L04e, 04ef054 A/CDropterAIComponent |
| proven | Target | Owner +290 present uses its +40 link, even if that yields no actor. Otherwise asks for the player and excludes the owner. No target fails the sweeps. | 0d7c990 L0d7, 0dec788 L0de, 04e8f84 D IsPathClear_l4e8f84, 04e9540 D ChestSweep_l4e9540 |
| proven | Where to aim | Looks up `Chest001`. Uses the target actor's position if +210 is set or movement reports a `CCharClassHangTrack`. Otherwise takes the chest transform's translation (slot +70). No missing-chest fallback there. | 04e8f84 D IsPathClear_l4e8f84, 08640a4 fn_71008640a4, 09e12d0 C03 |
| proven | Rounding and group | Round x, y and z separately to the nearest integer, with ties away from zero. Need a non-null group from target +200, cached at +7f0. The returned hit collider must list that group for the forward test to pass. | 007b4b0 `src/base/UnkUnit55/UnkUnit55_RoundTo10_b50.cpp` (RoundVector3ComponentsHalfAwayFromZero), 10d7a6c CPlayerMovement_CachedComponent, 04e9540 D ChestSweep_l4e9540 |
| proven | Behind | Allow about 146 units behind on a level approach. A radius-40 circle starts at A + 12D and sweeps by (A + 12D − 130D) − A, ending at A − 106D. This estimate takes D as unit length and assumes a centred circle. Any hit under mask 0x80429 fails. | 04e8f84 D IsPathClear_l4e8f84, 0d5babc `src/game_hi/fn_7100d5babc.cpp`, `CVectorOps.h`, 0d6169c L0d6, 0d617d8 logic/collision/CCircleShape2D/fn_7100d617d8 |
| proven | Ahead | Sweep the same circle with the same mask from A by (L + 50)D, about 50 past a level target. Must hit and pass the group test. Aiming repeats just this forward test. | 04e8f84 D IsPathClear_l4e8f84, 04e9540 D ChestSweep_l4e9540 |
| default | Dive definition distances | `fStartAttackDistance` 800, `fMaxAttackTravelDistance` 1200 | 04e8768 Ref CCharClassDropterDiveAttack |
| unresolved | Limits in use | No direct reader of the two dive fields (+ec, +f0) found in the dive or base range tests. The getter bindings are unresolved. Do not use 800 as the entry threshold or 1200 as the flight length. | 04e8768 Ref CCharClassDropterDiveAttack, 0360b84 CAttack_CanStartBase_l360b84, 04ea104 D/fn_71004ea104 |

## Dropter in flight

The request channel is `FullBody` (0xf4061ff25a2163d6). Names here reproduce the request keys by CRC-64
(`src/game/CAccessPointCommanderComponent/UnkStrIdHashedInit.h`). A request alone does not prove playback.
F is the owner's forward matrix column (elements 2, 6, 10). Probe right for positive F.x and left otherwise.

| Mark | Dive state or call | What happens | Where |
|---|---|---|---|
| proven | Start → 0 | Assumes a target. Save owner position S and initial flat direction to T. The constructor already sets 0, so the first start from that state skips `attackinit`. A change back to 0 requests it. | 04e8e50 L04e, 04e997c D Start_ovb0132, 04e9b20 D SetState_l4e9b20 |
| proven | 0, aim again | With a target, save squared XYZ distance from S to the new T even if the sweep fails. Compute flat direction from S too. If x changes sign from the initial direction, reuse the stored dive x, which start leaves intact even between dives. Store the new vector only if the forward sweep from the current owner position passes. | 04ea104 D/fn_71004ea104, 04ea344 D Aim_l4ea344, 04e9540 D ChestSweep_l4e9540, 04e997c D Start_ovb0132 |
| proven | 0, steering | On success clamp y to [−0.7, 0.7] in a copy, divide by the new length plus 0.0001 and request navigation kind 5. State 0 does not itself change to 1 here. | 04ea104 D/fn_71004ea104 |
| proven | Animation notification | Candidate for `CCharClassAIAttackNotificationEvent`: with actor and AI attack component, 11343f0 calls slot +70 of the current attack if present. If that reaches 04eab18, request 1 even on repeat. | 0cacd38 Ref CCharClassAIAttackNotificationEvent, 0cacfdc L0ca, 11343f0 L113, 04eab18 L04e |
| proven | Enter 1 | Steer with the stored vector without the state-0 clamp. Request `attackloop`, then save owner position P as the travel origin, even on repeat. Start leaves the saved reach alone. A state-0 aim sets it to squared distance from S to T. Without a fresh aim the previous or initial value remains. Moving during windup can shift the endpoint. | 04e997c D Start_ovb0132, 04eab18 L04e, 04e9b20 D SetState_l4e9b20, 04ea344 D Aim_l4ea344, 04ea104 D/fn_71004ea104 |
| proven | 1, past the target distance | Once squared XYZ displacement from P **exceeds** the saved square, probe from the owner in XY by 140 times the stored vector (mask 0x80409). Enter 2 either way. A hit selects `attackend`, a miss `attackendfail`. | 04ea104 D/fn_71004ea104, 0d5c518 fn_7100d5c518, 04e9b20 D SetState_l4e9b20 |
| proven | 1, otherwise | Try the next three checks in order. The first success selects `attackend` and enters 2. With all false stay in 1 this step. | 04ea104 D/fn_71004ea104, 04e9b20 D SetState_l4e9b20 |
| proven | First, collision | With a target, sweep from the owner by the XY part of 60F, shape parameter 20, mask 0x80409. A hit suffices. A lost target skips only this check. | 04ea588 D Sweep_l4ea588 |
| proven | Size for the two remaining checks | h comes from owner +1f8. Prefer its +3c0 object over +3b8. Without either use zero. If the selected object's +60 byte is set, call its refresh slot +98 before reading the bounds. Take half the larger of the two box spans. | 0977b20 L097, 04ea7b0 D CheckReach_l4ea7b0 |
| proven | Second, linked area | With a resolved shape, either point outside suffices (slot +50). Test (h + 100) times F from the owner, then the same reach horizontally. No shape skips this veto. | 04ea7b0 D CheckReach_l4ea7b0, 1127ac4 L112 |
| proven | Third, current sub-area | Test h + 120 horizontally. Stop if there is no current sub-area, the kind-4 lookup fails or none of its results matches the current area. | 04ea914 D LeavesArea_l4ea914, 0ee2bd8 UnkTU2577_SubAreaMgr_ovb0189 |
| proven | Landed hit | After the preliminary checks, a target life +188 result of 1 leads to attack +90 and then AI +2c0, each if present. Other results from 1136bb4 skip both. This is separate from a wall hit. | 1136bb4 CAttackComponent_TakeHit_l136bb4, 1134f04 CAIAttackComponent_HandleHit_l134f04 |
| proven | Landed hit during the dive | If +90 calls 04eab24, a landed hit in 1 selects `attackend` and requests 2. A playing `CCharClassForceMoveInDesiredViewDirectionTrack` also allows this outside 1. | 04eab24 L04e, 0c1e968 Ref CCharClassForceMoveInDesiredViewDirectionTrack, 04e9b20 D SetState_l4e9b20 |
| proven | Enter 2 | Request `attackend` with +68 set, `attackendfail` otherwise. Call owner AI +518 and steer horizontally by sign(F.x). | 04e9b20 D SetState_l4e9b20 |
| proven | Enter 3 | Request `relax` in mode 2. Other dive states use mode 0. | 04e9b20 D SetState_l4e9b20 |
| proven | Movement request | Kind 5 calls slot +428 on a present AI. Without the state table it returns. A found state receives the request at +48. If the machine is present, request state 5 even if the lookup failed. A busy machine leaves the ID pending. Otherwise it tries the switch immediately. No flight speed follows from this call. | 06f4b0c CAINavigationComponent_Navigate_l6f4b0c, `UnkUpdatedStateMachine.h`, 04e9b20 D SetState_l4e9b20 |
| proven | Facing the target | With owner +218, sends kind 5 without a direction. The turn sent to actor slot +d8 uses the movement up vector and y rotation +π/2 for a target to the right, −π/2 otherwise. | 04ee590 A Face_l4ee590 |
| proven | AI response to a landed hit | If AI +2c0 calls 04eeed0, after its base call the struck actor must be the current non-null target. With animation, Turn, Bumped, Attack or Push tracks veto. Otherwise face the target and request `attack_bumped`. | 04eeed0 A Hit_b58, 04ee590 A Face_l4ee590, 1134f04 CAIAttackComponent_HandleHit_l134f04 |
| proven | Possible end test for the whole attack | 0362498 returns true only with animation, attack +14 clear and no `CCharClassAttackTrack` playing. It never tests dive state. | 0362498 CAttack_CanStart_b66a2, 0ceda9c Ref CCharClassAttackTrack |
| unresolved | Who starts and finishes it | No direct setter call passing 3 found. The notification, hit and end-test bindings, tree selecting the attack, and exact exit from 2 or 3 remain open. Timing and motion need action files (`.bmsas`, `.bmsact`). | 04e9b20 D SetState_l4e9b20, 04eab18 L04e, 04ea104 D/fn_71004ea104, 0362498 CAttack_CanStart_b66a2 |

## Dropter's ice explosion

This table follows the AI's own state at +14864. The masks test whether **any** of the given bits is set in
the hit at +b4. For the damage names see 08a40c0, `CBasicLifeComponent_DamageFlag_l8a40c0`.

| Mark | State or call | What happens | Where |
|---|---|---|---|
| default | Preparation, explosion, remnant | `fFreezeExplosionPreparationTime` 1.5, `fFreezeExplosionDuration` 0.35, `fFreezeExplosionRemanentDuration` 2, `fFreezeExplosionRadius` 1000 | 04eb3c4 Ref CCharClassDropterAIComponent |
| proven | Reset and melee reaction | Reset sets 3, zero time and count 10, clearing +14860. When melee selects a reaction with animation and AI present, it calls +368. If this runs 04ee434 it sets +14860 even with the ice switch off and tries to face the target. The flag blocks the explosion path below until cleared. | 04ec5f4 L04e, 04ee434 A Start_ovb0131, 093094c CMeleeComponent_React_l93094c, 04ee590 A Face_l4ee590 |
| proven | Killing hit → preparation | If AI +3f0 runs 04ee750, Screw Attack, Shinespark or Speed Booster (0x2008040), the melee flag or `bWantsIceExplosion` off sends the kill to the base instead of preparing ice. Otherwise try to set `bIsDying` (section present and board +e8 clear), turn upright keeping y rotation, request **one point of life** via enemy life +168, mark hit +30 and enter 0. | 04ee750 A Start_ovb0131, 115c2b4 CEnemyLifeComponent_Die_l15c2b4, 116046c CLifeComponent_ApplyDamage_l16046c |
| proven | 0, prepare | Dash melee (0x40000) on that path sets a wait flag. Without the flag, entry loads the preparation timer and requests `0xedd258757f06a48d`. With it, the state changes but that setup waits. | 04ee750 A Start_ovb0131, 04ec714 A SetState_l4ec714 |
| proven | Waiting | While both Push and NoApplyPushAction tracks test positive, return. Once either fails, clear the flag, load the full preparation time, request the same action and return without subtracting dt. | 04ecb8c A Update_l4ecb8c, 110583c C06 |
| proven | 0 → 1 | Ordinary preparation steps request navigation kind 5 with direction (0, 0, 1) and the direction flag at +14 set. The resulting movement is unresolved. For 0, 1 and 2, subtract dt and change state only **below** zero. No overshoot carries over. Every call to the setter with 1 runs the freeze routine before loading the explosion timer, even in state 1. | 04ecb8c A Update_l4ecb8c, 04ec714 A SetState_l4ec714, 04e9b20 D SetState_l4e9b20, 04ea104 D/fn_71004ea104, 06f4b0c CAINavigationComponent_Navigate_l6f4b0c |
| proven | 1 → 2 → 3 | On expiry of 1, release the second effect and load the remnant time. On expiry of 2, request `0x9333bd6838920193`, release the first, set 3 and zero the timer, then call 1160768 on owner +1b8. | 04ecb8c A Update_l4ecb8c, 1160768 L116 |
| proven | Hit during preparation or the blast | If AI +240 runs 04eeae8, state 3 delegates. In 0, 1 or 2, melee or dash melee (0x40800) rebuilds the region and sets off the blast immediately, even restarting it in 1. After this test mask 0x2008040 delegates, otherwise return 2 to stop the hit. No ice-switch check here. | 04eeae8 L04e, 04ec714 A SetState_l4ec714, 115b17c CEnemyLifeComponent_TakeDamage_l15b17c |
| proven | Sub-area change | The manager sends previous and current IDs and a flag (+20) to its sub-area listeners (+a60). When the registered AI listener runs, it calls +6a8. | 0eeaa48 UnkTU2577_Changed_ovb0190, 0ef1608 C05 and `include/base/UnkCloneHelpers.h`, 10f813c UnkTU2702_Ctor_l0f813c, 10fa290 UnkTU2702/fn_71010fa290, 1115fb8 L111 |
| proven | Iceflea on a sub-area change | If +6a8 runs 04eebd0, after the base change call, message +20 set cancels an Iceflea’s preparation (subspecies 2, state 0). Set 3 and zero the timer. With enemy life present, try to clear `bIsDying` and request **maximum life** (+50) via +168. Request `relax` with animation and update the timeline if present. | 04eebd0 A Die_l4eebd0, 1111dc8 UnkTU2702_SubareaChange_l111dc8, 116132c C06, 115deac Ref CLifeComponent, 116046c CLifeComponent_ApplyDamage_l16046c |
| unresolved | Which outcome occurs | The AI slot targets and order of the killing hit versus the melee reaction remain unverified. Reaching 3 alone does not identify death or removal. The cancellation path also reaches 3. | 04ee434 and 04ee750 A Start_ovb0131, 04ecb8c A Update_l4ecb8c, 04eebd0 A Die_l4eebd0 |

### Who is caught

| Mark | Test | Result | Where |
|---|---|---|---|
| proven | Rebuilding the region | On ordinary 0 and 1 steps, count 10 rebuilds and resets to 1 **before** incrementing. Thus successive regular rebuilds can be nine steps apart. Expiry also rebuilds if that step hasn't done so. | 04ec5f4 L04e, 04ecb8c A Update_l4ecb8c |
| proven | Shape | Use `fFreezeExplosionRadius` (definition +524) and mask 0x80409. Each half has 101 fan samples over 100 intervals at angles start − i × π/100 radians, i = 0…100, starting at −π/2 and +π/2 respectively. The number of collision rays cannot be read from that count. The routine combines the two obstacle-dependent outlines. | 04ed238 A BuildShape_l4ed238, 0c66c60 UnkTU2177_CastCone_lc66c60, 0c66b50 UnkTU2177_Path_ovb0255, 04eb3c4 Ref CCharClassDropterAIComponent |
| proven | Actor loop | Requires a current sub-area, a successful kind-4 lookup containing that area and the actor's XY point inside the region. Excludes Robot AI, XParasite AI and Dropter AI with the ice switch on. | 04eddc8 A Freeze_l4eddc8, 04ee92c, 04daf78 and 04eea08 Stat, 0d635b8 L0d6, 01247c8 CPolygonCollection2D_Contains_l1247c8 |
| proven | Freeze or force death | An eligible actor with `CFrozenComponent` gets a request for state 2, counted as frozen. Without that component, enemy life receives `ForceDead(true, false)` at +180 instead. Neither component means neither request. | 04eddc8 A Freeze_l4eddc8, 07f9428 UnkStateMachineSet_b60, 07f9f20 CFrozenComponent/fn_71007f9f20, 1161700 CLifeComponent_ReadProps, 115deac Ref CLifeComponent |
| default | Enemy freeze | `fTotalFreezeTime` 4 seconds. Actual duration is unresolved. | 07ed97c Ref CCharClassFrozenComponent |
| proven | Separate player test | Check Samus on each request for 1. Merely walking into the lingering ice does not repeat this check. Need player, player movement and point inside. Speed Booster or Shinespark in state 6 spares her here (outer 7 uses the substate if present). Send life +188 a zero-amount hit with ID `frozen` and impact `frozen_impact` before asking movement for a hold. | 04eddc8 A Freeze_l4eddc8, 10da220 UnkTU2689_Hold_l0da220, 04ec714 A SetState_l4ec714, 04ecb8c A Update_l4ecb8c, 04ef1e0 L04e, 08c1538 L08c |
| default | Dropter hold | `fMaxFreezeTime` 3, `fMinFreezeTime` 1, `fDamageIcefleaFreezeTick` 40 points. Player movement supplies the tick interval `fTimeToFrozenDamage` 0.5 for both paths. | 04eb3c4 Ref CCharClassDropterAIComponent, 077f768 Attack, 10d4bb8 Ref CPlayerMovement_CTunablePlayerMovement |
| default | Player reaction hold | E.M.M.I. tunables `fIceIgnoreInputTimeMax` and `fIceIgnoreInputTimeMin` both 0.8. Player `fFrozenDamage` 25 points. | 0537ce8 Ref CEmmyAIComponent_CTunableEmmyAIComponent, 10d4bb8 Ref CPlayerMovement_CTunablePlayerMovement |
| proven | Can the hit start a hold first? | If +188 runs 1165f30, a living player with life flag +64 set or +68 positive can reject the hit early (mode 0, request +29 clear). At the reaction test, hit +18 set also allows a reaction when free of a grab, even if the ordinary timer test failed. With life positive a reaction calls +1b0 unless `CCharClassConvertToMbOnDamageTrack` diverts it. | 04eddc8 A Freeze_l4eddc8, 1165f30 CPlayerLifeComponent_TakeDamage_l165f30, 1161088 CLifeComponent/fn_7101161088, 113d83c L113 |
| proven | Player reaction | If +1b0 runs 1167348 it calls movement +3c8 when present. If this reaches 10dc968, the matching `frozen` ID at hit +b8 requests the player reaction hold. 09ed484 also calls 10dc968 before consulting the movement state on a false result. | 1167348 CPlayerLifeComponent_OnDamage_l167348, 10dc968 UnkTU2689_Movement_ovb0204, 09ed484 L09e, 04f4040 L04f, 04ef1e0 L04e, 00003d4 `src/base/global/fn_71000003d4.cpp` |
| proven | First hold | An active hold rejects any restart. If the reaction starts one, its values win. If Samus is still free after the impact, the direct Dropter call starts the hold with its own values instead. Each new hold saves max, min and damage, zeroes progress and damage timer and starts quiet time at the largest finite float. | 04eddc8 A Freeze_l4eddc8, 04ebbf0 L04e, 078e180 L078, 10da220 UnkTU2689_Hold_l0da220, 10dc968 UnkTU2689_Movement_ovb0204 |
| proven | Recovery step | Owner +260 with either +c8 or +d0 link resolving releases an active hold with kind 2. If still active, progress needs movement +3a8 or +18d0. Add dt to quiet time, reset it on any entry outside the list below and empty the queue. | 10da7a8 L10d, 113d83c L113, 10da978 UnkTU2689_Recover_l0da978, 10d7d0c UnkTU2689_Release_l0d7d0c |
| proven | Kinds that leave quiet time alone | In hex, 0, 4, 8, 10, 20, 40, 80, 80000, 4000000, 8000000. Above 0.1 s quiet add dt to progress, otherwise add max × dt / min (no zero guard). At or above max release with kind 0. At 3 and 1 the second rate is triple. At 0.8 and 0.8 the rates are equal. | 10da978 UnkTU2689_Recover_l0da978 |
| proven | Damage step | After a kind-0 release the same step still tests damage without rechecking the active flag. Release clears that flag and progress but leaves the amount and timer. For positive damage, a zero timer reloads the interval and sends a request with mask 0x10000000 to owner +1c0 slot +188. With positive damage and a nonzero timer, subtract dt down to zero and defer the request. | 10da978 UnkTU2689_Recover_l0da978, 10d7d0c UnkTU2689_Release_l0d7d0c |
| unresolved | Damage actually taken | The player life and movement overrides at +188, +1b0 and +3c8 are unverified. These paths alone cannot say which hold normally wins, how long Samus stays frozen or how many ticks cost life. Update cadence and queued inputs also matter. | 04eddc8 A Freeze_l4eddc8, 10da978 UnkTU2689_Recover_l0da978, 1165f30 CPlayerLifeComponent_TakeDamage_l165f30, 1167348 CPlayerLifeComponent_OnDamage_l167348 |

## RockDiver

### The path and the wings

| Mark | State or test | What happens | Where |
|---|---|---|---|
| default | Definition and tunable | `fCloseWingsStartDistance` 150 units, `fMotionSpeed` 0 | 066259c and 06628c4 Ref CCharClassRockDiverAIComponent |
| proven | Reset to 0 | Initialize aim to 0.5 and wing ratio to 1. Requires animation and its property bag. Writes `JumpUpDownBlendingFactor` and `OpenCloseWingsBlendingFactor` even when +1350 yields no actor. These writes alone do not establish animation playback. | 06633b8 R Aim_l6633b8, 0663e80 L066, 033187c CAbilityShinespark_WriteValue_l33187c |
| proven | Linked actor | Assumes a valid `LOGICPATH` holder, nonempty path 0 and valid endpoints. Cache the **last** point and the square of the class distance. For aim, divide the XYZ offset from the owner to the **first** point by (offset length + 0.0001). | 06633b8 R Aim_l6633b8, 0382150 Stat, `include/base/math/CVectorOps.h` |
| proven | Aim | Take the angle in degrees from F to that direction, using the dot product divided by both lengths and bounding the cosine at ±1. Negate for a negative dot with matrix column (1, 5, 9). Write (signed degrees + 45) / 90 without clamping. No zero-length guard in the angle. | 06633b8 R Aim_l6633b8 |
| proven | Animation notification, 0 → 1 → 2 | Candidate for `CCharClassAINotificationEvent`: call AI +1c0 if AI exists. If this selects 0663d2c, the first notification in 0 enables wing updates (1), the next ends them (2). Other states stay unchanged. | 0663d2c R b34, 066369c R Proximity_ovb0105, 0b98a68 Ref CCharClassAINotificationEvent, 0b98d0c L0b9 |
| proven | Only in 1 | After the base step, assume the endpoint and denominator have been cached. The unlinked reset skips that setup. If squared XYZ distance to the endpoint is at most the **current** squared class distance, divide that squared XYZ distance by the **cached** square, clamp to [0, 1] and write the ratio. Otherwise leave it alone. No zero denominator check. | 066369c R Proximity_ovb0105, 06633b8 R Aim_l6633b8 |
| proven | Contact while airborne or against a steep surface | After the initial contact veto and a nonzero base result, a present AI gets +2b0 if movement +f9 is set or the absolute value of contact +30 (normal y in the surface response) is below 0.4. | 10cb304 CEnemyMovement_Core_ovb0013, 0663780 R Surface_l663780, `data/class_members.csv` (CMovementComponent) |
| proven | Surface response | If +2b0 calls 0663780, request `0xb7b132b204e40961` with animation present and its action test false. Aim against the hit normal even without a new request. The write assumes animation exists. | 0663780 R Surface_l663780, 117ae38 L117 |
| proven | Surface effect | If the effect object resolves, it receives hit point plus normal at slot +10, (0, 0, atan2(normal.y, normal.x) + 1.57 radians) at +18 and (1, 1, 1) at +20. The slot implementations remain unresolved. | 0663780 R Surface_l663780 |
| proven | Hits before the first phase change | If AI +240 runs 0663b34 and the state after its base call is 0, Power Bomb, Screw Attack, Wave Beam, Shinespark, Hyper Beam, Speed Booster or Diffusion Beam (any bit in 0x0a019060) stops ordinary damage here. After the base call, clear hit +f5 and return 6. The separate 0663cf4 writes 1 to its output and returns 1 on that state and mask. Otherwise keep the base results. | 0663b34 and 0663cf4 L066, 115b17c CEnemyLifeComponent_TakeDamage_l15b17c, 08a40c0 CBasicLifeComponent_DamageFlag_l8a40c0 |
| proven | Killing hit | If +3f0 calls 0663b90, after the base call require +15d0 clear and owner +220 and +1f0 present. On `CCharClassTweakDeathActionTrack`, send `DeathFreeze` and pass false to 024fa0c on +1f0. Otherwise request `death`. | 0663b90 R Send_b57, 0663e80 L066, 024fa0c fn_710024fa0c, 115c2b4 CEnemyLifeComponent_Die_l15c2b4 |
| unresolved | Attack and movement | Exact slot bindings, authored notification times and the path traversal rule remain open. The speed getter alone does not tie the tunable to flight. Need the tree, navigation and action tracks. | 0663d2c R b34, 06633b8 R Aim_l6633b8, 0663780 R Surface_l663780, 0662e7c and 0662fd0 L066 |

### The spawn point

See [the kinds of spawn point](spawning.md#the-kinds) for the base gates, area names and when the delay is
loaded. The distance test applies only in the inner area.

| Mark | Test | Result | Where |
|---|---|---|---|
| default | `fTimeToSpawn` | 5 seconds | 0a1b008 Ref CRockDiverSpawnPointComponent |
| proven | Delay | The reload copies that field into the remaining time after the base call. The step subtracts dt only from a positive value, without clamping. | 0a1b580 and 0a1b5a8 L0a1 |
| proven | Inner area | Required even for continuation. Inside it, player distance in XYZ from the stored point strictly below the threshold disarms, even inside both areas. Equality passes the distance test. Area membership itself uses XY. | 0a1b2e4 S CanSpawn_la1b2e4 |
| proven | Outer area | Outside the inner area, only an armed point with the player inside the outer area can continue. It skips the distance test. Failing the area alternatives clears the latch. | 0a1b2e4 S CanSpawn_la1b2e4 |
| proven | With either alternative | Failed base readiness, positive remaining time or Optic Camouflage in state 6 (outer state 7 uses its substate if present) returns false without clearing an existing latch here. Success sets it. | 0a1b2e4 S CanSpawn_la1b2e4, 0df5740 in `src/game_aca57c/fn_7100df5308.cpp` |
| unresolved | Exact clearance | The stored point is the spawn actor's position plus F times the same scalar that is squared for the distance check. Both readers use external float `g_unk_7101a8ca68`. Its value is missing. | 0a1b260 L0a1, 0a1b2e4 S CanSpawn_la1b2e4 |

## Kreep

**Proven** — `CKreepStoreHomePosAction` extends `CBaseAction` (06091ec Ref behaviortree_CKreepStoreHomePosAction).
**Unresolved** — Kreep's states, movement and attack need actor, tree and action data. See the binding problem below.

## Shared behavior tree conditions and actions

Checked direct class names, reflected getters and calls into `src/game/behaviortree/` in the enemy units,
including their lifted routines. A shared helper alone cannot identify a node in a shipped tree.

| Mark | Enemy | What can be identified | Where |
|---|---|---|---|
| unresolved | Dropter | No specific shared condition or action identified. The AI step calls the common update and the attack is registered directly. Neither gives the node that selects the attack. | 04ecb8c A Update_l4ecb8c, 0369c44 fn_7100369c44, 04ec294 A/fn_71004ec294 |
| unresolved | RockDiver | No specific node identified. The helper declared in `CGoToWallFronPathAction.h` looks up a `CLogicPathComponent`. Calling it doesn't demonstrate that action runs. | 06633b8 R Aim_l6633b8, 0382150 Stat, 066369c R Proximity_ovb0105 |
| unresolved | Kreep | The named action's unit tests for `CSabotoruAIComponent` before calling a helper that can write `vHomePos`. No verified Kreep binding or other shared node follows from the two handlers. | 0609468 and 06094e0 L060, 0677dd4 Ref CSabotoruAIComponent, 06798b8 CSabotoruAIComponent_HomePos_A3_b75 |

## A check without game files

[`rock_diver.cpp`](rock_diver.cpp) models the blends in 06633b8 and 066369c with finite inputs, nonzero angle vectors
and a positive cached square. It supplies synthetic directions directly and runs no path or animation. With the default
distance cached and unchanged, 150 gives 1, 75 gives 0.25 and 0 gives 0. Beyond 150 the old value survives.

```sh
c++ -std=c++17 rock_diver.cpp -o /tmp/rock_diver && /tmp/rock_diver
```
