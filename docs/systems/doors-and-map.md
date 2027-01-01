# Doors and the map

2.1.0, [marks](README.md) per path. Seconds and game units unless stated. Defaults are reflection metadata.
No room files used. Drop `710` from addresses and `.cpp` from files under `src/game/<class>/` (class prefix often
omitted). D = UnkTU1376, U = CUsableComponent, M = UnkTU2566. L08d = `src/lifted/lifted_08d.cpp` and similarly.
R = `src/reflection/`, IDs = `src/tables/strid_table_7100031894.cpp`. C = current board +968, N = snapshot +d40.
Offsets hex. Writes need a section and writable board. Neither a disk write nor a script outcome follows from a call.

## In short

- For a door, check the shot, **which side Samus is on**, the linked shields and the state separately.
- For a trip, distinguish using the actor, requesting the next scenario and playing the arrival.
- A map marker can pass the area test and still be hidden. Check its own state and the final drawing tests too.

## CDoorLifeComponent

For door and shield properties, use the scenario section and the component's property table.
Names come from 08da6c0 (src/game_s7/fn_71008da6c0) and 08e2ac0 (CItemLifeComponent).

| Mark | State or request | What happens | Where |
|---|---|---|---|
| proven | States | 1 open, 2 closed, 3 locked. Start requests 2. A request can wait while the machine is busy. | 08ce828 D Ctor_l8ce828, 08d109c D Start_l8d109c, 08d0ef4 D fn_71008d0ef4, 08d498c D Close_l8d498c, 08d586c CDoorLifeComponent |
| proven | Step | After preliminary calls skip state work if +41c clear or +41f set. With +408 (`ChangeWhenVisible`) pending, run 08d2690 and clear pending only if 0d7bea0 passes and +af0 clear. When not pending, run it for +40c ≠ 0x7fffffff. After the test below apply pending state changes and allow up to ten updates. | 08d33a8 D Update_l8d33a8, 08d1e1c, 08da6c0, 08d2690 D Door_ovb0251 |
| proven | Auto-open test | Fail for stay-open without presence detection, either replacement mask nonzero, current state 3, +240 zero or either link resolving to a target. On a false → true change call `CurrentScenario.OnDoorAutoOpenUnlocked` with owner if the function exists. | 08d0db4 L08d 49–139, 08d33a8, 08d3cb4, 08dc0a8, 08b01b8 |
| proven | Dispatch | Open and locked updates reach 08d9b5c and 08d7cd4. Closed update calls slot +200. The cue helper also translates +40c values 1/2/3 to open, nonforced close and lock requests. | 08cff64 D InitStates_l8cff64, 08dd050, 08dd098, 08dd0c0 L08d, 08d2690 D Door_ovb0251 |
| proven | `OpenDoor`, `ForceDoorState` | Request 1 unless already there. The false branch of the latter instead forces a close with first flag the inverse of argument two. | R CDoorLifeComponent, 08dcc08 src/game_s1/fn_71001109c4, 08d0ef4, 08dc890 ReflInvoker_A5_b66 |
| proven | `CloseDoor` | Already 2 fails. Flag two bypasses the safety test. With animation, send an action if flag three or owner +1a8 clear. Flag one true sends `closed`, false sends `close`, but the state requested is 2 either way. | R function_inits_01 08ccff4, 08dc7b0 CDoorShieldLifeComponent_Refl_A5_b67, 08d498c D Close_l8d498c, 0031894 IDs +b10/+b08 |
| proven | `ForceOpenDoor` | Add or remove a key at +af8. Empty to occupied requests open, the reverse tries a normal close. Changing keys without crossing empty doesn't do that. | 08dca4c L08d, 08dc938 CDoorShieldLifeComponent_ReflInvoke_A5_b69, 002fb70 L002 |
| proven | `LockDoor` | Forces the lock with notification and empty key. The helper adds nonempty keys at +a18. From 2 request 3. From 1 a nonforced lock can wait for the player to leave. Notification can write C `NextState` 3 even before the change. | 08cd0a8 R function_inits_01, 08dca58 CDoorShieldLifeComponent_Refl_A5_b67, 08d586c CDoorLifeComponent, 08d5c1c D Door_ovb0251 |
| proven | Lock callers | On resolved doors the set-locked event forces with empty key. Boss links use the owner ID and pass the argument as force. Neither notifies. The change-state action uses 0 close, 1 open, 2 forced lock with notification and 3 release. Both 2 and 3 use an empty key. | 0bd37dc CCharClassSetDoorLockedEvent Execute, 03b0054 CBossAIComponent Doors_ovb0102, 0a39310 CChangeStateDoorsLogicAction Apply_la39310, 08d586c, 08d564c |
| proven | Central Unit paths | Request a nonforced lock with empty key and no notification on resolved links in 0775ac0 for stored mode ≠ 1, in 07744d0 after spawn setup for stored mode 1. Forced movement uses the same flags for kind 6 with a door, first collider test clear and player absent or farther than door from entrance in absolute x. | 0775ac0 UnkTU1176 Arrive_l775ac0, 07744d0 Prepare_l7744d0, 07ebd0c CForcedMovementAreaComponent CloseDoors_l7ebd0c, 08d586c |
| proven | `UnLockDoor` | First try keyed release below with empty key and bit 0 set. Then owner +1b4 and (clear +1b0 or set +1a8) can stop this. Otherwise request C `NextState` 0x7fffffff. Request 1 if C `Opened` and (stay open or +af8 occupied), else 2. | 08cd210 R function_inits_01, 08dcbb8 src/game_s1/fn_71001109c4, 08d5200 D SaveState_l8d5200 |
| proven | Keyed release | Remove the supplied nonempty key. With +a18 empty clear the deferred lock. In 3 start 0.6 s. Bit 0 also requests the C sentinel above. On expiry test C `Opened` and stay or forced-open keys as above. A lock request already in 3 cancels a positive countdown. | 08d564c D Door_ovb0251, 08d586c, 08d7cd4 D Update_l8d7cd4, 08da6c0 src/game_s7/fn_71008da6c0 |

### Hits and shields

| Mark | Component | Test | Where |
|---|---|---|---|
| proven | CDoorLifeComponent | +41f, a true 1161088 or failed 024fbc8 can stop a hit. Slot +1d8 selects +1e0 on acceptance or +1e8 on rejection. | 08d3e44 D TakeHit_l8d3e44 |
| proven | After +1e8 | Without hit +94 bit 0x20 return 0. Else state 3 returns 8, playing or fading the cannot-open sound unless damage includes 0x10000. Else +41c clear gives blackout feedback and 0. Otherwise positive direction x with damage matching +64c or negative x matching +650 gives cannot-open feedback and 8, else 0. | 08d3e44 D TakeHit_l8d3e44 179–265 |
| proven | CDoorLifeComponent `SetInteractionParams` | Four strings, single names or vertical-bar lists. Left and right masks +644/+648, replacements +64c/+650. The combined mask at +240 includes the four. | R CDoorLifeComponent, 08dc34c CDoorShieldLifeComponent_ReflInvoke_A5_b69, 08d3cb4 Kinds_b51, 08e22f8 L08e |
| proven | CDoorLifeComponent side predicate | Reject state 3, shield veto below or +41c clear. Need damage intersecting +240 and direction unknown or y outside both ±1 bands (tolerance .001), **or** damage bit 0x20. | 08d65d0 D TryHit_l8d65d0, 08e22e4 L08e |
| proven | CDoorLifeComponent direction | Use supplied direction if known bit 0x10, else centre minus source. For source class ID `powerbomb`, take x = −1 left of the door or +1 right, rejecting within the half-width including edges. | 08d65d0 D TryHit_l8d65d0, 0031894 IDs +1c68 |
| proven | CDoorLifeComponent final test | x < −.2 needs damage intersecting left and negative sign on normalized player minus owner x. x > .2 needs right and clear sign. In between fails. Damage with 0x100 also requires `ITEM_WEAPON_CHARGE_BEAM` in inventory. | 08d65d0, 0df55e4 L0df, 11428bc L114, 0ae39e0 src/game_s7/fn_7100ae39e0 |
| proven | CDoorLifeComponent links | Pass C to +140. Check both linked life components, joining lists for `CDoorShieldLifeComponent` or `CDemolitionBlockLifeComponent`. Snapshot the resolved count in +a14. | 08d1604 D fn_71008d1604, 08d1b4c L08d, 08ddcf0 and 08c4688 R class getters |
| proven | CDoorLifeComponent shield veto | +a14 must be nonzero and equal the resolved link count. For each linked side a `LIFE` shield result from 07cfcb0 with +490 clear defeats the veto. Missing result skips that test. | 08d6a34 D Ready_l8d6a34, 08d1b4c L08d, src/reflection_statics/statics_00 |
| default | CDoorShieldLifeComponent | `eDoorShieldType` defaults to Invalid. Enum 0 through 5 names MISSILE, SUPERMISSILE, POWERBOOM, PLASMA, WAVE, WIDE. | 08b35e8 R CCharClassDoorShieldLifeComponent, include/reflected/CDoorShieldLifeComponent.h |
| proven | CDoorShieldLifeComponent | After early vetoes including death and failed 024fbc8, test +1d8. Accepted hits call +1e0, then state 2 or life ≤ 0 leads to a C `Dead` write. Rejected hits go to +1e8. | 08de8f4 Shield_ovb0001, 08de9d4 b48, 08e2ac0 CItemLifeComponent |
| unresolved | Door and shield slots | 08deae8 requires flags intersecting the mask and flags intersecting 0x7000. The hit bodies and reflected enum don't bind +1d8 to that or the door side predicate, give the weapon for each side of a room or establish which accepted hits open it. | fn_71008deae8, 08d3e44, 08de8f4, 08b35e8 |

### Closing and memory

| Mark | Component | What happens | Where |
|---|---|---|---|
| default | CDoorLifeComponent | Instance `fMinTimeOpened` 3, `bStayOpen` false, `fMaxDistanceOpened` 400 (constructor writes 2000). `bStartOpened` and `bOnBlackOutOpened` false. `bFrozenDuringColdown` true. Global tunable `fOneWayDoorCloseDistance` 750. | 08cb16c, 08cd3bc R CDoorLifeComponent, 08dc010, 08dc0a8 src/clones/clones_02, 08ce828 D Ctor_l8ce828, 08d4e14 |
| default | CCharClassDoorLifeComponent | `fMinTimeClosed` 0, `fMaxDistanceOpened` 500 (initial write 300), `bUsesPresenceDetection`, `bPresenceOpenEnabled`, `bStartOpened` and `bUseHeatDeviceActivation` (+12d) false. | 08b01b8 R, 08b2bbc, 08b2cb4 CCharClassDoorLifeComponent, include/reflected/CCharClassDoorLifeComponent.h |
| proven | CDoorLifeComponent initial requests | With owner +1b4 clear add `ForceOpenOnDisabled` at +af8 and request open on transition to occupied. Also request open for `bForceAllDoorsOpened`, instance `bStartOpened` or +41c clear with `bOnBlackOutOpened`. Class `bStartOpened` can independently request 1. | 08d0250 D fn_71008d0250, 08cb16c, 08cd3bc, 08b01b8 |
| proven | CDoorLifeComponent switches | The +41c setter tries a normal close when set true without stay. A separate helper clears +41f first. On its true branch `bDoorIsWet` can set +41f via the `frozen` test and presence detection sets it directly. | 08d5e74 D Power_l8d5e74, 08d6320 D Freeze_l8d6320, 08d0a08 D fn_71008d0a08, 08da6c0 |
| proven | Thaw | On false, class +12d and a successful true C `Opened` read request 1 unless already open. Regardless of that test, run the shield helper with false, call 0232c68 for each resolved link and try the timeline key at 710164b090 if presence and +41b. | 08d6320 D Freeze_l8d6320, 08d0ef4, 08d2c28 UnkTimelineKeyA5_b61, 0232c68 L023, 08da6c0 |
| proven | CDoorLifeComponent open update | Class +12e skips it. Stay-open still allows sensing. Otherwise accumulate dt, with player check pending lock on leaving the expanded box, then on the ordinary path sense and try closing after +410 if +41b clear and class +11c set. | 08d9b5c D Update_l8d9b5c |
| proven | CDoorLifeComponent safety | With a player, block for occupied +af8, a failed actor test or both absolute x,y gaps below their limits (larger of half that dimension and class +124). With presence off and exactly one side mask, also block player or listed actors within the positive one-way radius (3D). | 08d4e14 D CanClose_l8d4e14, 08d9b24 b34 |
| proven | Other blockers | Test listed actors even without a player. With collision object `door`, a hit on mask 0x10000000 or 0x2000 blocks closure. | 08d4e14, 08da6c0, 0d5bfbc |
| proven | Actor test | With scene tree and collider, overlap with inner box +7a4 blocks unless both dimensions are within .001 of zero. Movement kind 4 with a nonempty path and both ends ≠ −1 also blocks if the door’s resolved navmesh stage holds any path cell. | 08da2e4 D MayClose_l8da2e4, 10cc3a4 L10c, 09c0e24 L09c, 09c5ca0 CNavMeshItemStage HoldsCell_l9c5ca0 |
| proven | CDoorLifeComponent distance path | With +41c, animation, stay off, neither `close` nor `closed` active, class +11c on, presence off and +af8 empty, planar player distance ≥ class +124 sends close and requests 2. | 08d2d1c D Close_l8d2d1c |
| proven | CDoorLifeComponent sensor setup | With presence detection copy `bPresenceOpenEnabled` to +41b and, if found, `sensorpresence` bounds to +7b4. True +41b here requests open. | 08d27f4 D Refresh_l8d27f4, 08b01b8, 08da6c0 |
| proven | CDoorLifeComponent presence | Need class +128, player +200 and shape. On outer +7b4 overlap, require no effective state 6 of `CAbilityOpticCamouflage` (0df5740 looks through state 7), safe close, `door` collision object without overlap and empty +af8. Try normal close and set +41b regardless of the result. | 08d498c, 08d9f54 D Sense_l8d9f54, 08da6c0, src/game_aca57c/fn_7100df5308, 0320270 R |
| proven | Presence reset | If the first outer test fails with +41b set, retest +7b4 using shape +40 if +69 is set, else +50. Clear +41b only if that hits and +7a4 overlaps shape +40 too. | 08d9f54 D Sense_l8d9f54 |
| proven | CDoorLifeComponent countdown | With +128 and +41b, contact without that camouflage resets the timer to class +120. Otherwise subtract dt. On first loss of contact cap at .5 before subtracting. At ≤ 0 request open. | 08da140 D Countdown_l8da140 |
| proven | CDoorLifeComponent opening helper | +41f diverts to 3. Otherwise pass true to 08d1944, disable resolved vignettes on parts passing the +20 false test, call `CurrentScenario.OnDoorOpened` with owner if present, zero +620 and request C `Opened` true. Each side intersecting 0x08000400 takes its replacement and clears the spare. | 08d8190 D Open_l8d8190, 08cdf84 D Door_ovb0251, 08d1944, 076351c CBreakableVignetteComponent DisableVignette_A5_b66 |
| proven | CDoorLifeComponent memory | 08d1944 needs a target to write its **argument** to C `StayOpened`. Skip if (+418 clear or presence) and class +11c and owner +1b4. +418 is configured `bStayOpen`. Enabling writes C `Disabled` false, disabling true. Enabling can update existing `StayOpened` to stay without presence. | 08d1944 D SetStayOpened_l8d1944, 08dc0a8, 08d30e4 b49, 08da6c0 |
| proven | CDoorLifeComponent restore | Caller board `Opened` true reapplies mask swaps. Stay requests 1, else possible tint 0 or .3 without requesting 2. Read `ChangeWhenVisible`, `NextState`, `ControlledByUsable`. With +12d and `NextState` still 0x7fffffff, write current state ID or that sentinel if none. +41e can write `FrozenDuringCooldown`. Presence can request 1 afterwards. | 08d1e1c D LoadState_l8d1e1c, 08d0c24 D Tint_l8d0c24, 08da6c0 |
| proven | CDoorEmmyFXComponent | Nonempty list at +70 or positive +120 selects the cooldown branch. Opposite switches go to `door` and `doorcooldown`, alongside timeline changes. | 07b5f58 SetState_l7b5f58, 07b5c48 Colliders_ovb0074 |
| unresolved | Bindings | Entry slots +1f0/+1f8 and +200 don't by themselves prove when opening and countdown helpers run. The FX and lock paths don't establish a zone's lock script, the full disable path or which door writes reach disk. | 08dd044, 08dd08c, 08dd098 L08d, 07b5f58, 08d586c, 08d30e4 |

## What a new door needs

| Mark | Check | Why | Where |
|---|---|---|---|
| proven | CDoorLifeComponent on the owner | Supply both intended damage masks and their replacements. Check the animation and collision used by the chosen close path and the [navigation target](navmesh.md#what-changes-the-mesh-while-playing). | 08d3cb4, 08d65d0, 08d498c, 08d9f54, 08d1944 |
| proven | Separate shield actors where wanted | Resolve `wpLeftDoorShieldEntity` and `wpRightDoorShieldEntity` to the intended sides and check the count. The optional load tail also reads a legacy `sShieldEntity` string. | R CDoorLifeComponent, 08d6a34, 08cf9f4 D Load_l8cf9f4 |
| unresolved | Sub-areas | `iAreaLeft` and `iAreaRight` default to 0. Either nonzero triggers effect setup. The left value controls mirroring. Searching D and CSubAreaManager didn't establish a direct switch by these IDs. Configure [the sub-area change](rooms.md#changing-the-sub-area) separately. | 08cb16c, 08dc150, 08dc1e0 src/clones/clones_02, 08cf9f4, 08cff64 |

## CUsableComponent

These helpers needn't run in numeric order. T = `src/game/UnkStateMachineSetA6_b62.cpp`.
A pair of slots below gives the user's action then the owner's. Offsets identify the calls, not the overrides.

| Mark | Stage | What happens | Where |
|---|---|---|---|
| proven | Use event | With an actor try `USABLE` (07cfd8c) at +250, else `SMARTOBJECT` (0a81ed0) at +178, passing null. Otherwise hand off to actor +200 if present. | 0ce7c3c CCharClassUseSmartObjectEvent, src/reflection_statics/statics_00 and statics_01, 0a9bcec and 0a00014 R |
| proven | Machine | Seven entries in order 2, 1, 3, 4, 5, 6, 7. Their middle callbacks dispatch respectively at +300, +318, +330, +348, +360, +378, +390. | 0a9e244, 0a9ea64 U files named by address, 0aa4588, 0aa45ac, 0aa45d0, 0aa45f4, 0aa4618, 0aa463c, 0aa4660 L0aa |
| proven | 2 | Store user reference. With +fb set, record the actor position and set +c8. In that branch +f8 selects +168 instead of requesting 2. | 0aa1098 U Requests_A5_b73 |
| proven | Choice | With user, permission selects `ShowDialogChoice` or `ShowDialogCanNotUse` and corresponding follow-up. Both return false here. | 0aa19cc U Usable_ovb0101 |
| proven | Use | A failed +188 shows `ShowDialogCanNotUse`. Otherwise in 2, `left` clears and `right` can set the side flag, selecting +1c8 or +1c0 respectively. A nonempty prefix goes through side selection and action start. Empty calls +170 instead. Even the denial path returns true. | 0aa122c U Use_laa122c, 0031894 IDs +15f0/+1df0 |
| proven | Alternate start | Set in-use, attach a listener with owner timeline, choose +1e0 or +1e8 by turn in mode 2 or motion x otherwise. Try the side action, then set the started flag regardless of the start result. | 0aa030c U StartUse_laa030c |
| default | Side channels | `fDistanceChannelMin`, `fDistanceChannelA`, `fDistanceChannelB` = 25, 75, 125. Forward and backward IDs A through C empty. | 0a9c8e8 R CUsableComponent |
| proven | Side variant | Above the minimum absolute x gap select front if the owner's x offset dotted with the facing axis is positive, back otherwise. Through A choose A, through B choose B, farther C. Try `prefix_channel` for a nonempty ID and existing player action, else use the prefix. | 0aa0810 U SideAnim_laa0810, 0aa122c |
| proven | Start result | Requires player, nonempty user action and successful lookup. Player +260 and `CCharClassGrabberTrackTrack` select paired handling. Otherwise kind 7 skips only the player send when player +208 exists and its state is absent or differs from 12. Owner animation can still play its own action or the user’s. Returns true. | 0aa0b04 U Start_laa0b04, 0cff148 R class getter |
| proven | 3 and 4 | Prepare calls `CurrentScenario.OnUsablePrepareUse` with owner, records the argument's position and requests 3. The +198/+1f8 start requests 4 on success, calls +2b0 on failure. | 0aa1fbc, 0aa210c T |
| proven | 5 | Try +1a0/+208, set up the use timer, call `CurrentScenario.OnUsableUse` with owner and request 5. Train also calls this helper. | 0aa23d4 T, 0a99ba4 CTrainUsableComponent Use_ovb0135 |
| default | Duration | `fUseTime` 0 selects the untimed test. | 0a79888 R CCharClassUsableComponent, 0aa23d4 T |
| proven | Done | Outside ±.001, subtract dt only from positive time and finish at ≤ 0, including a negative start. Within ±.001, require a live user, no busy condition and both action tests clear. | 0aa23d4 T, 0aa301c U TimerDone_A6_b68, 0aa2948 U fn_7100aa2948 |
| proven | 6 | With user call `Scenario.OnLevelChangeUse` with level or empty string. An existing cutscene failing 07a6d6c takes the 07a8280 route to 6. Otherwise try +1a8/+200. Success requests 6, failure calls +2b8(false) and requests black. All paths with user notify listeners. | 0aa1b08 U LevelChangeUse_laa1b08, 04067a4 src/reflection_statics/statics_00, 07a2ec0 R |
| proven | 7 | Try +1b0/+210 and request 7 even with show false. True also requests `ShowDialogUseSuccess`. | 0aa2570 T |
| proven | Back to 1 | Cancel calls `CurrentScenario.OnUsableCancelUse` with owner and unless already in 1 tries +1b8/+218 and requests 1. Another path waits for 0aa2948. Finish clears the user link and calls `CurrentScenario.OnUsableFinishInteract` with owner. | 0aa2268, 0aa30ec T, 0aa3264 L0aa |
| proven | Alignment | During interpolation with player animation and no `CCharClassIgnoreUsableInterpolationTrack`, ease to owner x,z at original y. This update waits on either user action +1c0/+1c8 before requesting 1. | 0aa2cf4 U Update_laa2cf4 |
| unresolved | Input to state | The event, U requests and lifted callbacks don't settle the physical button, the full virtual chain from input to use, which callback runs each helper, or each class's action IDs. | 0ce7c3c, 0a9ea64, 0aa1098, 0aa1888 U NameByKind_A5_b69, 0aa1f50 U b45 |

## Between scenarios

G = UnkTU2553. A request below passes three strings to the manager in level, scenario, spawn order.

| Mark | Component | Result | Where |
|---|---|---|---|
| default | CElevatorUsableComponent, CTrainUsableComponent, CTeleporterUsableComponent | `sLevelName` = `c10_samus`, `sScenarioName` and `sTargetSpawnPoint` empty. Elevator `fMinTimeLoad` 0. | R 0a812e4, 0a98dc4, 0a8d7c8 respectively |
| proven | CElevatorUsableComponent | Call `CurrentScenario.ElevatorEndUse_` plus owner name with no arguments. Either class `sUsableLevelChangeDownAction` or `sUsableLevelChangeUpAction` playing, or a result from 04067a4, selects the environment call and false input flag versus true when input exists. Then run the 7 helper. | 0a82124 EndUse_la82124, 0a7fa14 R CCharClassElevatorUsableComponent |
| proven | Elevator departure | If show, zero loading kind becomes 2 for direction zero, 3 otherwise. Request C `Used` true in the scenario section, select the loading screen and pass the three reflected strings and `fMinTimeLoad`. | 0a82124, 0aa4800 U TUInit_laa4800 |
| proven | CTrainUsableComponent | Run the 7 helper. With show, request C `Used` true as above, pass the three strings and time 0. Zero screen kind becomes 7/8 for direction zero, 9/10 otherwise (second of each with `bAquaLoadingScreen`). | 0a99e70 Travel_la99e70, 0aa4800 |
| proven | CTrainUsableComponentCutScene | With user call `Scenario.OnLevelChangeUse` with level or empty. Phase 1 resolves the link. For a linked cutscene failing 07a6d6c with manager +2442 set call 07aa604. Try kind 6 actions, request 6 on success, +2b8(false) on failure. | 0a9ad48 Start_la9ad48, 0aa1f50, 0aa1888 |
| proven | Elevator and train, separate helpers | Request C `Used` true and call 0dfaf88 with 0de9bf8 result and literal `[MANTAIN]`. Unless vetoed, with scenario, the copy path runs 0dfc638 on C and requests C → checkpoint (+ab0). No file result follows from that copy. | 0a82588 and 0a9a1f8 respective b48, 0dfaf88 G Manager_ovb0205, 0dfc0c8 G SwitchSlot_ldfc0c8 |
| proven | CTeleporterUsableComponent | With object, actor +260 allows alignment and setting two flags before handing off to the base level-change helper. The show path can send `opened` to the actor and calls the 7 helper even with show false. | 0a8f1d0 UnkTU1600 Teleporter_ovb0233, 0a8ebe8 UnkTU1600 Show_la8ebe8, IDs +1b40 |
| proven | Teleporter departure | With show, zero screen kind becomes 6. Travel reads `sLevelName` +540 and **+558/+560**, time 0. A separate handler on true copies two supplied IDs there and calls +268. False calls +270. | 0a8ebe8, 0a8f34c UnkTU1600 Teleporter_ovb0233, 0a8d7c8 |
| unresolved | Teleporter target | The reflected scenario and spawn are at +548/+550. Searching UnkTU1600 and CTeleporterUsableComponent for the pairs doesn't prove what fills the supplied IDs or that the reflected pair suffices. | 0a8d7c8, 0a8de20 UnkTU1600 Ctor_la8de20, 0a8f34c |
| proven | CCapsuleUsableComponent leaving | With +2e8 true and not yet used, latch use. With animation on `wpCapsule` send `sCapsuleLeaveAction`, listen and if possible send `sSkybaseAction` on `wpSkybase`. Without first animation call +2b8(true). | 0a787cc Use_la787cc, R 0a77d58, 0a79090 CCharClassCapsuleUsableComponent |
| proven | Capsule arrival path | Requires user, stores the name. With first track request a timed black effect, use `sCapsuleArriveAction` and optionally `sSkybaseAction`. Without it call the base level-change helper with linked target and name. | 0a782e8 Use_la782e8, 0aa1b08 |
| proven | CShipRechargeComponent | With user call owner script `OnLevelChangeUse` if present, with level or empty and user name. Nonempty level tries kind 6 actions. Either way request 6. | 0a8c318 Use_A5_b73, 0aa1f50, 0aa1888 |
| proven | Ship update | Both steps require +53a clear (nonempty level on use) and 0aa2948 true. Kind 6 still playing on user can start kind 1. `OnLevelChangeUseEnd` with user name also needs user, input passing 087238c, owner script and sound stopped or elapsed ≥ 10. Outside both gates absolute x from 0d7be08 > .005 requests usable state 1. | 0a8c318 Use_A5_b73, 0a8bfc8 CShipRechargeComponent Update_A5_b76, 0aa2948 |
| proven | Ship save | After +2b0 call the save helper with owner name and `ST_SamusShip`. Past its veto it requests C → checkpoint with scenario, checkpoint → savedata (+bf8), seven flags from savedata to profile (+820), then 0dfde4c. This is a request, not confirmation on disk. | 0a8b840 Update_A5_b76, 0dfd174 G SaveScenario_ldfd174, 0dfc0c8, G fn_7100dfde4c |
| proven | Manager | Copies the three strings into the pending record and calls `guicallbacks.OnLoadScenarioRequest` with two manager strings, `Samus` and +578. For the load itself see [rooms](rooms.md#loading-a-scenario). Finish calls `Scenario.OnLoadScenarioFinished`. | 0df28d0 CGameManager, 0e0203c G FinishLoad_le0203c |
| proven | Placement | Outside the tool path with player and start component, place from its owner transform. A matching C `LastCheckpointOffset` record can add offsets. Without 0a81ed0 result, yaw more than .1 rad from both ±π/2 becomes +π/2. Positive yaw looks right, otherwise left with look component. | 0df0544 G LoadScenario_ldf0544, 116c870 CCharClassStartPointComponent Checkpoint_l16c128, 116d120 Init_ovb0140 |
| proven | Start-point wrapper | Place, optionally take the `bProjectOnFloor` branch, then pass the actor to `SMARTOBJECT` +180 or failing that `USABLE` +258. With actor +1e0 and nonempty `sOnTeleport`, try it verbatim if dotted, else prefix scenario ID and dot. If found, call with actor and player. | 116c5dc L116, 116c644 CCharClassStartPointComponent Start_ovb0265, 116aedc R CStartPointComponent |
| unresolved | Arrival and persistence | The load's placement call and separate wrapper don't establish which trip plays which actions, which destination the capsule or ship selects, or durable per-trip writes. Check the actual links, overrides and script. | 0df0544, 116c5dc, 0aa1b08, 0a782e8, 0a8c318, 0dfd174 |

## What a new elevator or teleporter needs

| Mark | Check | Why | Where |
|---|---|---|---|
| proven | Owner, action and user | Provide a resolvable player action. The enabled U scan needs exactly one owner key match across sub-areas. Each resolved object in the second list assigns the same weak link, possibly null if slot +28 yields no handle slot. | 0aa0810, 0aa0b04, 0a9f33c U Link_la9f33c |
| proven | End use and destination | Arrange the true show path. Check the elevator's three strings or the teleporter level and live ID pair. Check the destination start component, transform and optional script. | 0a82124, 0a8ebe8, 0a8f34c, 116c870, 116c644 |
| unresolved | Return trip | The outgoing request and the start-point callback don't prove a reverse link. Verify that end independently, including the script and action names. | 0df28d0, 116c644 |

## A scenario's map

[File types](README.md#where-data-takes-over). B = `src/base/reflection/reflection_`. Kind names come from
0e72680 in `src/game_s7/fn_7100e72680.cpp` via 0e68cac UnkTU2564 Defs_ovb0234. F = 0eb4510 M StaticInit_leb4510.
For markers and doors C uses the displayed scenario unless specified. Lookup through manager +1000 falls back
to the scenario ID (0dfbda4 CGameManager). Brackets denote a property sub-ID.

| Mark | Input | What it supplies | Where |
|---|---|---|---|
| proven | `.bmmap` | `CMinimapData` (`minimap`). On cache miss form `maps/levels/<manager level>/<scenario>/<scenario>` before extension. Failed lookup for the current scenario can take a creation path. Cache by scenario. | 0e63280 src/game_s7/fn_7100e63280, 0e8b980 L0e8, 0e96c60 M ShowScenario_le96c60 |
| proven | Geometry | `gridDef`, `aNavmeshGeos`, maps for occluders, E.M.M.I. rooms, vignettes, heat, freeze, no-freeze, water pools and hints. The builder splits collision geometry and passes expanded bounds to the cell builder. | 0e31d64 R CMinimapData, 0e3ec2c UnkTU2563 Geometry_le3ec2c |
| proven | Entities | `mapDoors`, `mapBlockages`, `mapUsables`, `mapItems`, `mapProps`, `mapCentralUnits`, `mapBosses`. Also magnet surfaces, transport signs, boss and ability labels and occluded icons. | 0e31d64, 0e9336c M EndDraw_le9336c |
| proven | `system/minimap/minimap.bmmdef` | `CMinimapDef` (`mmapdef`) includes material links, `mapIconDefs` and `mapLabelDefs`. Code looks up a kind in +a8, reads the alternative ID +10 and flag +b2 from its definition. | 0e66344 R CMinimapDef, 0e72680, F, 0e8d8c4 M Init_le8d8c4, 0e9e164 M DrawMarkers_le9e164 |
| proven | Start | After the `INGAME` test read C `MINIMAP` entries `GlobalIcons`, `IconLabelsHidden`, `DoneMapTutos`. Remove `Samus` from history lists and show the current scenario. Install callbacks including usables, doors and pickups. | 0deabc4 L0de, 0e99ff8 M Start_le99ff8, F |
| proven | Label fallback | If hidden list missing and C `s010_cave` lacks `LUA:CAVES_GAME_INTRO`, start from the kind registry. This path and successful list load both run removals including `Boss` and `BossDefeated`, then store the result. | 0e99ff8, 0e9acd4 L0e9, 0e68cac |
| proven | Map records | Scenario switch sets up the grid, refreshes flags, builds tiles and draws if the map resolves. Refresh loads C `CustomMarkers`. For another scenario it also reads C `LastPlayerPos` and limits the resulting x,y to the bounds. | 0e96c60, 0e993a0 M Refresh_le993a0, 0e99a64 M Load_le99a64, F |

### What counts as seen

| Mark | Step | Test or change | Where |
|---|---|---|---|
| proven | Grid | 650 × 300 cells, 100 units per side from the map origin. Start with kind and both timestamps zero, +39 clear. Used if the bit exists and is clear. Accumulate used bounds, link neighbours, then read C. | 0e789ec B SetUpGrid_le789ec, include/game/UnkTU2565.h |
| proven | Rectangle | Subtract origin. Inset x by 1 and y by 50 at both ends. Multiply by .01, clamp to grid and floor, with last index at least first, inclusive. Count **all** cells, even unused ones. The fraction at kind **> 3** must reach the supplied threshold. | 0e79c64 B IsRevealed_le79c64, 0e796c4 B RevealCells_le796c4 |
| proven | Camera route | Need target +248, possessed controller and true +110 call. Pass camera-derived bounds and a near box around the map's stored x,y. Player +260 passing 113d83c zeros the near box. | 0e911c8, 0e94e10 M files named by address |
| proven | Other route | Return early if 0deac04. Otherwise run the force-visible helper even without a reveal. Before that call, argument +20 enables position refresh and, if squared 3D separation < 160000, revelation with one enclosing box plus margin for both rectangles. | 0e9d6f8, 0e906bc M fn_7100e9d6f8, 0e9d7fc M FlagSeenUnits_le9d7fc |
| proven | Force override | For a central unit with resolved first link, exclude the proto class and require a tracker and shape passing +50 on player xy. Request C `ForceVisible` true for the unit if a second link resolves, and for the 07b5d90 door list irrespective of that second link. | 0e9d7fc, F, 076cf58 and 077d9b4 R class getters |
| proven | Blocked centre | Among shapes whose boxes touch the view, containment of the centre sets +39 and marks links on change. This skips the kind change. The clear-centre branch does not itself reset +39. | 0e796c4 B RevealCells_le796c4, include/game/UnkTU2565.h |
| proven | Clear centre | For kind ≤ 5, if different from 4 set 4, stamp time, expand visited bounds and mark for refresh. Then a centre strictly inside the positive-size near box expanded by 50 gets 6 and a second timestamp. Unused cells in this branch get 6 even outside it. | 0e796c4 |
| proven | Logic shapes | `CMarkMinimapLogicAction` hands off resolved `wpVisibleLogicShape` then `wpVisitedLogicShape`. Nonempty displayed scenario matching current dispatches kinds 4 and 6 respectively, force false. Within the shape raise lower kinds. | 0a3ea08 R, 0a3ef6c Step_b53, 0e950b4, 0e95038 CMinimapManager ScenarioNotify_b55, 0e791a4 UnkUnit2565 Visit, 0e791dc B VisitCells_le791dc |
| proven | Memory | Changed rows update C `MINIMAP_VISIBILITY` by grid ID. Each row encodes runs of 650 cells as decimal counts and symbols (space, `-`, `=`, `+`, `o`, `O`, `@` for 0–6). Only kinds are encoded here. Restore takes bounds for used cells of kind ≥ 2. | 0e785e4 B StoreRowTexts_le785e4, 0e7a110 UnkTU2565 Records_ovb0238, 0adcf10 src/base/reflection/fn_7100adcf10, 0e78d08 B LoadRowTexts_le78d08 |
| proven | Distinct thresholds | Grid output from low byte to high is 255 for kind > 1 else 0, 255 for kind 6 else 0, neighbour mask +3f (used with +39 clear), then +40. Thus kind 2 contributes to the low byte but fails the marker fraction test by itself. | 0e95480 M Minimap_ovb0201, 0e78180 UnkUnit2565, 0e79c64 |
| unresolved | Initial mask | The geometry caller and grid reader don't establish the off-mesh filter. 0e78338 remains U. The runtime rectangle tests above don't predict which cells a room file marks unused. | 0e3ec2c, 0e789ec, data/functions/main_0e.csv |

### Marker tests in order

H = 0e9e164 M DrawMarkers_le9e164, J = 0ea1d78 M DrawDoors_lea1d78. **Active** marks a changed object for drawing.
**Shown** requests a fade. An icon fading out can still pass the drawing test.

| Mark | Stage | What decides it | Where |
|---|---|---|---|
| proven | Pass | Need pass object and map. Process props, doors, blockages, usables, items, central units, bosses, tiles and entrances. For current scenario also try the live E.M.M.I. and player. | 0e9336c M EndDraw_le9336c, 0e31d64 |
| proven | 1. Definition and box | H skips a kind without an icon. Use an existing record's first box if present, else the marker box. Start visible if at least half the cells pass, else try C `ForceVisible` indexed by marker. | H 415–454, F, 0e79c64 |
| proven | 2. Early exit | With icon +b2 clear require both visibility and box overlap with the view. On failure hide a prior item immediately and skip. +b2 bypasses this early exit, without setting visibility true. | H 455–465 |
| proven | 3. Usables | Layer 6 reads C `Completed` for active status. The HUD +236 branch also sets active on `UsableElevator`, `UsableTrain`, `UsableTransport`. `UsableStationSave` uses the ordinary test. `UsableTeleport` suffixes A/E/I/O/U/X/Y/Z reduce the stored box top by 200 after the early test. | H 466–517, 0aa4800, 0e72680 |
| proven | Completion | 0aa0034 requests C `Completed` true via the component table and nonempty +2d8 section. Water platform calls it directly. 0a0a08c calls it on a resolved linked object. Elevator and train departure write `Used` separately. | 0aa0034 U Usable_ovb0101, 0aa4800, 0aa675c CWaterPlatformUsableComponent Use_ovb0105, 0a0a08c UnkStateMachineSet_b61, 0a82124, 0a99e70 |
| proven | Items | Layer 7 reads C `PickedUp` for active. A successful C `Unveiled` read sets hidden to its inverse. A missing read leaves hidden false here. Taken with an entry in `mapAbilityLabels` selects that state ID and requests the alternative icon. | H 517–544, 09d4ba0 CPickableItemComponent TUInit_l9d4ba0, 0e31d64 |
| proven | Untaken | `ItemSphere` gets animation 3, `ItemCube` 4. Both request a ring while untaken. They still have to pass the final show test. | H 537–568, 0e72680 |
| proven | Special `ItemCube` | For `SG_Scorpius_ItemCube` (key 0x7aabf8d87f9b25c5), replace visibility by C `GAME_PROGRESS` `NumEmmisDefeated` > 1. A successful C scenario `aBossDiscovered` read indexed by `SG_Scorpius` overwrites **hidden**. | H, 0ae39e0, 0031894, 0e63280, 0e41f80 UnkTU2563 Icons_le41f80 415–419, CRC64 in src/game/CAccessPointCommanderComponent/UnkStrIdHashedInit.h |
| proven | Boss | Layer 3 starts enabled, reads C `Enabled`. Disabled selects active, alternative icon and .3 × `vBossColor`. Replace visibility with a true C `aBossDiscovered` read indexed by marker. This follows the early exit. | H 629–642, 1120730 CSpawnGroupComponent TUInit_l120730, 0ae39e0, 0e7f6d0 R CMinimapManager_CTunableMinimapManager |
| proven | Central unit and blockage | Layer 2 compares C `State` as **unsigned**. Above 4 sets active and returns visibility to the area test, losing a force override. Layer 5 takes active from C `Dead`. | H 485–505, 077bce0 src/game_s7/fn_710077bce0, 08e2ac0 |
| proven | Layer 8 boxes | For `PropWideBeamBoxL` and R a successful C `Pos` read activates and places at (x, y − 200). C `Used` true activates `PropGrappleBoxL`/R and `PropGrappleBlockL`/R. Only the grapple boxes here add C `ColliderOffset` if read. | H 567–599, 0e72680, 08ac5f0 CBeamBoxComponent TUInit, 09c4e10 CNavMeshItemComponent, 08232c0 CGrapplePointComponent |
| proven | Layer 8 switches | `PropMultiLockon` reads C `Activated` for active, `PropTurbineActivator` C `Used`. `PropEmmyValve` hides with +d63d6a. `PropZipline` hides unconditionally here. `PropWarlotus` starts enabled, hides if a C section exists but reading `Enabled` fails, and is active if disabled. | H 593–617, 0e72680, 0883e20 CMultiLockOnBlockComponent TUInit, 0896410 CCharClassShootActivatorComponent, 1120730 |
| proven | Layer 8 rings | `Gunship` requests a ring. `PropHyperBeam` sets size 1.19. Only with HUD +236 does it read C `Dead` for active and, if inactive, request `HyperBeamGlow` at size 1.23 with animation 11. | H 610–629, 0e72680, 08e2ac0 |
| proven | 4. Result | Alternative request looks up icon +10. Set up outline for listed kinds and ring if requested. Show item, ring and outline for visible and not hidden. Snap with instant flag, occupied timer or time minus largest sampled value > 1. Active and shown selects 7. Without a ring the other branch resets animation. | H 640–686, 0e79c64 |
| proven | 5. Draw | Outlined entries take a separate list. Direct draw requires icon, positive product of alpha factors and positive size after factors. Show controls alpha and for box-sized icons also size. | H, 0e964fc CMinimapManager, 0eb7f6c UnkUnit2567 fn_7100eb7f6c, 0eb7700 SAnimConfig Show_leb7700 |
| proven | Fade and pulse | Code supplies styles. 7 has alpha 1 → .5 over .4 s, 8 has 1 → 0 over .4 s. Untaken ring 5 has alpha 0 → 1 and size 1 → 2 with mode 2 and length 1 s. 3 and 4 vary size with both alpha endpoints 1. These are settings, not measured brightness. | F 453–476, 0e8d8c4, 0eb7ff0 SAnimConfig Animate_leb7ff0, 0eb7358 UnkTU2567 fn_7100eb7358 |
| proven | History | H appends kind and position for a final icon with +b2 set, shown and inactive. The pass rebuilds that scenario's list and requests C `MINIMAP` `GlobalIcons`. | H 684–687, 0e9336c, F |
| proven | Tiles | For shown tiles (region and tile overlap view, ≥ half seen), held kinds pass style 7 with enable = (state == 2). Other kinds pass style 8 with enable = !pointed. Pointed with a used kind-6 cell in the sampled box halves the latter colour. | 0ea10f0 M DrawTiles_lea10f0, 0eb7ff0, 0e79c64, 0e79e1c B AnyLocked_le79e1c |
| proven | Transport signs | On the 710164b8b4 < 4 start branch, for missing C `Used` keys in `mapTransportSigns` write whether the box grown 100 around the sign meets fraction 1. A separate refresh lists true entries. This differs from H’s `Completed` test. | 0e99ff8, 0e98768 M Visible_le98768, 10474f4 CBlackboard, 0e996b4 M Shown_le996b4, 0e79c64, 0aa4800 |
| proven | Entrances | Separate list. Show icon and label for view overlap. Show arrow when centre lies outside and timer is empty. | 0ea03d0 M DrawEntrances_lea03d0 |

### Door halves and E.M.M.I. zones

| Mark | Stage | Test or change | Where |
|---|---|---|---|
| proven | Door area | J first needs either half overlapping the view. C `ForceVisible` qualifies both. Otherwise right needs .6 seen, left .6 if integer left min x divisible by twice the integer conversion of the value at 710164be30, else .5. Skip if neither qualifies. | J 333–388, 0e79c64, F |
| proven | Door open appearance | Start from C `StayOpened`. With manager +2441 in `s010_cave`, `s020_magma` or `s040_aqua` (changed below), `DoorPresenceL` or `DoorPresenceR` on the corresponding side forces open. So does `DoorCentralUnit` on left with the map's E.M.M.I. dead flag. | J, 08da6c0, 0e72680 |
| proven | Frozen | Special = left `DoorThermalOpen` or `DoorThermalTrapOpen`. If changed and (closed or special), use C `FrozenDuringCooldown`, also forcing frozen for left `DoorEmmyOpen`. Frozen starts locked and uses six times the +e4 colour. | J, 08da6c0, 0e7f6d0 |
| proven | Live lock | In the current scenario a resolved actor's `LIFE` door result (02af860) adds a lock for state 3 or state 2 with +41c clear. Without that result, `DOOREMMYFX` (07ea250) with occupied +70 also locks. | J, 08d5e48, 08d5e28 L08d, 07b5da8 L07b, src/reflection_statics/statics_00, 08cb078 and 07b55e4 R |
| proven | Thermal exceptions | Special with C `NextState` 2 or changed forces lock and clears open. In the special branch C `GAME` `COOLDOWNFINISHED` in `s010_cave` can undo this. Right animation retains its earlier open bit. | J, 08da6c0, 0031894, 0ae39e0 |
| proven | Final halves | Locked selects each available definition's alternative, then open can replace `DoorClosedL`/`DoorClosedR` with `DoorOpenedL`/`DoorOpenedR`. Show each qualified half unless C `Disabled`. `DoorFrameL`/`DoorFrameR` get 8, otherwise open and shown gets 7. | J 453–550, 08da6c0, 0e964fc |
| proven | Door outlines | Outline a shown half if its final icon ID is listed. If both qualify, join them and pass true for the colour choice only if both are open. A final left `DoorPresenceL` keeps separate outlines with each half’s own open flag. Send unoutlined halves to direct draw. | J 480–548, 0e9dc0c M FillIconDraw_le9dc0c, 0e9dfcc M BuildView_le9dfcc, 0e72680 |
| proven | Zone versus door | With map and pass the area draw adds `mapEmmyRoomGeos` using `vEmmyDeadColor` or `vEmmyColor`. Unfrozen E.M.M.I. door colour prioritizes +d63d69 (`vEmmyZoneClosedColor`), then dead colour, then three times ordinary E.M.M.I. colour. | 0e91f18 M DrawAreas_le91f18, J, 0e7f6d0 |
| proven | Door FX test | On redraw with state 1 and current scenario, reset +d63d69 and scan registered `CDoorEmmyFXComponent` entries. The first nonempty +70 list or positive +120 sets it. | 0e8fe8c, 0e91a28 M Refresh_le91a28, 07b5d90, 07b5da8 and 07b5db0 L07b, 07b55e4 R |
| proven | Other unfrozen doors | Start white. In room order test C `HEAT_ROOMS` membership unless changed, then C `FREEZE_ROOMS` membership. First match wins, six times `vHeatColor` or `vColdColor` respectively. | J 340–346 and 410–431, 0a28310 CHeatRoomComponent, 0a24610 CFreezeRoomComponent TUInit, 0e7f6d0 |
| proven | Dead flag | Refresh reads C `MINIMAP` `EmmyDead` by scenario into +d63d6a, initially false. The current-scenario state 1 update can set it and request true there when clear. Every non-null Central Unit object needs a state with ID 7. An empty list passes. | 0e993a0, 0e99950 CMinimapManager ReadFlag_b43, 0e8fe8c, 0e9128c M Minimap_ovb0200, 0ddb938 UnkUnit2547, 0772c98 and 077040c L077, 0770354 CCentralUnitComponent b41, F |
| proven | Moving marker | Current scenario, first registry entry. Need actor, entity +1b4 and (clear +1b0 or present +1a8), AI test below and converted position with y reduced by 75 inside the bounds. Show `Emmy` and `Glow` immediately. Shown icon gets 9, ring gets 10. | 0e9336c, 0e95f60 M DrawEmmys_le95f60, 0e72680 |
| default | AI | `iMinimapMode` 3, `fMinimapPatrol2SearchTime` 6 s. | 0537ce8 R CEmmyAIComponent_CTunableEmmyAIComponent, 0564f50 src/clones/clones_01 |
| proven | AI test | 1 passes, 2 needs +2a250 ≤ that time, 3 needs +27720 then the mode 5 test (ID differs from `PATROL`), 4 needs `SEARCHING`. Other values fail. State compares the AI board +1260 `Params` key 71726e20a8 (name open). | 055b444 CEmmyAIComponent, 054ad2c, 0543b30 IsStateId_b56, 0514e60, 051d6a0 L051, 0031894 |

### Station and labels

| Mark | Path | What changes | Where |
|---|---|---|---|
| proven | CMapAcquisitionComponent | Owner timeline allows a listener. For message type 1 register a callback, latch +539, request C `Acquired` true in the section returned by +2d8, disconnect. Other types return before acquisition. | 0a8606c Follow_la8606c, 0a8860c L0a8, 0a862b0 Acquire_la862b0, 0a88650 CMapAcquisitionComponent |
| proven | Save question | The acquisition callback sets +804 to .5 s. When positive time reaches ≤ 0 under dt, try `#GUI_SAVESTATION_QUESTION` with accept/back slots +268/+270. With target and +539, 0a86c40 asks directly with different callbacks. Both need GUI composition. | 0a862b0, 0b433b8 L0b4, 0a88628, 0a88610 and 0a8861c L0a8, 0a86138 and 0a86d00 CMapAcquisitionComponent Question_ovb0090, 0a86c40 b50 |
| proven | Save request | Direct accept calls 0a86e5c. It and 0a86490 pass owner and user names to 0dfd174, then zero +814. The supplied callback writes 1.0 (0x3f800000) to +814 when run. | 0a88640 and 0a88634 L0a8, 0a86e5c and 0a86490 T 388–398, 434–440, 503–514 |
| proven | Save limits | Past the initial veto, request C → checkpoint with scenario present, then checkpoint → savedata. Submit savedata and profile as kind 1. The request can return 3 after signalling work, without proving a completed file write. | 0dfd174 G SaveScenario_ldfd174, 0dfc0c8 G SwitchSlot_ldfc0c8, 0dfde4c G, 12034b0 UnkUserDataOwner |
| proven | Restore | After the base call read `Acquired` from the supplied board, falling back on failure to the component table entry for `Used`, again with +2d8 section. | 0a8593c Load_la8593c, 0a88650 |
| proven | Map consumer | Refresh takes C scenario `Acquired` (false on miss) into +d63d6b and snaps a fade. When set, bounds include the grid's used area as well as the base visited bounds, before other additions and limits. | 0e993a0, 0eb7358, 0e94a6c M UpdateBounds_le94a6c, 0e789ec |
| proven | Label changes | The usable handler removes kinds according to class. Examples include `UsableStationSave` and `DisabledStationSave` for save, `UsableStationMap` and `DisabledStationMap` for map, `UsableElevator` and `DisabledElevator` for ordinary elevator. | 0e9b960 M ShowUsable_le9b960, R class getters 0a896c8, 0a849c8, 0a811f0, 0a77c64, 0e72680 |
| proven | Label memory | That handler and the item helper call 0e957a8. It writes the hidden list at +d642c8 to `MINIMAP` `IconLabelsHidden` in C and N with separate write gates. This list differs from H's outline list at +d642f0. | 0e9b960, 0e9c43c M Minimap_ovb0200, 0e957a8 L0e9, F, H |
| unresolved | Extent | The +2d8 section binding and the delayed question’s slot targets remain open. Acquisition and refresh alone don’t establish a visit to every cell, visibility of every marker or persistence to disk. | 0a85ae0 CMapAcquisitionComponent SectionId, 0a862b0, 0e993a0, 0e785e4, 0a88610, 0a8861c |

## What a new room needs to show on the map

| Mark | Check | Reason | Where |
|---|---|---|---|
| proven | Scenario asset | Resolve the scenario key, grid origin and mask, geometry and keyed entities. Compare grid coordinates and the actual marker boxes with the view and near-box tests. | 0e96c60, 0e789ec, 0e796c4, 0e79c64 |
| proven | Definition and state | Provide icon kinds and any alternatives in the definition. Match marker keys to the C sub-IDs. Check both door boxes and `Disabled`, item `Unveiled` and `PickedUp`, boss discovery and the usable's `Completed`. | H, J, 0e66344 |
| proven | Revelation | The ordinary camera-update route requires nonempty scenario, map, false 0df2568 and 1196fd8, state 1 and current scenario. Check the camera gates above. Logic shapes can mark cells separately. | 0e8fe8c M Update_le8fe8c, 0e911c8, 0a3ef6c |
| unresolved | Final appearance | The definition reader, icon pass and style table don't give shipped +b2 flags, actual blink timing, every later drawing gate or pixel colour. Check `.bmmdef`, then compare a fresh visit, return and reload. | 0e66344, 0e9336c, 0e8d8c4, 0eb7ff0 |

See [spawn memory](spawning.md#death-leaving-and-saving) and [Corpius’s reward](corpius.md#defeat-and-ability).

## Check

No standalone example. Door closure needs live collision queries, state and actor links. Restoring map cells needs
blackboard records. Both require more than a few substitutes (08d4e14, 08d498c, 0e78d08).
