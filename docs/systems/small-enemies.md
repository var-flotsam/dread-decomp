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

## In short

- Dropter tests both behind and in front before diving. During the dive it can turn out early at a boundary.
- Every request for explosion state 1 runs the freeze test, even on repeat. Dive state 1 is separate.
- RockDiver uses the first path point for aim and squared distance to the **last** for its wing blend value.

## Types

| Mark | Type | What the code connects | Where |
|---|---|---|---|
| proven | `CDropterAIComponent`, a `CBehaviorTreeAIComponent` | After base setup, checks the definition type and caches it at +14738. Adds the embedded attack at +146c8 to the list and passes it `oDropterDiveAttackDef`. Requires a usable definition. | 04ebee8 Ref CDropterAIComponent, 04ec294 A/fn_71004ec294, 04e8ea0 C01 |
| proven | `CDropterDiveAttack`, a `CAttack` | Its definition is a `CCharClassDropterDiveAttack` nested in `CCharClassDropterAIComponent`. Dive state is at attack +64, explosion state at AI +14864. | 04e8bd4 Ref CDropterDiveAttack, 04eb3c4 Ref CCharClassDropterAIComponent, 04e9b20 D SetState_l4e9b20, 04ec714 A SetState_l4ec714 |
| proven | `eSubspecies` at definition +620 | 0 Dropter, 1 Sharpaw, 2 Iceflea, 0x7fffffff Invalid. The ice explosion switch is a separate field at +50c. | 04eafa0 C01, 04eb3c4 Ref CCharClassDropterAIComponent |
| default | Subspecies and switch | `eSubspecies` Invalid and `bWantsIceExplosion` false. | 04eb3c4 Ref CCharClassDropterAIComponent |
| proven | `CRockDiverAIComponent`, a `CBehaviorTreeAIComponent` | The cast from +10 supplies the `CCharClassRockDiverAIComponent` pointer at +146c8. The distinct `CRockDiverSpawnPointComponent` derives from `CSpawnPointComponent`. | 06630bc Ref CRockDiverAIComponent, 0663340 C02, 0a1af14 Ref CRockDiverSpawnPointComponent |

The class bases above are also in `data/reflection_types.csv`. For tunable files below, Life and Attack are
Ref `CCharClassLifeComponent_CTunableCharClassLifeComponent` and
`CCharClassAttackComponent_CTunableCharClassAttackComponent`.

| Mark | Tunable | Points by name | Where |
|---|---|---|---|
| default | `fLife…` | Dropter 100, Sharpaw 400, Iceflea 200, RockDiver 50, Kreep 100 | 08b4f88 Life |
| default | `fDamage…Default` and `fDamage…DiveAttack` | Default 20 for each of the five, DiveAttack 40 for Dropter, Sharpaw and Iceflea | 077f768 Attack |
| proven | Warning radius lookup | Subspecies 0 reads the Dropter field, 1 the Sharpaw field, all others the Iceflea field. This lookup alone does not establish when a warning appears. | 04eeb70 L04e, 0418600 L041, 04172e8 Ref CCharClassBlockableWarningRadius_CTunableCharClassBlockableWarningRadius |
| default | Blockable attack warning radii | 700 for all three fields | 04172e8 Ref CCharClassBlockableWarningRadius_CTunableCharClassBlockableWarningRadius |
| unresolved | Actual life and damage | The fields and the attack setup do not identify the shipped life and hit keys. Check the actor definitions and their action hits before assigning those points. | 08b4f88 Life, 077f768 Attack, 04ec294 A/fn_71004ec294 |

## Dropter before the dive

Write A for the owner's present position in the formulas, T for the rounded target point, L for their 3D
distance. D here is the XY part of T − A divided by (its XY length + 0.0001), with z zero. Even when z differs,
the sweeps use XY. See [collision masks](colliders.md#masks).

| Mark | Test | Result | Where |
|---|---|---|---|
| proven | Shared attack test | Must pass first. Selected vetoes include a zero return from definition slot +20 and a conflicting forced attack name. The base also has conditional range tests using slots +28 and +30. | 04e8f00 L04e, 0360b84 CAttack_CanStartBase_l360b84 |
| default | Selected base switches | Target reachable, on floor and detected checks off. Target not invulnerable, in frustum and in sub-area checks on. The base fields `fMinDistance` and `fMaxDistance` both default to −1. | 0362ef4 Ref CCharClassAttack |
| proven | Target and area gates | With AI outside a blind attack, the reachability, floor and detection switches can require a reachable target, floor distance at most four target radii and detection. The invulnerability veto needs a target with life and also skips blind attacks. With the sub-area check on, the owner must belong to the current sub-area. | 0360b84 CAttack_CanStartBase_l360b84 |
| proven | Range | Each nonnegative distance from +28 or +30 gets the target radius added (zero without target). A negative return gives −1 for that bound. Other conditional tests include time in view, facing and preset acceptance. | 0360b84 CAttack_CanStartBase_l360b84 |
| proven | Iceflea | A Dropter AI at owner +240 with subspecies 2 and explosion state other than 3 refuses. This extra veto requires the type check to pass. The remaining test is the two sweeps. | 04e8f00 L04e, 04ef054 A/CDropterAIComponent |
| proven | Target | Owner +290 present uses its +40 link, even if that yields no actor. Otherwise asks for the player and excludes the owner. No target fails the sweeps. | 0d7c990 L0d7, 0dec788 L0de, 04e8f84 D IsPathClear_l4e8f84, 04e9540 D ChestSweep_l4e9540 |
| proven | Where to aim | Looks up `Chest001`. Uses the target actor's position if +210 is set or movement reports a `CCharClassHangTrack`. Otherwise takes the chest transform's translation (slot +70). No missing-chest fallback there. | 04e8f84 D IsPathClear_l4e8f84, 08640a4 fn_71008640a4, 09e12d0 C03 |
| proven | Rounding and group | Round x, y and z separately to the nearest integer, with ties away from zero. Need a non-null group from target +200, cached at +7f0. The returned hit collider must list that group for the forward test to pass. | 007b4b0 `src/base/UnkUnit55/UnkUnit55_RoundTo10_b50.cpp` (RoundVector3ComponentsHalfAwayFromZero), 10d7a6c CPlayerMovement_CachedComponent, 04e9540 D ChestSweep_l4e9540 |
| proven | Behind | Shape parameter 40, mask 0x80429. Supply a transform at A + 12D and a displacement of (A + 12D − 130D) − A, about −118D. Any hit fails. | 04e8f84 D IsPathClear_l4e8f84, 0d5babc fn_7100d5babc, `CVectorOps.h` |
| proven | Ahead | Same shape parameter and mask, from A with displacement (L + 50)D. Must hit and pass the group test. The shorter routine used in aiming runs just this forward test. | 04e8f84 D IsPathClear_l4e8f84, 04e9540 D ChestSweep_l4e9540 |
| default | Attack distances | `fStartAttackDistance` 800, `fMaxAttackTravelDistance` 1200 | 04e8768 Ref CCharClassDropterDiveAttack |
| unresolved | Limits in use | Checked the two field offsets in the dive unit and the base's distance calls. No binding established from those fields to those slots or to the travel test below. | 04e8768 Ref CCharClassDropterDiveAttack, 0360b84 CAttack_CanStartBase_l360b84, 04ea104 D/fn_71004ea104 |

## Dropter in flight

These dive action numbers are requests, all on `0xf4061ff25a2163d6`. F denotes the owner's forward matrix column
(elements 2, 6, 10). Probe right for positive F.x and left otherwise, including zero.

| Mark | Dive state or call | What happens | Where |
|---|---|---|---|
| proven | Start → 0 | Assumes a target. Saves owner position S and initial flat direction to T. Requests 0 only on change, so a state already at zero skips the action. An actual entry requests `0xa4dcb5d1eacce1d8`. | 04e8e50 L04e, 04e997c D Start_ovb0132, 04e9b20 D SetState_l4e9b20 |
| proven | 0, aim again | Requires a target. Compute the flat direction and squared XYZ distance to the new T from saved start S. If the x sign differs from the initial sign, reuse the previous dive x. Save the squared distance even on failure. Store the direction only if a fresh forward sweep from the owner's **current** position passes. | 04ea104 D/fn_71004ea104, 04ea344 D Aim_l4ea344, 04e9540 D ChestSweep_l4e9540 |
| proven | 0, steering | On success clamp y to [−0.7, 0.7] in a copy, divide by the new length plus 0.0001 and request navigation kind 5. State 0 does not itself change to 1 here. | 04ea104 D/fn_71004ea104 |
| proven | Enter 1 | A separate call selects 1 even on repeat. Steer with the stored vector, request `0xe2fc8e7f4b5bcc27`, then record the owner's position P. P is the origin for distance travelled. | 04eab18 L04e, 04e9b20 D SetState_l4e9b20 |
| proven | 1, past the target distance | Only when squared XYZ displacement from P **exceeds** the saved square, test an XY segment from the owner along 140 times the stored vector with mask 0x80409. Set +68 to the result and enter 2 even on a miss. | 04ea104 D/fn_71004ea104, 0d5c518 fn_7100d5c518 |
| proven | 1, otherwise | Try the three checks below in order. First true sets +68 and enters 2. With all false this step leaves the dive in 1. | 04ea104 D/fn_71004ea104 |
| proven | First, collision | With a target, sweep from the owner by the XY part of 60F, shape parameter 20, mask 0x80409. A hit suffices. A lost target skips only this check. | 04ea588 D Sweep_l4ea588 |
| proven | Size for the two remaining checks | h comes from owner +1f8. Prefer its +3c0 object over +3b8. Without either use zero. If the selected object's +60 byte is set, call its refresh slot +98 before reading the bounds. Take half the larger of the two box spans. | 0977b20 L097, 04ea7b0 D CheckReach_l4ea7b0 |
| proven | Second, linked area | With a resolved shape, either point outside suffices (slot +50). Test (h + 100) times F from the owner, then the same reach horizontally. No shape skips this veto. | 04ea7b0 D CheckReach_l4ea7b0, 1127ac4 L112 |
| proven | Third, current sub-area | Test h + 120 horizontally. Stop if there is no current sub-area, the kind-4 lookup fails or none of its results matches the current area. | 04ea914 D LeavesArea_l4ea914, 0ee2bd8 UnkTU2577_SubAreaMgr_ovb0189 |
| proven | Another way to 2 | In 1, or with a `CCharClassForceMoveInDesiredViewDirectionTrack` playing, this handler sets +68 and requests 2. | 04eab24 L04e, 0c1e968 Ref CCharClassForceMoveInDesiredViewDirectionTrack |
| proven | Enter 2 | +68 set requests `0x57283d1470fff249`, clear requests `0x786c27607cd83bc5`. Call owner AI slot +518 and steer horizontally by sign(F.x). | 04e9b20 D SetState_l4e9b20 |
| proven | Enter 3 | Requests `0xe2ea001660c8ac66` in mode 2. The other dive states use mode 0. | 04e9b20 D SetState_l4e9b20 |
| proven | Movement request | Kind 5 calls slot +428 on a present AI. Without the state table it returns. A found state receives the request at +48. If the machine is present, request state 5 even if the lookup failed. A busy machine leaves the ID pending. Otherwise it tries the switch immediately. No flight speed follows from this call. | 06f4b0c CAINavigationComponent_Navigate_l6f4b0c, `UnkUpdatedStateMachine.h`, 04e9b20 D SetState_l4e9b20 |
| proven | Facing the target | With owner +218, sends kind 5 without a direction. The turn sent to actor slot +d8 uses the movement up vector and y rotation +π/2 for a target to the right, −π/2 otherwise. | 04ee590 A Face_l4ee590 |
| proven | Contact handler | After the base call, requires the current target as the non-null actor. With animation, Turn, Bumped, Attack or Push tracks veto. Otherwise face the target and request `0x48a94369af012f6e`. | 04eeed0 A Hit_b58, 04ee590 A Face_l4ee590 |
| unresolved | Who starts and finishes it | Direct setter callers and the step don't settle the trigger for 1, entry into 3, or when 2 and 3 end. Need the virtual bindings, tree and action events. Frame timing and motion need the action files (`.bmsas`, `.bmsact`). | 04e9b20 D SetState_l4e9b20, 04eab18 L04e, 04ea104 D/fn_71004ea104 |

## Dropter's ice explosion

This table follows the AI's own state at +14864. The masks test whether **any** of the given bits is set in
the message word at +b4. The two +b4 handlers have different effects.

| Mark | State or call | What happens | Where |
|---|---|---|---|
| default | Preparation, explosion, remnant | `fFreezeExplosionPreparationTime` 1.5, `fFreezeExplosionDuration` 0.35, `fFreezeExplosionRemanentDuration` 2, `fFreezeExplosionRadius` 1000 | 04eb3c4 Ref CCharClassDropterAIComponent |
| proven | Reset | Sets state 3, timer zero, count 10 and clears +14860. A separate start handler sets +14860 even when the ice switch is off, then calls the facing routine. | 04ec5f4 L04e, 04ee434 A Start_ovb0131 |
| proven | Message that can start 0 | With `bWantsIceExplosion` off, the handler delegates to the base regardless of subspecies. With it on, the handler still delegates if mask 0x2008040 hits or +14860 is set. Otherwise try to write `bIsDying` true (section present, board +e8 clear), keep y rotation and zero x and z, call the +1d0 object's +168 slot with true and 1, mark message +30 and enter 0. | 04ee750 A Start_ovb0131 |
| proven | 0, prepare | Mask 0x40000 on that path sets a wait flag. Without the flag, entry loads the preparation timer and requests `0xedd258757f06a48d`. With it, the state changes but that setup waits. | 04ee750 A Start_ovb0131, 04ec714 A SetState_l4ec714 |
| proven | Waiting | While both Push and NoApplyPushAction tracks test positive, return. Once either fails, clear the flag, load the full preparation time, request the same action and return without subtracting dt. | 04ecb8c A Update_l4ecb8c, 110583c C06 |
| proven | 0 → 1 | Ordinary preparation steps request navigation kind 5 with direction (0, 0, 1) and the direction flag at +14 set. The resulting movement is unresolved. For 0, 1 and 2, subtract dt and change state only **below** zero. No overshoot carries over. Every call to the setter with 1 runs the freeze routine before loading the explosion timer, even in state 1. | 04ecb8c A Update_l4ecb8c, 04ec714 A SetState_l4ec714, 04e9b20 D SetState_l4e9b20, 04ea104 D/fn_71004ea104, 06f4b0c CAINavigationComponent_Navigate_l6f4b0c |
| proven | 1 → 2 → 3 | On expiry of 1, release the second effect and load the remnant time. On expiry of 2, request `0x9333bd6838920193`, release the first, set 3 and zero the timer, then call 1160768 on owner +1b8. | 04ecb8c A Update_l4ecb8c, 1160768 L116 |
| proven | Other message, fast path to 1 | State 3 delegates. Otherwise mask 0x40800 rebuilds the region and requests 1, so it can repeat the freeze test and restart the timer. Then mask 0x2008040 delegates, else return 2. This path does not retest the switch. | 04eeae8 L04e, 04ec714 A SetState_l4ec714 |
| proven | Iceflea shortcut 0 → 3 | After the base handler, message +20 set with subspecies 2 in state 0 sets 3 and zero time. Only with owner +1d0 does it go on to try clearing `bIsDying`, call slot +168 and send optional animation and timeline requests. | 04eebd0 A Die_l4eebd0 |
| unresolved | Message order and outcome | The reset, start and message paths alone do not establish which messages arrive before +14860 is set, or whether entering 3 kills the actor. Need callback bindings and a trace of the hit. | 04ee434 and 04ee750 A Start_ovb0131, 04ecb8c A Update_l4ecb8c |

### Who is caught

| Mark | Test | Result | Where |
|---|---|---|---|
| proven | Rebuilding the region | On ordinary 0 and 1 steps, count 10 rebuilds and resets to 1 **before** incrementing. Thus successive regular rebuilds can be nine steps apart. Expiry also rebuilds if that step hasn't done so. | 04ec5f4 L04e, 04ecb8c A Update_l4ecb8c |
| proven | Shape | Use `fFreezeExplosionRadius` (definition +524) and mask 0x80409. Each half has 101 fan samples over 100 intervals at angles start − i × π/100 radians, i = 0…100, starting at −π/2 and +π/2 respectively. The number of collision rays cannot be read from that count. The routine combines the two obstacle-dependent outlines. | 04ed238 A BuildShape_l4ed238, 0c66c60 UnkTU2177_CastCone_lc66c60, 0c66b50 UnkTU2177_Path_ovb0255, 04eb3c4 Ref CCharClassDropterAIComponent |
| proven | Actor loop | Requires a current sub-area, a successful kind-4 lookup containing that area and the actor's XY point inside the region. Excludes Robot AI, XParasite AI and Dropter AI with the ice switch on. | 04eddc8 A Freeze_l4eddc8, 04ee92c, 04daf78 and 04eea08 Stat, 0d635b8 L0d6, 01247c8 CPolygonCollection2D_Contains_l1247c8 |
| proven | Actor response | With +2c8, request state 2 there. Otherwise, with +1d0, call its +180 slot with true and false. An actor with neither gets neither call. | 04eddc8 A Freeze_l4eddc8, 07f9428 UnkStateMachineSet_b60 |
| proven | Separate player test | Requires player, +200 and a point inside the region. Speed Booster or Shinespark in state 6 spares the player here (outer state 7 uses the substate if present). Calls slot +188 on +1b8 with `frozen_impact`, then requests a hold on +200. | 04eddc8 A Freeze_l4eddc8, 10da220 UnkTU2689_Hold_l0da220 |
| default | Hold and damage | `fMaxFreezeTime` 3, `fMinFreezeTime` 1, `fDamageIcefleaFreezeTick` 40, `fTimeToFrozenDamage` 0.5 | 04eb3c4 Ref CCharClassDropterAIComponent, 077f768 Attack, 10d4bb8 Ref CPlayerMovement_CTunablePlayerMovement |
| proven | First hold | The impact request comes first. If already held, the hold routine returns without restarting the hold. A new hold saves max, min and the Iceflea tick amount. Progress and damage timer start at zero, quiet time at the largest finite float. | 04eddc8 A Freeze_l4eddc8, 04ebbf0 L04e, 078e180 L078, 10da220 UnkTU2689_Hold_l0da220 |
| proven | Recovery step | Owner +260 with either +c8 or +d0 link resolving releases an active hold with kind 2. If still active, progress needs movement +3a8 or +18d0. Add dt to quiet time, reset it on any entry outside the list below and empty the queue. | 10da7a8 L10d, 113d83c L113, 10da978 UnkTU2689_Recover_l0da978, 10d7d0c UnkTU2689_Release_l0d7d0c |
| proven | Kinds that leave quiet time alone | In hex, 0, 4, 8, 10, 20, 40, 80, 80000, 4000000, 8000000. Above 0.1 s quiet add dt to progress, otherwise add max × dt / min (no zero guard). At or above max release with kind 0. With defaults the second rate is three times the first. | 10da978 UnkTU2689_Recover_l0da978 |
| proven | Damage step | After a kind-0 release the same step still tests damage without rechecking the active flag. Release clears that flag and progress but leaves the amount and timer. For positive damage, a zero timer reloads the interval and sends a request with mask 0x10000000 to owner +1c0 slot +188. With positive damage and a nonzero timer, subtract dt down to zero and defer the request. | 10da978 UnkTU2689_Recover_l0da978, 10d7d0c UnkTU2689_Release_l0d7d0c |
| unresolved | Damage actually taken | Request construction and the hold do not settle the life receiver's response, the number of ticks or the player's effective freeze time. Check the receiver, update cadence and queued inputs. | 04eddc8 A Freeze_l4eddc8, 10da978 UnkTU2689_Recover_l0da978 |

## RockDiver

### The path and the wings

| Mark | State or test | What happens | Where |
|---|---|---|---|
| default | Definition and tunable | `fCloseWingsStartDistance` 150 units, `fMotionSpeed` 0 | 066259c and 06628c4 Ref CCharClassRockDiverAIComponent |
| proven | Reset to 0 | Initialize aim to 0.5 and wing ratio to 1. Requires animation and its property bag. Writes `JumpUpDownBlendingFactor` and `OpenCloseWingsBlendingFactor` even when +1350 yields no actor. These writes alone do not establish animation playback. | 06633b8 R Aim_l6633b8, 0663e80 L066, 033187c CAbilityShinespark_WriteValue_l33187c |
| proven | Linked actor | Assumes a valid `LOGICPATH` holder, nonempty path 0 and valid endpoints. Cache the **last** point and the square of the class distance. For aim, divide the XYZ offset from the owner to the **first** point by (offset length + 0.0001). | 06633b8 R Aim_l6633b8, 0382150 Stat, `include/base/math/CVectorOps.h` |
| proven | Aim | Take the angle in degrees from F to that direction, using the dot product divided by both lengths and bounding the cosine at ±1. Negate for a negative dot with matrix column (1, 5, 9). Write (signed degrees + 45) / 90 without clamping. No zero-length guard in the angle. | 06633b8 R Aim_l6633b8 |
| proven | 0 → 1 → 2 | Each call advances 0 to 1 or 1 to 2, leaving other values alone. This state at +146dc gates the wing update. | 0663d2c R b34, 066369c R Proximity_ovb0105 |
| proven | Only in 1 | After the base step, assume the endpoint and denominator have been cached. The unlinked reset skips that setup. If squared XYZ distance to the endpoint is at most the **current** squared class distance, divide that squared XYZ distance by the **cached** square, clamp to [0, 1] and write the ratio. Otherwise leave it alone. No zero denominator check. | 066369c R Proximity_ovb0105, 06633b8 R Aim_l6633b8 |
| proven | Surface response | If animation exists and the action test is false, request `0xb7b132b204e40961`. Recompute aim using the **negative** hit normal, even if no new request. This write assumes animation exists. | 0663780 R Surface_l663780, 117ae38 L117 |
| proven | Surface effect | If the effect object resolves, it receives hit point plus normal at slot +10, (0, 0, atan2(normal.y, normal.x) + 1.57 radians) at +18 and (1, 1, 1) at +20. The slot implementations remain unresolved. | 0663780 R Surface_l663780 |
| proven | State 0 hit tests | With any bit of 0x0a019060 in the message at +b4, one handler after the base clears byte +f5 and returns 6, another writes 1 to its output and returns 1. Otherwise use the base results. | 0663b34 and 0663cf4 L066 |
| proven | Animation response after the base | Requires +15d0 clear and owner +220 and +1f0 present. On `CCharClassTweakDeathActionTrack`, send `DeathFreeze` and pass false to 024fa0c on +1f0. Otherwise request `0x7531238cb72381d8`. | 0663b90 R Send_b57, 0663e80 L066, 024fa0c fn_710024fa0c |
| unresolved | Attack and movement | The state writer and path readers don't give the triggers for advancing, a damage window or a path traversal rule. The speed getter alone doesn't bind the tunable to flight. Need the tree, navigation and action tracks. | 0663d2c R b34, 06633b8 R Aim_l6633b8, 0663780 R Surface_l663780, 0662e7c and 0662fd0 L066 |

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
