# Rooms

How a scenario and its sub-areas load, change and unload, how the camera's bounds tie in, and what a new room needs,
in 2.1.0. The marks (**proven**, **default**, **observed**, **unresolved**) are defined in [`README.md`](README.md).
Lengths are game units, times are seconds. "2577" is `src/game/UnkTU2577/`, with `UnkTU2577_` left out of its file
names; "Mgr" is `src/game/UnkTU2577/UnkTU2577_SubAreaMgr_ovb0189.cpp`; "CSAM" is `src/game/CSubAreaManager.cpp`; "CBC"
is `src/game/CCameraBoundaryCtrl/`; "L0ee" and so on are `src/lifted/lifted_0ee.cpp`.

Two functions this page needs aren't proved, so what rests on them is marked unresolved: `fn_710027563c` (reads
`.bmsnav`), in `src/`, and `fn_7100116de0` (a point in one polygon), a draft.

## In short

```
  .bmscc  collision objects, by id          .brsa  setups, each a list of sub-areas (CSubareaInfo)
              ^                                        |  sId, sPackSetId, asItemsIds, vsCameraCollisionsIds
              '---- vsCameraCollisionsIds names them --'
                                                       |  asItemsIds names groups
  .brfld  the scenario's layers: groups of entities, sounds, lights  <--'
```

- **A room is a sub-area**: a list of groups to switch on, a pack to load, and the camera's bounds. The bounds are also
  how the game tells which sub-area a point is in: nothing else on this page asks where a sub-area is.
- The **"Default" setup decides which sub-areas exist**. A sub-area listed only in another setup is never built.
- A change is either **at once** (state 1, both sub-areas on for a while) or **behind a black screen** (state 2), and
  the second is forced when something has to be loaded or released, unless an animated camera runs.

## Types

| Type | What it is | Mark | Function, file |
|---|---|---|---|
| `CScenario` | the scenario (0x930 bytes), held by the game manager at +0x608 | proven | `fn_7100df0544`, `src/game/UnkTU2553/UnkTU2553_LoadScenario_ldf0544.cpp` |
| its layers, +0x20[3] | `rEntitiesLayer`, `rSoundsLayer`, `rLightsLayer`: each has groups, by id, of actors | names proven; order proven by the parts below | `src/reflection/CScenario.cpp`; `fn_7100facbe8`, `src/game/UnkSubareaSetupState.cpp` |
| its lists, +0x2a0, +0x310, +0x380 | the actors in the scenario; those still to be added; those still to be taken out. The last two fill only while +0x3f0 is set, which was found only while the first is being emptied, and are worked off afterwards. Emptying clears the first two | proven | `fn_71011a2770`, `fn_71011a2a24`, `src/game/CScenario/CScenario_Actors_ovb0032.cpp`; `fn_71011a2dac`, `fn_71011a2e1c`, L11a; `CScenario_ClearActorLists`, `src/game/CScenario/CScenario_Flush_l1a1e34.cpp` |
| `CSubAreaManager` | one for the game; `vSubareaSetups` and `vCharclassGroups` are its fields in the file | proven | `fn_7100ee021c`, `src/reflection/registration_01.cpp` |
| a setup, `vSubareaSetups` | an id (`sId`) and its sub-areas (`vSubareaConfigs`) | proven | `fn_7100fb2988`, `src/reflection/registration_02.cpp` |
| `CSubareaInfo` | one sub-area in one setup, see below | proven | `fn_7100fa1254`, same file |
| an entry, +0x860 (0x188 bytes) | one sub-area at run time: its id (+0x0), its `CSubareaInfo` of every setup (+0x10), the merged setup (+0x38), the setups applied (+0x150) | proven | `fn_7100fab4a0`, `src/game/UnkTU2611/UnkTU2611_SetUp_lfab4a0.cpp`; `fn_7100fabd60`, `UnkTU2611_SelectSetup_lfabd60.cpp` beside it |
| the merged setup, entry +0x38 | "Default" first, then each further setup over it: a later one replaces an id, list, pack or distance only when it has one, but always both flags. Taking a setup away merges the remaining ones over the old result, so a pack or distance it gave stays unless one of them has its own; only a return to "Default" clears it first | proven | `fn_7100fa5c40`, `src/base/reflection/reflection_MergeRecord_lfa5c40.cpp`; `fn_7100fad0bc`, `UnkTU2611_RemoveSetup_lfad0bc.cpp`; `fn_7100fab880`, `UnkTU2611_Records_ovb0259.cpp`, both in `src/game/UnkTU2611/` |
| a collision object | a collider of `.bmscc` with a name and a shape; the manager finds it by name at +0x8d8 | proven | `fn_7100ee2928`, `fn_7100ee2864`, Mgr |
| the group, +0x930 | the collision objects that a sub-area names, made empty at load | proven | `fn_7100ee2768`, L0ee; `fn_7100ee2864`, Mgr |

What a `CSubareaInfo` holds (names **proven** by reflection; the use by the function named):

| Field | Use | Function, file |
|---|---|---|
| `sId`, `sSetupId` | the sub-area; the setup this is for | `fn_7100fa5c40` |
| `sPackSetId` | the files to load are what the file device lists under this path | `fn_7100ee7e74`, 2577 `ListFiles_ovb0190.cpp` |
| `asItemsIds` | nine ids, one per part (`ESubAreaItem`), see below | `fn_7100fac818`, `src/lifted/lifted_0fa.cpp` |
| `vsCameraCollisionsIds` | the collision objects that are this sub-area | `fn_7100fad66c`, `src/game/UnkSubareaSetupState.cpp` |
| `bDisableSubArea` | the sub-area isn't found by its collision objects | `fn_7100fad66c`; `fn_7100ee29a0`, 2577 `FindAreaObjectAt_lee29a0.cpp` |
| `sCharclassGroupId` | names one of `vCharclassGroups`, whose `vsCharClassesIds` are loaded with it | `fn_7100eeb87c`, 2577 `GatherIds_leeb87c.cpp` |
| `fCameraZDistance`, `bIgnoreMetroidCameraOffsets` | given to the main camera's "METROID" controller | `SubArea_ApplyCameraSettings`, CSAM |
| `vsCutscenesIds` | cutscenes, by path, loaded and released with the sub-area | `fn_7100fa8658`, `src/lifted/lifted_0fa.cpp`; `fn_7100ee7808`, `src/game/UnkTU2577/fn_7100ee7808.cpp` |

The nine parts (names **proven** by reflection, `ESubAreaItem`). "Empty" is what an empty id becomes in the "Default"
setup: a prefix with the sub-area's `sId` (**proven**: `fn_7100fab4a0`; the prefixes: `fn_7100fb1c80`,
`src/game_s7/fn_7100fb1c80.cpp`).

| # | Part | Empty | What the id names | Mark |
|---|---|---|---|---|
| 0 | `ScenarioCollider` | stays empty | the level collider to use | proven: `fn_71011a2fd0`, `src/game/CScenario/CScenario_SetActiveCollider_l1a2fd0.cpp` |
| 1 | `LightGroup` | `lg_` | group of the lights layer, and lights of the renderer | proven: `fn_7100facbe8`, `fn_7100fac2d4` |
| 2 | `SoundGroup` | `ssg_` | group of the sounds layer | proven: `fn_7100facbe8` |
| 3 | `SceneGroup` | `sg_SubArea_` | group the renderer shows | proven: `fn_7100facbe8` |
| 4 | `LogicEntityGroup` | `eg_` | group of the entities layer | proven: `fn_7100facbe8` |
| 5 | `BreakableTileGroupGroup` | `bg_SubArea_` | breakable tiles | proven: `fn_7100facbe8` |
| 6, 7, 8 | `EnvironmentPreset`, `EnvironmentSoundPreset`, `EnvironmentMusicPreset` | stay empty | presets of `.brev`, `.bres`, `.brem` | proven that the environment gets them: `SubArea_ApplyEnvironmentSettings`, CSAM; which file each is in: unresolved |

`fn_7100facbe8` is the hand-over between two setups. `fn_7100fac2d4` (both in `src/game/UnkSubareaSetupState.cpp`)
switches one part of a sub-area on or off, 0 to 5 in the same way; 6 to 8 only go to the environment. All **proven**:

- A part that is already so is left alone, and a **locked** one (its bit at +0x178) changes only by force.
- **Two rooms that both name a level collider:** switching part 0 *off* also makes its collider the active one. After a
  change at once the old room's parts go off last, so the old room's collider is active again, and is saved as the
  active one. After a black screen the old one goes off first, so the new one stays. If the new room names a collider
  and the old doesn't, it stays either way.

## Loading a scenario

`fn_7100df0544` does this in order, and may give up after most steps when the load is cancelled (+0x5b4 has a bit for
each kind of file; without it the step is skipped). `<path>` is `<root>maps/levels/<level>/<scenario>/<scenario>`.
All **proven** there unless the row says otherwise.

| # | Step | File | When the file is missing |
|---|---|---|---|
| 1 | the scenario object is made; the renderer gets level and scenario (`fn_71002198cc`, L021), unless resources are kept from before | the renderer's own | unresolved |
| 2 | the sub-area manager is reset (`fn_7100eecd08`, Mgr) | none | |
| 3 | script, then Lua `Scenario.SetCurrentScenario` | `<path>.lua` | neither that call nor step 13 is made |
| 4 | level collision; only in the modes INGAME, EDITOR, VIEWER, MAINMENU | `<path>.bmscd` | the reader returns no colliders (`fn_7100860830`, `src/game/CCollisionComponent/CCollisionComponent_LoadRecords_l860830.cpp`); no level collider is active then (`fn_71011a224c`, `src/game/CScenario.cpp`) |
| 5 | environment, sound and music presets (`fn_7100d8d154`, `src/base/reflection/reflection_Load_ld8d154.cpp`) | `<path>.brev`, `.bres`, `.brem` | each is skipped unless the path registry knows it (`fn_7100f9bf8c`, `fn_7100f947b0`, `fn_7100f89450`) |
| 6 | navigation mesh (`fn_71011a21ec`, L11a) | `<path>.bmsnav` | unresolved (`fn_710027563c`) |
| 7 | the layers and their actors (`fn_71011a2190`, `src/game/CScenario.cpp`) | `<path>.brfld` | nothing is read, and the load goes on (`fn_7101062398`, `src/game/UnkObjectFileRead.cpp`) |
| 8 | the manager is reset again, then camera collision (`CSubAreaManager_LoadScenarioCollision`, CSAM), then a new empty group | `<path>.bmscc` | there are no collision objects, and the names in the setups find none (`fn_7100ee2ebc`, CSAM) |
| 9 | setups and character groups, then the entries (`fn_7100ee400c`, 2577 `BuildAreas_lee400c.cpp`) | `<path>.brsa` | skipped unless the path registry knows it; without a "Default" setup no entry is built |
| 10 | each entry's saved setups are applied, "Default" when none is saved (`fn_7100faba64`, `src/game/UnkSubareaSetupState.cpp`), and its collision objects join the group (`fn_7100ee4400`, L0ee) | the blackboard | a setup the sub-area isn't in is skipped (`fn_7100fabd60`) |
| 11 | the sub-area with the id "GLOBAL", if there is one, is loaded and switched on (`fn_7100eed904`, L0ee) | its pack | |
| 12 | the player is put at the start point; the first sub-area is chosen, see below; actors in no sub-area's group are gathered (`fn_7100eebbb0`, L0ee) | none | |
| 13 | Lua `Scenario.InitScenario`, not in EDITOR or VIEWER | none | |
| 14 | parts in the manager's mask (+0x9d8) are switched on for sub-areas not in use, and locked for all; sub-areas inside "LS_EmmyZone" are marked, with the zone's music if part 8 is empty (`fn_7100eece10`, 2577 `Refresh_leece10.cpp`; `fn_7100eed068`, 2577 `MarkEmmyZone_leed068.cpp`); then fade, music, sound | none | |

- **The first sub-area** (**proven**: `fn_7100df0544`, `fn_7100ee2bd8`) must not be disabled, must hold the player's
  position in one of its `CAMERA_RED` objects *and* have the start point in its `LogicEntityGroup`. The first such one
  in the group's order wins; if there is none, this function makes none current. Every sub-area tried must have its
  `LogicEntityGroup` in the entities layer: the group is read without a test for null. Skipped without a player and in
  EDITOR and VIEWER.
- **Actors no sub-area lists** (**proven**: `fn_7100eebbd4`, 2577 `GatherOrphans_leebbd4.cpp`) are linked to the groups
  `eg_ORPHANS_Default`, `sg_ORPHANS_Default` and `lg_ORPHANS_Default`. What switches those on wasn't found. The group
  `eg_GLOBAL_` is switched on right after (`fn_7100eecca0`, Mgr; its name: `fn_7100ee1840`,
  2577 `InitGroupNames_lee1840.cpp`).

For Artaria in 2.1.0, open the scenario definition (`s010_cave.brfld`). Under `pScenario`, look up each
group in its layer's `dctActorGroups` and count the stored actor links before the game gathers orphans.

- `rEntitiesLayer`, `eg_ORPHANS_Default` has 0 links (*observed (data)*).
- `rSoundsLayer`, `sg_ORPHANS_Default` has 0 links (*observed (data)*).
- `rLightsLayer`, `lg_ORPHANS_Default` has 0 links (*observed (data)*).

These entries describe membership before `fn_7100eebbd4` runs. Registration is a separate operation
(`fn_71011a32d8`, `src/game/CScenario/CScenario_Register_l1a32d8.cpp`). A literal search for
`ORPHANS_Default` in the named members of Artaria's main and global sub-area packages found only those
dictionary keys. In Artaria's 2.1.0 sub-area definition (`.brsa`), a case-insensitive search of
`pSubareaManager`, including the `asItemsIds` lists, found no literal `ORPHANS`. Neither search tests
names built at runtime, indirect references or script execution. What activates the groups remains **unresolved**.

## Changing the sub-area

`CSubAreaManager_SetCurrentSubArea` (`fn_7100ee4f84`, CSAM) makes a sub-area current. Two numbers of the manager decide
how: **+0x108**, the kind (`CSubAreaManager::ETransitionType`: `None` 0, `Camera` 1, `Fade` 2, `FakeFade` 3), and
**+0x110**, the state.

```
                         nothing to load, kind isn't Fade
              .--------------------------------------------------> 1 both on -----------.
              |                                                      Camera: the view fits the new bounds
  no sub-area |                                                      FakeFade: the screen is black, or no fade runs
  yet --> 0 idle <----------------------------------------------------------------------'
    at once,  |                                                                          |
    state 0   '--------------------------------------------------> 2 black screen -------'
                         something to load or release, or kind is Fade
```

| What happens | Mark | Function, file |
|---|---|---|
| the same sub-area again without "force": nothing | proven | `fn_7100ee4f84` |
| no sub-area was current: environment, camera settings, files, parts, all at once | proven | `fn_7100ee4f84` |
| an animated camera (`CAnimatedCameraCtrl`) runs, and no force: nothing is loaded or released, so the change is at once unless the kind is `Fade` | proven | `fn_7100ee4f84` |
| another change while one runs: not refused here. In state 1 it takes over, and the first one's old parts are never switched off by it | proven | `fn_7100ee4f84`, `fn_7100ee62bc` |
| **state 1**: the new one's environment, camera settings and parts go on while the old one's parts stay on; Lua `CurrentScenario.OnSubAreaChange` is called now | proven | `fn_7100eeaed0`, 2577 `Enter_leeaed0.cpp` |
| state 1, lights: the new ones fade in over `fMaxFadeInTimeLights` 0.9, the old ones out over `fMaxFadeOutTimeLights` 1.2 (defaults) | proven | `fn_7100ee4d34`, 2577 `Fade_ovb0190.cpp` |
| state 1 ends, `Camera`: the camera controller finds its view inside the new bounds ("The ordinary walk"); the old one's parts go off | proven | `fn_7100eeb834`, `src/game/CSubAreaManager/CSubAreaManager_Resume.cpp`; `fn_7100ee62bc`, 2577 `FinishChange_lee62bc.cpp` |
| state 1 with `None`: `fn_7100eeb834` doesn't end it. The kind starts as `None` | proven; whether something else ends it: unresolved | the same; `fn_7100ee1f34`, 2577 `Construct_lee1f34.cpp` |
| state 1, `FakeFade`: 0.2 to black; parts, camera settings, environment and Lua wait until the screen is black | proven | `fn_7100eeaed0`, `fn_7100ee4d34`, `fn_7100ee62bc` |
| **state 2**: 0.1 to black, then 5 more updates; the old one off, files released and loaded, a waiting setup applied, the new one on, Lua called, 0.2 back in | proven | `fn_7100ee6884`, 2577 `BeginFade_lee6884.cpp`; `fn_7100ee5dcc`, 2577 `CompleteChange_lee5dcc.cpp` |
| state 2 when the screen is black already and no interface is in the way: completed in the same call | proven | `fn_7100ee6884` |
| state 2 when no fade runs and the screen isn't black: given up, state 0, though the new one stays current | proven | `fn_7100ee4d34` |
| in state 2 and in `FakeFade` the player is kept within 200 of where the change began and isn't let back towards it; not when old and new are the same sub-area (more exceptions, not listed) | proven | `fn_7100ee5bc4`, 2577 `Follow_ovb0190.cpp`; `fn_7100ee6ae4`, `BeginFollow_ovb0190.cpp` |
| after any completed state 2, and after a `FakeFade`, the kind is `Camera` | proven | `fn_7100ee5dcc`, `fn_7100ee62bc` |
| what counts as something to load or release: any character class, cutscene or file of the pack that only one of the two has. "What is loaded" has the lists | proven | `fn_7100ee6d00`, CSAM; `fn_7100ee7438`, 2577 `CompareNames_lee7438.cpp`; `fn_7100ee7808` |

The kind is set by Lua `SetSubAreasPreferredTransitionType` (`fn_7101083ba0`, L108) and by
`CSubareaTransitionTypeLogicAction` (`fn_7100a54590`, L0a5) (**proven**).

**Ways a change can start:**

| Way | What it does | Mark | Function, file |
|---|---|---|---|
| ordinary walk | the sub-area of the next collision object, without force | proven | "The ordinary walk"; `fn_7100eeb11c`, L0ee |
| an id | makes it current. With an id that doesn't exist **no sub-area is current** | proven | `fn_7100eed85c`, `src/game/UnkTU2577/fn_7100eed85c.cpp` |
| the camera's position | when the current sub-area is switched off: the sub-area, other than the camera's own object, whose object holds the camera controller's point. Needs a boundary controller with a collision object. If no other object holds the point, it reads through a null pointer | proven | `fn_7100eed550`, 2577 `EnterSubArea_leed550.cpp` |
| Lua `SetSubAreaEnabled` | the current one off: the row above. Else only the parts go on or off | proven | `fn_7101083c30`; `fn_7100eed4b0`, 2577 `SetSubArea_leed4b0.cpp` |
| Lua `SetCollisionCameraLocked` | the sub-area of that collision object, unless it is current, with force, on the next update in state 0; the walk then keeps to that object | proven | `fn_71010838a0`; `fn_7100ee49f0`, 2577 `Update_lee49f0.cpp` |
| event `CCharClassForceChangeToSubareaEvent` | `sSubareaID` as an id, without force. `bInCutscene` (default true) ends the change at once; `bFade` (default false) allows the black fade. **If the change goes to state 2** (something to load, or kind `Fade`) and the screen isn't black already, either default drops it half done and the files don't come. With `bInCutscene` the old parts go off and the new ones don't come on (with `FakeFade` they do). With both false the state is given up: the old parts stay on, the new ones don't come | proven | `fn_7100bacb60`, L0ba; `fn_7100ee4f84`, `fn_7100ee6884`, `fn_7100ee4d34`, `fn_7100ee62bc` |
| `CAccessPointCommanderComponent` | an id, with force, ended at once and without the fade; if it goes to state 2 it is dropped half done, as in the row above | proven | `fn_7100a69c70`, `src/game/CAccessPointCommanderComponent/CAccessPointCommanderComponent_Update_la69c70.cpp` |
| a setup change of all sub-areas: Lua `PushSetup`, `PopSetup`, `ResetToDefaultSetup`, `CChangeSetupLogicAction`, `CCharClassPushSetupEvent`, `CCharClassPopSetupEvent`, `CCharClassSetSubAreaSetupEvent` without a sub-area, a boss's defeat (`fn_71003aea40`) and other game code | waits while a change runs (64 places). If the current one has something to load or release for it, by the rule above: state 2 with the same sub-area | proven | `fn_7100ee8044`, CSAM; `fn_7100eea3fc`, `fn_7100eea334`; `fn_7100bcbb30`, `fn_7100bcb03c`, `src/game/CCharClassPopSetupEvent/CCharClassSetupEvent_Apply_A5_b74.cpp`; `fn_7100ee4550`, Mgr; `fn_7100ee4704`, 2577 `Request_ovb0190.cpp` |
| a setup change of one: `CCharClassSetSubAreaSetupEvent`, Lua `ResetSubareaToDefaultSetup` | applied at once, without loading files. For the current sub-area the parts are handed over. If the setup disables it and the camera has a collision object, the sub-area of that object, else of one at the camera's point, becomes current | proven | `fn_7100eee1f8`, 2577 `SetupSubArea_leee1f8.cpp` |
| Lua `PushSubareaSetup` and `PopSubareaSetup` | **both take the setup away**: they call the same function | proven | `fn_7101083640`, `fn_7101083770`, `src/game/UnkTU2666/UnkTU2666_lua_ovb0162.cpp`; `fn_7100eee61c`, 2577 `ApplySetup_leee61c.cpp`; `fn_7100fad0bc` |
| events `CCharClassForceEnableSubareaEvent`, `CCharClassForceDisableSubareaEvent` | the chosen parts of one sub-area are unlocked and switched by force, handed over from or to the current one if that is another. Enabling applies its environment presets, those among the chosen parts; disabling applies the current one's three. It doesn't become current | proven | `fn_7100eeeda4`, 2577 `Enable_leeeda4.cpp` |

## The ordinary walk

On every update the boundary controller calls its virtual at +0x1b0 (`fn_71007643c0`, CBC
`CCameraBoundaryCtrl_Update_l7643c0.cpp`; `fn_7100764a50`, CBC `CCameraBoundaryCtrl_Confine_l764a50.cpp`), which is
`fn_7100766a68`, CBC `CCameraBoundaryCtrl_ChangeArea_l766a68.cpp`. A row that names no function rests on that one.

| Step | Mark | Function, file |
|---|---|---|
| the point is the player's position, not the camera's. While an action has `CCharClassMetroidCameraFollowMorphBallDCCamTrack` it can be a point of the model instead | proven | |
| a present object whose sub-area is gone or disabled doesn't keep her. Without any present object the camera first takes one of the current sub-area's that holds its own point | proven | `fn_7100eeb730`, Mgr |
| while the present object holds the point: nothing. While a change runs (states 1 and 2) or something else holds the player (her component at +0x260): nothing | proven; the point in one polygon: unresolved (draft `fn_7100116de0`) | `fn_7100eef674` |
| with a locked object ("Ways a change can start"), that one is next, wherever the player is | proven | `fn_7100eeb244` |
| otherwise the next is the last object of the group that holds the point, is `CAMERA_RED`, isn't the present one, and belongs to a sub-area that isn't disabled | proven | `fn_7100ee29a0` |
| the camera remembers the old object as previous and takes the new one; the first entry that isn't disabled and lists its name becomes current | proven | `fn_7100eeb11c`; `fn_7100ee2d84`, 2577 `FindSubArea_lee2d84.cpp` |
| while there is a previous object, the controller tests the old shape against the new one. No contact: the previous one is forgotten and this way never ends state 1. Contact is outlines that cross or just touch; a shape wholly inside the other has none, see [`colliders.md`](colliders.md), "Who meets whom" | proven | `fn_7100763fc0`, CBC `fn_7100763fc0.cpp`; `fn_7100d51368` |
| contact: when the view, made up to 50 smaller on each side, no longer touches the new shape's outline, the change ends | proven | `fn_7100763fc0`; `fn_7100766934`, CBC `CCameraBoundaryCtrl_b52.cpp` |

- **No object at the point:** the present object, the sub-area and the camera's limits all stay as they are. The only
  difference is that the point the camera follows is held at or below a height that the controller keeps at +0x274
  (**proven**: `fn_7100764a50`; what sets that height: **unresolved**).
- **On the update that starts a change at once** the camera holds its place, unless a fade runs or an easing is
  pending; from the next one it eases to the new limits (**proven**: `fn_7100764a50`; for `CRailCameraCtrl`,
  `fn_71007643c0`).

## What is loaded, and who holds it

| What | When | Mark | Function, file |
|---|---|---|---|
| character classes | if the two lists differ in any id, all old ones go and all new ones are loaded, the shared ones too, and so it is with cutscenes and files | proven | `fn_7100ee7438`, 2577 `CompareNames_lee7438.cpp` |
| cutscenes, files of the pack | with the same classes, only what one of the two has is released or loaded. | proven | `fn_7100ee6d00`, CSAM; `fn_7100ee7808`; `fn_7100ee9488`, `fn_7100ee98d4`, 2577 `ReleaseFiles_lee9488.cpp`, `LoadPaths_lee98d4.cpp` |
| order | cutscenes, old classes, then the camera and renderer are cleared, old files, new classes, new files | proven | `fn_7100ee8ea4`, 2577 `Release_lee8ea4.cpp` |
| loading waits | the game stays in the loop until the file device and the sound system have taken every file | proven | `fn_7100ee98d4` |
| who holds them | the manager: +0x338 character classes, +0x360 cutscenes, +0x388 files, +0x3b8 files asked for early | proven | `fn_7100ee96f0`, 2577 `LoadIds_ovb0190.cpp`; `fn_7100ee98d4`; `fn_7100ee9bfc` |
| asked for early: Lua `PreloadSubAreaPacks` | the files of one sub-area, not the current one; a second call lets the first one's go | proven | `fn_7100ee9bfc`, 2577 `RequestFiles_lee9bfc.cpp`; `fn_7100ee48ec`, Mgr |
| kept over a change | the scenario's layers, collision objects, entries and navigation mesh: no step of a change touches them | proven for the steps named here | `fn_7100ee5dcc`, `fn_7100ee62bc` |
| leaving the scenario | Lua `OnExit`, the layers emptied, the camera reset, the scenario destroyed, which resets the manager: every part off by force, all it holds released, setups, entries, groups and collision objects dropped, state 0; it leaves the kind as it is | proven | `fn_7100ee34f0`, CSAM; `fn_7100def930`, `src/game/UnkTU2553/UnkTU2553_Exit_ldef930.cpp` |

## Camera bounds

| What | Mark | Function, file |
|---|---|---|
| a record of `.bmscc` has a name, a group, a type, the kinds it collides as, two flags and a shape | proven | `fn_7100d45fd8`, `src/game/logic/collision/CCollisionImporter/CCollisionImporter_ReadCollider_ld45fd8.cpp` |
| each is kept under its name | proven | `fn_7100ee2ebc`, CSAM; `fn_7100ee2928` |
| it counts as bounds only with the kind `CAMERA_RED` (bit 2, asked for as mask 4) | proven | `fn_7100d4bc00`, `src/game/UnkTU2507/UnkTU2507_ReadShapeKinds_ld4bc00.cpp`; `fn_7100ee29a0`, `fn_7100ee2bd8` |
| its shape must be `POLYCOLLECTION2D`: every search reads polygons only | proven; with another shape they read through a null pointer | `fn_7100d462b4`, `src/game/logic/collision/UnkShapeFactory.cpp`; `fn_7100ee2bd8`, `fn_7100eeb730`, Mgr |
| it holds a point when any of its polygons does | proven; the test of one polygon: unresolved (draft) | `fn_7100d65fb0`, `src/game/logic/collision/CPolygonCollectionShape/CPolygonCollectionShape_AnyHit_b46.cpp` |
| the camera without a collision object isn't limited | proven | `fn_7100764a50` |
| the view that is limited: what the camera sees at its target's depth, less 40 on the left and right and 24 above and below | proven | `fn_7100764a50` |
| 8 rays run along the view, 4 upright and 4 level. Where they hit the shape the view is pushed back, then moved towards the player if it was pushed up or down, then checked upright once more | proven | `fn_71007659f8`, CBC `CCameraBoundaryCtrl_Probe_l7659f8.cpp`; `fn_7100764a50` |
| all this only while the controller's virtual at +0x1a8 allows it; the base and "METROID" answer with the byte +0x264, which starts as true. With the byte +0x265 set, as `CRailCameraCtrl` does, the update returns before it | proven | `fn_71007643c0`; `fn_7100750b4c`; `fn_7100935680`, L093; `fn_7100763ed4`, CBC `fn_7100763ed4.cpp`; `fn_71009d799c`, `src/game/CRailCameraCtrl/CRailCameraCtrl_Ctor_ovb0049.cpp` |
| from one object to another the camera eases with 8.0 and 0.3, or the values above 0 that Lua `SetCollisionCameraTransitionOverride` gave for that pair of names; with 10.0 and 0.01 instead when the controller's virtual at +0x198 says so | proven | `fn_7100764a50`; `fn_7100eeb330`, 2577 `SetEntry_leeb330.cpp`; `fn_7100eeb670`, `src/game/CSubAreaManager/CSubAreaManager_Lookup_A6_b72.cpp` |

## What a new room needs

In an existing scenario, unless the row says otherwise. Every "why" is **proven** by the function named, except where a
row says so.

| What | File | Why the code needs it | Without it |
|---|---|---|---|
| a `CSubareaInfo` in the setup "Default" | `.brsa` | entries are built from that setup alone (`fn_7100ee400c`) | the room doesn't exist, even if another setup lists it |
| an `sId` no other sub-area has | `.brsa` | every search by id takes the first (`fn_7100eed85c`) | the second is never reached by id |
| a collision object: `CAMERA_RED`, `POLYCOLLECTION2D` | `.bmscc` | it is where the room is, and the camera's limit (`fn_7100ee29a0`, `fn_7100764a50`) | walking in doesn't change the sub-area; without the kind it is passed over, and **with the kind but another shape the search reads through a null pointer** |
| its name in `vsCameraCollisionsIds`, in one sub-area only | `.brsa` | only named objects join the group (`fn_7100ee2864`), and the first entry with the name wins (`fn_7100ee2d84`) | an unnamed object is never tried; a name with no object is ignored |
| bounds that touch the neighbour's | `.bmscc` | an at-once change of kind `Camera` ends only after contact of the two shapes: outlines that cross or just touch (`fn_7100763fc0`) | the old room's parts stay on and state 1 stays, so setup changes of all sub-areas and the camera lock wait. A black-screen change or a `FakeFade` doesn't test this |
| groups for its actors, sounds and lights, named by `asItemsIds` or by the prefix and `sId` | `.brfld` | the room's parts are looked up by that id (`fn_7100fab4a0`, `fn_71011a32d8`, `src/game/CScenario/CScenario_Register_l1a32d8.cpp`) | a missing group is skipped silently on a change, but at load the `LogicEntityGroup` of a room at the player's position is read without a test for null (`fn_7100df0544`); actors in no group land in `..._ORPHANS_Default` |
| `sPackSetId`, a path the file device knows | `.brsa` | the room's files are listed from it (`fn_7100ee7e74`) | none are loaded for the room |
| `sCharclassGroupId` and that group, for characters no other room has loaded | `.brsa` | the classes to load come from it (`fn_7100eeb87c`) | none are loaded for the room; an unknown id counts as empty |
| the start point in the room's `LogicEntityGroup`, and inside its bounds; only if the game can start there | `.brfld`, `.brsa`, `.bmscc` | both are asked at load (`fn_7100df0544`) | the load makes no sub-area current |
| a level collider with the name in part 0; none is needed to keep the one in use | `.bmscd` | it replaces the scenario's collider (`fn_71011a2fd0`) | an unknown name changes nothing. If a neighbour names one too, see "Two rooms that both name a level collider" |
| a collider "collision"; only for a new scenario | `.bmscd` | it is the one used when the save names none (`fn_71011a2500`, `fn_71011a224c`, `src/game/CScenario.cpp`) | no level collider is active |
| the navigation mesh under the room | `.bmsnav` | with `bKillPlayerOutsideScenario` (default false) a player in no cell is killed, and one in a cell too unless one of many tests lets them off (`fn_7100ee5588`, 2577 `TryPrompt_lee5588.cpp`; not listed here) | nothing here, while that is off |
| ids of presets for parts 6, 7, 8 | `.brsa`; `.brev`, `.bres`, `.brem` | given to the environment on entering (`SubArea_ApplyEnvironmentSettings`) | an empty id is given; what the environment does with it: unresolved |
| `fCameraZDistance` above 0, only for a distance of its own | `.brsa` | only a value above 0 is merged, in "Default" too (`fn_7100fa5c40`) | the camera uses its own distance (`fn_7100935cb8`, `src/game/CMetroidCameraCtrl/CMetroidCameraCtrl_b42.cpp`) |
| the whole set of files, `<scenario>` with each extension; only for a new scenario | see "Loading a scenario" | the names are built from level and scenario (`fn_7100df0544`, `fn_7100e01d98`) | see that table |

## Unresolved

- How a point on the edge of a polygon counts (draft `fn_7100116de0`).
- What a missing `.bmsnav` does (`fn_710027563c`), and what sets the height at +0x274 of the camera's controller.
- What switches on the `..._ORPHANS_Default` groups, and which kind of change the game's scripts choose first.

## Check

None. The small pieces worth running are the point in a polygon and the choice of the object at a point; the first is
only a draft, and the second calls it. A check would test the draft, not the game.
