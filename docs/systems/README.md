# Systems that mods build on

What the decompiled code proves about the systems that modding projects build on, one page per system, for issue #1478.
Matching comes first; these pages don't rename anything and don't change what a function counts as.

**Every value has one of four marks:**

- **proven**: the code says it, in a function that matches or is proved the same (`data/equivalence.csv`).
- **default**: the code sets it at startup, and the game's data files may replace it ("Where data takes over" below).
- **observed**: a single value read from the game's data files (*data*) or measured while playing (*play*), in version
  2.1.0, with its unit, its source and how to get it again. The code can't show it, so it is never proven.
- **unresolved**: this repository can't show it. Where a draft (`drafts/`) suggests an answer, the row says so: a
  draft is a close reading that doesn't match yet, not proof.

A page has: the types with their sources, one table per behavior with a function and file for every row, what the
animation or data files decide, what is unresolved, and the smallest check that runs without game files.
[`spider-magnet.md`](spider-magnet.md) is the first and the model for the rest.

## Where data takes over

- **Tunables** (classes with `CTunable` in the name): at startup the game sets each member to the default in its class
  description (`src/reflection/`), then reads `rom:system/tunables/tunables.btunda` over them (`fn_710013af08`,
  `src/game/UnkTU112/UnkTU112_Tunables_ovb0235.cpp`), then `rom:config.ini` (`fn_710013b0e0`,
  `src/base/UnkTunableRegistry.cpp`, not matched yet). So a tunable's value in the code is a default.
- **Everything else** comes from files that the code names by kind, class and extension. These are the ones the pages
  need (`fn_7100d96670`, `src/game_s7/fn_7100d96670.cpp`, which lists more; other sources are in the row):

| Holds | Class | Extension |
|---|---|---|
| a scenario; its logic | `CScenario`; `CScenarioLogicImporter` | `.brfld`; `.bmsld` |
| a scenario's sub-areas | `CSubAreaManager` | `.brsa` |
| level collision; camera collision | `CCollisionImporter` | `.bmscd`; `.bmscc` |
| navigation mesh; links across it | `navmesh::CNavMesh`; `CDynamicSmartLinkRules`, `CDynamicSmartLinkGroup` | `.bmsnav`; `.bmslink`, `.bmslgroup` |
| an actor's components and their values (`CCharClass...`) | `CActorDef` | `.bmsad` |
| an actor's actions, with their events and tracks | `CActionSet`, `CAction` | `.bmsas`, `.bmsact` |
| an enemy's decisions | `behaviortree::CBehaviorTree` | `.bmtre` |
| scripts | `CLuaLibraryManager` | `.lc` |
| minimap; its symbols | `CMinimapData`; `CMinimapDef` (`src/game_s7/fn_7100e63280.cpp`, `fn_7100e72680.cpp`) | `.bmmap`; `.bmmdef` |
| animation blending | `animtree::CAnimTreeRes` (`src/game/animtree/CAnimTreeRes/fn_71002e0370.cpp`) | `.bmsat` |

None of these files is in this repository, and none may be added. A single observed value in a row is all that a page
may take from them: no table, record or list of a class's values.

## The split

"Done" is the share of the system's bytes that match or are proved, on 2026-12-30 at main fa0fa98a5, counted over the
translation units (`data/tu_status.csv`) named after the classes in the row and their `CCharClass...` twins; code of
the system in other units isn't counted. "Still open" names the largest functions that aren't done; an address without
a mark is only a draft, *m* and *M* are in `src/` but not matched. The two "can show" columns are the plan for each
page, taken from the classes, their fields and the file kinds above; only the Spider Magnet's code has been read for
this.

### Abilities, enemies and bosses

| System | Classes | The code can show | Only data can show | Done; still open |
|---|---|---|---|---|
| Spider Magnet | `CSamusMagnetGloveMovementState`, `CMagnetSurfaceComponent`, `CMagnetSurfaceHuskComponent`, `CMagnetSlidingBlockComponent` and its kinds | when it attaches, lets go and turns a corner, reach, action names | climbing speed, length of a turn or landing | 91%; 71009ab50c, 71009a9cdc, 71009aaa98 |
| Corpius | `CScorpiusAIComponent`, nine `CScorpius...Attack`, `CScorpiusRegereratingMaskAction`, `CScorpiusPoisonousSpitMovementComponent`, their `CCharClass...` | phase conditions, which attack is allowed when, attack steps, defaults | life, damage, hitbox sizes, telegraph and counter times | 96%; 7100693a3c, 7100688810, 710068af10, 71006927ec *M* |
| E.M.M.I. senses and states | `CEmmyAIComponent` and one per E.M.M.I., `CEmmyConfiguration` (136 values), `CEmmyMovement`, `CEmmyPatrolAction`, `CEmmyPatrolSearchingAction`, `CEmmySearchingAction`, `CEmmyChaseAction`, `CPerceptionComponent`, `CPerceptionRuleSet`, `CHearingSensor` | what each sense tests, what moves it between patrol, search and chase, defaults | the values each E.M.M.I. ships with, patrol routes | 95%, senses 100%; 7100566930 *m*, 7100517604, 71005679f0 *m* |
| E.M.M.I. grab and counter; Omega Cannon | `CEmmyGrabSamusAttack`, `CMeleeComponent`, `CSamusGrabMovementState`, `CHyperBeamGun`, `CAbilityMultiLockon` | order of a grab, which tests open a counter, charge and heat rules | the counter's window in the animation | 81% and 97%; 710092b970, 71005084dc, 710092f204 *m* |
| Dropter, Kreep, RockDiver | `CDropterAIComponent`, `CDropterDiveAttack`; `CKreepStoreHomePosAction`; `CRockDiverAIComponent`, `CRockDiverSpawnPointComponent` | Dropter's dive; for Kreep and RockDiver only these classes are named after them | the order of their states (`.bmtre`), attack times | 87%, 100%, 100%; 71004e8f84, 71004e9540, 71004ea914 |
| Animation event timing | 656 classes of events and tracks (`CEvent`, `CTrack`), the players behind them | what each event or track does when it fires | when it fires, muzzle and foot positions | 99.9%; 7100cc1790 |

### Rooms, movement and progression

| System | Classes | The code can show | Only data can show | Done; still open |
|---|---|---|---|---|
| Rooms: scenario and sub-area loading, resource lifetime | `CScenario`, `CSubAreaManager`, `CScenarioLogicImporter` | order of loading, which files a room needs, what changes a sub-area, when resources go | a room's contents | 92%; 7100eeeda4, 7100ee34f0 *m*, 7100ee6d00 *M*, 7100ee8044 *M* |
| Camera bounds | `CCameraBoundaryCtrl`, `CMetroidCameraCtrl`, `CLogicCamera`, `CRailCameraCtrl` | how bounds limit the view, that walking into the next sub-area goes through them (draft 7100766a68) | the bounds (`.bmscc`) | 87%; 71009d6d2c, 71009d6638, 7100766a68 |
| Collider selection, movement surfaces | `CCollisionComponent`, `CCollider`, `CShape` and its kinds, `CCollisionImporter` | shapes, masks and their names, which surfaces count as floor, slope or wall | each material and shape | 99%; 710086697c *M*, 7100d431f0 *M* |
| Spawning and actor lifecycle | `CSpawnPointComponent`, `CSpawnGroupComponent` | conditions and order of a spawn, what a spawn point must have | which spawn points exist | 98%; 71011258e4 *M*, 710111c0fc *m* |
| Navigation mesh | `navmesh::CNavMesh`, `CNavMeshGenerator`, `CNavMeshItemComponent`, `CDynamicSmartLinkRule` | what a mesh must hold, how links join it, what the generator builds | a room's mesh | 78%; 710027563c *M*, 710029ccec, 710028b724 |
| Player movement | `CSamusMovement`, `CPlayerMovement`, `CSamusAirMovementState` and the other states | conditions, state changes, defaults (slide distance, wall-kick rules) | jump height and speeds where animation or `.bmsad` sets them | 86%; 710098b7e8, 71009e5330, 71009e35a4 |
| Doors, elevators, progression, inventory, save | `CDoorLifeComponent`, `CElevatorUsableComponent`, `CInventoryComponent`, `CPickableItemComponent`, `CBlackboard`, `CSaveStationUsableComponent` | what a door or elevator needs, item and flag names in the code, save order | connections between rooms, flags set by scripts | 95% and 98%; 71008d3e44, 71008da6c0 *m*, 71009d16c4 |
| Map markers | `CMinimapManager`, `CMinimapData`, `CMinimapDef` | what makes a marker visible | marker positions and pictures | 92%; 7100e9e164, 7100ea1d78 |
| Model and joint transforms | `CModelInstanceComponent`, `CModelUpdaterComponent`, `CAnimationSkeletonTransformer`, `CModelResource` | how a joint's transform is composed and read back | the skeletons | 91%; 71001acd88, 71011715d0 |

## Order of the batches

The two tables in turn; a batch is one page with its check, or one part of it that stands alone. An open batch of #1478
is finished first.

1. Spider Magnet: [`spider-magnet.md`](spider-magnet.md).
2. Corpius: [`corpius.md`](corpius.md).
3. Rooms, with the camera bounds: [`rooms.md`](rooms.md).
4. E.M.M.I. senses and states: [`emmi.md`](emmi.md).
5. Colliders: [`colliders.md`](colliders.md); movement surfaces: [`surfaces.md`](surfaces.md); spawning:
   [`spawning.md`](spawning.md); navigation mesh: [`navmesh.md`](navmesh.md).
6. E.M.M.I. grab and counter, Omega Cannon.
7. Player movement.
8. Dropter, Kreep and RockDiver.
9. Doors, elevators, progression and saves, then map markers.
10. Animation event timing.
11. Model and joint transforms.

A batch ends when every row has its mark and source and a second reader has read each row against the code. An open
function is a row marked unresolved, not a reason to wait: matching it stays with the matching work.
