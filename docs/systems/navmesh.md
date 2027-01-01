# Navigation mesh

What a navigation mesh holds, where it comes from, what changes it while playing, and how a way is found on it, from the
code of 2.1.0. The marks (**proven**, **default**, **unresolved**) are defined in [`README.md`](README.md). Lengths are
game units. Numbers such as "365" are `src/game/UnkTU365/` with `UnkTU365_` left out of the file names; "L02a" is
`src/lifted/lifted_02a.cpp` and so on; "NM" is `src/game/navmesh/`; "STAGE" is
`src/game/CNavMeshItemStage/CNavMeshItemStage_`; "ITEM" is `src/game/CNavMeshItemComponent/CNavMeshItemComponent_`. The
**mover** is whoever asks for a way.

Enemies have two kinds of path, and each row says which it means: the **search** goes from a start to a goal, the
**walk** follows the sides under an enemy without a goal.

One function isn't proved, so what rests on it is unresolved: the draft `fn_7100118ef0` of the generator.

## In short

- **The game can build a room's mesh itself.** Its generator is in the shipped code, and script functions start it. It
  makes the mesh from the level collider in use, the breakable tiles and the navigation items. **It saves nothing.**
- **A generated mesh isn't all that a loaded one is.** After a generation the search is given no links made beforehand,
  most unbroken tiles count as open until their next change, and items such as closed doors are left without a stage.
  See "What is missing after a generation".
- **Four things hang or break the generator:** open outlines in the level collider that don't join up into a closed one
  (it never ends), no level collider in use, no current player, and a shape that it uses whose `pLogicShape` is empty.
- **After a generation a search can read memory that isn't the mesh's:** the generation empties the list
  of door links, only doors put a part of it back, and every search reads it without a test. See "What is missing after
  a generation".
- **An enemy gets a walk along the sides at its reset only with `bInPathMode`, and most of those that go to a point
  follow the path found only with `bUseNavmeshPath`.** Both are false by default. Some classes do either without asking,
  the E.M.M.I. among them, see "What a new room needs for its enemies to move".
- **A navigation item's stage closes cells.** A stage lists the space that the object fills, not the space it frees.
- **A search from a point in no open cell answers "found"** with a straight line to the goal, through walls, and so does
  every search in a mesh without cells, which is what a room without a `.bmsnav` has. Callers learn only yes or no.

## Building a mesh

The functions are in the unit of the script table that is registered as `Game` (`fn_7101076ed0`,
`src/lifted/lifted_107.cpp`), and their names are the game's own strings (`data/functions/`). The table's contents
aren't in the repository, so that each is an entry of it, as `Game.GenerateNavMesh()`, is **unresolved**. All ignore
their arguments and return nothing. All but the empty ones do nothing without a scenario. **Proven**
(`src/lifted/lifted_109.cpp`, `src/lifted/lifted_0e0.cpp`):

| Script function | What it runs | Function |
|---|---|---|
| `GenerateNavMesh` | the whole generator, on the scenario's mesh | `fn_7101093d30` |
| `GenerateNavMeshAndSave` | the same; nothing is saved | `fn_7101093e70` |
| `GenerateNavMeshZones` | step 9 below. Alone it does harm: the items' stages keep pointing at the old zones, which are gone, and the new ones know no tile or item before the scenario's start | `fn_7101093e30` |
| `GenerateNavMeshLogicShapesValidPoints` | step 13 | `fn_7101093d60` |
| `GenerateNavMeshDynamicSmartLinkRules` | step 14 | `fn_7101093d90` |
| `GenerateNavMeshLogicShapesEdges` | step 10 | `fn_7101093dc0` |
| `GenerateEnemiesNavMeshDataAndSave` | steps 13, 14 and 10, in that order; nothing is saved | `fn_7101093df0` |
| `SaveNavMesh`, `GenerateAllNavMesh` | nothing: they are empty | `fn_7101093e60`, `fn_7101093ea0` |

| What | Mark | Function, file |
|---|---|---|
| The old mesh is emptied first: cells, corners, corner lists of navigable shapes, links, zones, search tree. The named sides go only in step 10, so after a generation that gives up the old ones stay, with the old cells' numbers | proven | `fn_7100297cd8`, 365 `Generate_l297cd8.cpp`; `fn_7100274df0`, NM `CNavMesh/CNavMesh_Clear_l274df0.cpp`; `fn_71002a18ac` |
| Then `CurrentScenario.OnGenerateNavMesh` is called, once, without arguments, by the whole generator only. Of the room only the player's z has been read by then, so a script can still change the rest: the level collider in use, tiles, items, spawn points, shapes. If it is missing or fails, the generation goes on | proven | `fn_7100297cd8`; `fn_71010c0bb0`, 2677 `Script_ovb0187.cpp`; `fn_71010c0d80`, `src/base/UnkLuaCall_b52.cpp` |
| A script function that adds a cell, a side or a link by hand: none found among the names of the script functions | unresolved | search of the `lua_bind::` names in `data/functions/` |
| It needs a **current player**: it reads the player's z without a test | proven | `fn_7100297cd8`; `fn_7100dec788`, `src/lifted/lifted_0de.cpp` |
| It needs a **level collider in use** (`.bmscd`): it reads it without a test, and takes no other. The setup of the sub-area chooses it, see [`rooms.md`](rooms.md) | proven | `fn_71002896f0`, 365 `BuildInitialCollider_l2896f0.cpp`; `fn_71011a2fd0`, `src/game/CScenario/CScenario_SetActiveCollider_l1a2fd0.cpp` |
| It needs a `pLogicShape` (null, **default**) in the shape component of every spawn point's `wpNavigableShape` and of every shape of step 10: it asks that shape for its kind before it tests that there is one | proven | `fn_7100299ec4`, 365 `SpawnVertexLists_l299ec4.cpp`; `fn_71002a1bbc`, 365 `KeyList_l2a1bbc.cpp` |
| It gives up, and leaves the mesh **empty**, when a part isn't convex, after the cutting (step 5) or the joining (step 7). Nothing tells the script | proven | `fn_7100297cd8`, which calls `fn_7100289344` (365 `TurnsOneWay_l289344.cpp`) after the joining; `fn_7100298590`, 365 `CutOutlines_l298590.cpp` |
| The generator's byte +0x40, which all these functions set to 0, and +0x4c, 1 while it runs: no code that reads either was found, so nothing is known to change with them, and a second call isn't held back | unresolved | search of the offsets in unit 365, its drafts and `src/lifted/` |
| Loading a room doesn't start the generator: no caller but the script functions was found | unresolved | search of `src/`, `drafts/` and the slot table for `fn_7100297cd8` and `fn_7100e02688` |
| Nothing found writes a `.bmsnav` | unresolved | search for the extension |

**When to call it.** A load reads, in order: script, `.bmscd`, environment, `.bmsnav`, `.brfld` (the actors), sub-areas.
Then the player is put at the start, the sub-area there is made the current one, and `Scenario.InitScenario` is called
(**proven**: `fn_7100df0544`, 2553 `LoadScenario_ldf0544.cpp`). Later the scenario starts, which looks up tiles and
items again, and `Scenario.OnLoadScenarioFinished` follows (**proven**: `fn_7100e0203c`, 2553 `FinishLoad_le0203c.cpp`;
`fn_71011a4050`, `src/game/CScenario.cpp`). So a generation in `InitScenario` has what it reads, and the start then
mends the closed tiles and the tables of forbidden sides in the next table. It gives no item its stage back. That is
read from the order of the calls; it hasn't been tried in the game.

### What is missing after a generation

The rows on closed tiles and on the items' stages come from step 14, so they also hold after
`GenerateNavMeshDynamicSmartLinkRules` or `GenerateEnemiesNavMeshDataAndSave` alone.

| What | Mark | Function, file |
|---|---|---|
| **Links made beforehand.** The manager copies them from the mesh before the generator has made them, and isn't told again. So the search finds none, until an item's stage adds its own. Links worked out during the search aren't touched, see "Links" | proven | `fn_7100297cd8`; `fn_7100ebf67c`, 2568 `SetMesh_lebf67c.cpp`; `fn_7100286c8c`, `src/game/UnkNavQuery.cpp` |
| **The list of door links, one entry per cell (+0x3b0).** The file's reader makes an empty entry for each cell. A generation sets the list's length to 0 and keeps its memory, with the pointers in it; the lists that they pointed to are freed. Then only the doors fill it: in step 12 each door that has started adds its links again, if it has any (see "Links"), and that makes the list as long as the highest cell where one starts, plus one. **The search reads the entry of every cell it expands, without a test of the length.** Above that cell it finds what the memory held before, and past the memory, or in a room that had no `.bmsnav` and no such door, whatever is there. It hasn't been tried in the game | proven | `fn_7100283204`, 356 `Expand_l283204.cpp`; `fn_7100274df0`; `fn_710027563c`, NM `CNavMesh.cpp`; `fn_71009c1180`, ITEM `Containers_ovb0100.cpp`; `fn_71008d109c`, 1376 `Start_l8d109c.cpp`; `fn_71008dcf38`, L08d; `fn_71008d8a8c`, 1376 `BuildNavLinks_l8d8a8c.cpp`; `fn_710027e02c`, NM `CNavMesh/CNavMesh_Misc_ovb0018.cpp` |
| **Fixed links** (`sNavMeshSmartLinksGroup`). A generation empties their table, and nothing was found that fills it again | the emptying: proven; the rest: unresolved, search for +0x338 | `fn_7100274df0` |
| **Closed tiles.** For its links the generator opens the cells of all tiles but types 5, 6 and 9 (`POWERBOMB`, `SCREWATTACK`, `SPEEDBOOST`), and closes those. It doesn't put this back: it lasts until the tile's next event, or the scenario's start | proven | `fn_710029a3c0`, 365 `RebuildRecords_l29a3c0.cpp`; `fn_71002b3828`, `src/game_s2/fn_71002b3828.cpp` |
| **Tables of forbidden sides** that items ask for (`tForbiddenEdgesSpawnPoints`): the items start while the manager knows no spawn point, so none is made. The scenario's start makes them | proven | `fn_71009c1180`, ITEM `Containers_ovb0100.cpp`; `fn_7100ec1278`, 2568 `Nav_ovb0241.cpp` |
| **The items' stages.** Every item is left without a current stage, whatever stage it had. Step 14 first switches all of them off, then tries each stage of each item in turn, and ends with none. `_default` stays, but a zone that it shares with another stage of the same actor is left open, see "What changes the mesh while playing". **So the cells of a closed door stay open until something gives its item a stage.** Any of its names works then, also the one that it had before | proven | `fn_710029a3c0`, 365 `RebuildRecords_l29a3c0.cpp`; `fn_71009bfda8`, `src/game/CNavMeshItemComponent/fn_71009bfda8.cpp`; `fn_71009c0eb0`, `src/lifted/lifted_09c.cpp` |
| **Paths that enemies hold** can't be used any more if the room has an unbroken tile or an item whose first stage closes a cell. The new cells are made open and closed after that, and each such change is told to every path. What the enemy does then: "Following a path" | proven | `fn_7100297cd8`; `fn_710027a24c`, NM `CNavMesh/CNavMesh_Misc_ovb0018.cpp`; `fn_71002b3828`, `src/game_s2/fn_71002b3828.cpp`; `fn_71002b3aa0`; `fn_710027da54`; `fn_71002ae7dc`, L02a |
| In a room without such tiles and items, nothing was found that tells the paths. The mesh does tell its listeners at +0x10 at the end; who they are wasn't found | unresolved | `fn_710027a314`, `src/lifted/lifted_027.cpp`; search for who registers there |

**What a room can do about the door links** follows from that row and hasn't been tried: ship a `.bmsnav` with at least
as many cells as the generated mesh gets, and generate in `InitScenario`, before a door has added a link. Then every
entry that a search reads is one that the file's reader set to "none", or a door's own.

## Types

| Type | What it is | Mark | Function, file |
|---|---|---|---|
| mesh, `navmesh::CNavMesh` (0x428) | cells +0x290, corners +0x2b8, links by name and cell +0x360, links of the items' stages +0x388, zones +0x3d8, search tree +0x400. It lies in the scenario at +0x3f8 | proven | `fn_71002747f8`, NM `CNavMesh/CNavMesh_Misc_ovb0018.cpp`; `fn_710119fe50`, `src/game/CScenario/CScenario_Construct_l19fe50.cpp` |
| cell (0x70) | a polygon: number +0x0, corners +0x8, sides +0x30, **open** +0x60, zone +0x68 | proven | `fn_71002af630`, L02a; `fn_71002b0880`, `src/game/UnkNavMeshCellLoad.cpp` |
| side (0x38) | from one corner to the next: number +0x0, the cell behind it +0x2 (0xffff: none), that cell's side +0x4 (0xff: none), length +0x8, direction along it +0xc | proven | `fn_71002afa48`, `src/game/UnkNavMeshCellLoad.cpp` |
| corner | x and y; no height | proven | `fn_710027a410`, NM `CNavMesh/`; `fn_71002b0880` |
| zone (0x208) | cells that open and close together: name +0x8, holds +0x18, cells +0xc8, links to other zones +0xf0, actors +0x124, kinds of item +0x1e8, tile group +0x1ec, tile +0x1ee | proven | `fn_71002b2f68`, NM `UnkNavMeshItem.cpp`; `fn_71002b3828` |
| item, `CNavMeshItemComponent` | a component of an actor, with stages; each stage has a list of zones | proven | `fn_71009bf928`, ITEM `b36.cpp`; `fn_71009c5d6c`, STAGE `Enter_l9c5d6c.cpp` |
| link | joins two cells, each end on a side or in the cell, with an action | proven | `fn_71002b63a0`, 376 `CanUseLink_l2b63a0.cpp` |
| link group, `navmesh::CDynamicSmartLinkGroup` | `vLinkResources` +0x60, `bGenerateInNavMesh` +0x88 | proven | `src/reflection/navmesh_CDynamicSmartLinkGroup.cpp` |
| link rules, `navmesh::CDynamicSmartLinkRules` | a list of `CFixedDynamicSmartLinkRule` | proven | `fn_710026ce78`, NM `CDynamicSmartLinkRules/CDynamicSmartLinkRules_Load_l26ce78.cpp` |
| generator (0x50) | polygons +0x10 | proven | `fn_71002894e8`, `src/lifted/lifted_028.cpp`; `fn_7100297cd8` |
| manager (0x62ec8) | one for the game, made when first asked for: the mesh in use +0x0, one search +0x8, the test between zones +0x5ddf8, per spawn point its forbidden sides and links +0x62e30 | proven | `fn_7100ebf278`, 2568 `UnkNavMeshManager.cpp` |
| path of a search, `navmesh::SNavMeshPath` | points with their cells and links | proven | `fn_7100281a24`, 356 `BuildPath_l281a24.cpp` |

## The files

| What | Mark | Function, file |
|---|---|---|
| `<scenario>.bmsnav` is read into the new scenario's empty mesh, when the load asks for navigation | proven | `fn_7100df0544`; `fn_71011a21ec`, `src/lifted/lifted_11a.cpp` |
| The reader gives no answer. The mesh goes to the manager in any case, so after such a load there is always a mesh, if perhaps one without cells | proven | `fn_71011a21ec` |
| A file that can't be opened leaves the mesh as it was: empty, without cells | proven | `fn_710027563c`, NM `CNavMesh.cpp` |
| The file, after 8 bytes that are skipped, in this order: corners; cells; the search tree, only if there are both; by name, lists of corners of navigable shapes; by name, forbidden sides as pairs of cell and side; by name, fixed links by cell (`sNavMeshSmartLinksGroup`); by spawn point and rules file, links made beforehand by cell; by item and stage, the links that the stage adds; zones, with their cells; the ways between zones | proven; what a list is for is read from its users | `fn_710027563c`; `fn_71002b3524`, 372 `Keys_ovb0246.cpp`; users: `fn_71010fab58`, 2702 `RequestPath_l0fab58.cpp`; `fn_71002a18ac`, 365 `Collect_l2a18ac.cpp`; `fn_7100ebf67c`; `fn_7100286798`; `fn_71009c5d6c` |
| **A mesh file can therefore bring its links**; whether a shipped one does is data. A generated mesh makes those by rules anew, but the search isn't given them, see "What is missing after a generation" | proven | `fn_710027563c`; `fn_7100ebf67c` |
| A cell in the file: a number of corners, the corners, a number of sides, and for each its number, the cell behind and that cell's side. Lengths and directions are worked out, and every cell starts open | proven | `fn_71002b0880` |
| `.bmslgroup` is a link group. Each `sLinkResource` with ".bmslink" in its path is loaded; the others are passed over | proven | `fn_7100265e24`, NM `CDynamicSmartLinkGroup/CDynamicSmartLinkGroup_Load_l265e24.cpp` |
| `.bmslink`: 8 bytes that are skipped, a byte, the kinds of cell that count (`Tunnel`, `Water`, `All`), a number, and for each rule its name, its class and its values. A rule of a class that the game doesn't know is passed over but its values aren't, so the rest is misread; a known class that isn't a rule writes through a null pointer | proven; what the byte does: unresolved | `fn_710026ce78`; `fn_710026d2e4`, `CDynamicSmartLinkRules_Kinds_ovb0137.cpp` beside it |

## Cells and sides

These rows read the finished mesh, so they hold for a file and for the generator alike.

| What | Mark | Function, file |
|---|---|---|
| **The cell under a point** is the first one found that contains it. If that one isn't open for the mover the answer is "none", even if another cell lies there too. There is no tolerance | proven | `fn_710027a41c`, NM `CNavMesh/fn_710027a41c.cpp`; `fn_710027a5f0`, `CNavMesh_PointInCell_l27a5f0.cpp` beside it |
| **Through a side** a mover gets if there is a cell behind it that is open for it. The cell it stands in isn't tested | proven | `fn_71002afcd8`, 367 `CanCrossEdge_l2afcd8.cpp` |
| **The opening** must be as long as the mover's whole size there. A level or upright side counts with the crossable sides in line with it; a slanted one with the room that two lines along it find. A mover with no size fits everywhere | proven | `fn_710027c7c4`, `src/lifted/lifted_027.cpp`; `fn_710027d34c`, NM `CNavMesh/CNavMesh_MeasureOpening_l27d34c.cpp` |
| **A zone's kind** is made as nothing or `Tunnel`, from a file and by the generator alike. It becomes `Water` too when the scenario starts, or in step 12 of a generation, if the mesh lists it under a stage that `CTriggerNavMeshItemComponent` made (`CreateTriggerStage`). The stage needn't be on | proven | `fn_71002b2f68`, NM `UnkNavMeshItem.cpp`; `fn_710027563c`; `fn_710029e710`; `fn_71002b3828`; `fn_71009c1130` and slot 7 of the trigger stage, `fn_71009c75b0`, both `src/lifted/lifted_09c.cpp`; `fn_71002b3ca4`, NM `UnkNavMeshItem_SetFlag_b66a2.cpp` |
| Nothing was found that takes `Water` away again | unresolved | search for users of `fn_71002b3ca4` and of zone +0x120 |
| The sides in line are found once, at the end of reading a file | proven | `fn_710027563c`; `fn_7100279fac` |
| On a **generated** mesh nothing was found that does this. If nothing else does, an opening made of several sides is measured one side at a time | unresolved | search for users of `fn_7100279fac`; `fn_71002afa48` clears them |

**What closes a cell or a side, and who gets through all the same.** The flags belong to the mover. For an enemy they
are the class's +0x160: 0, but 0xe is added for an E.M.M.I. (**proven**: `fn_7100413084`,
`src/game/CCharClassAIComponent/CCharClassAIComponent_Ctor_l413084.cpp`; `fn_710051eaa0`, `src/game/`
`CCharClassEmmyAIComponent/CCharClassEmmyAIComponent_Ctor_b55.cpp`). Another class that sets them wasn't found
(**unresolved**, search of the offset).

| Owner | Where | Set by | Gets through | Mark | Function, file |
|---|---|---|---|---|---|
| the mesh's border | side +0x2 is 0xffff, or +0x4 is 0xff | the file or the generator | nobody | proven | `fn_71002afcd8` |
| the cell's own flag | cell +0x60 is 0 | its zone, when the first hold comes and when the last one goes | flag 0x1: always. The others: the next rows | proven | `fn_71002af6fc`, 367 `IsRegionBlocked_l2af6fc.cpp`; `fn_71002b3aa0`, 372 `Keys_ovb0246.cpp` |
| an item's stage | a hold with the actor's name | going on and off | as the next rows | proven | `fn_71009c5d6c`; `fn_71009c6220`, STAGE `Leave_l9c6220.cpp` |
| a breakable tile | a hold named `BreakableTile` | there unless the tile is in state 2 (broken); set at the scenario's start, then at each change of the tile | 0x2: `POWERBEAM`, 0x4: `WEIGHT`, 0x8: `BOMB`; the other types: only 0x1. The flag goes by the zone's tile, so it opens the zone whatever else holds it closed | proven | `fn_71002b3828`; `fn_71002b44fc`, `src/lifted/lifted_02b.cpp`; `fn_71002af6fc` |
| a door | no hold of its own: its item's stage closes the cells | the door, see "What changes the mesh" | 0x10: if any door of the zone passes `fn_71008d0db4`. It refuses one with a shield left on either side, in state 3, with +0x240 at 0, or with +0x64c or +0x650 not at 0 | proven; the meaning of the numbers: unresolved | `fn_71002af6fc`; `fn_71008d0db4`, `src/lifted/lifted_08d.cpp` |
| a kind of item or tile that the class avoids | the zone's +0x1e8 and tile | `sForbiddenNavigateOver...` and `...Inside...LogicTypeFlags`, see below | nobody. It counts in open cells too | proven | `fn_71002b106c`, 368 `fn_71002b106c.cpp` |
| a forbidden side | a count per side, kept for one spawn point | stages, `CForbiddenEdgesLogicAction`, central units, E.M.M.I.s | everyone whose spawn point is another; **and, from cell to cell, most searches**, see "Finding a way" | proven | `fn_71002882d0`, `src/flag_id/fn_71002885e8.cpp`; `fn_71002847a4`, 356 `CanStep_l2847a4.cpp` |

**The two fields of kinds** take names joined by "|": `StaticItems`, `DynamicItems`, `DestructibleItems`,
`BreakableTilesPowerBeam` and the other tiles, `All` (`fn_710041545c`, `UnkStrIdKindSetters_b43.cpp` in
`src/game/CCharClassAIComponent/`). "Inside" is for the cell that is entered, "Over" for the one behind the side where
it is entered: along sides the cell that the side leads to, but **from cell to cell the one it comes from**. So "Over"
keeps no flier out of a cell; it keeps it from leaving one through a side. By default "Over" is empty and "Inside" is
`DynamicItems` (**default**, of the class description: `fn_7100408c20`,
`src/game/CCharClassAIComponent/fn_7100408c20.cpp`; the constructor `fn_7100413084` leaves it empty). Three oddities,
all **proven** by `fn_71002b106c` and `fn_71002b1270` (368 `MatchKind_l2b1270.cpp`): `StaticItems` in "Inside" avoids
the **dynamic** items, so static ones can only be avoided with "Over"; a tile name in "Over" only switches the test on,
and the tile is compared with the names in "Inside" (which names switch it on is a constant that isn't in the
repository: **unresolved**); and of several tile names, or `All`, only one is compared, the first in the order
`PowerBeam`, `Bomb`, `Missile`, `SuperMissile`, `PowerBomb`, `ScrewAttack`, `Weight`, `BabyHatchling`, `SpeedBooster`.

## The generator

The steps of `fn_7100297cd8` in order. Only `fn_7100118ef0` (step 3: when two outlines count as the same) is a draft.

| # | Step | Mark | Function, file (365) |
|---|---|---|---|
| 1 | empty the mesh, call the script | proven | `fn_7100297cd8` |
| 2 | **Outlines** of the level collider in use, if its shape is a polygon collection; else there are none. Its kinds and its switch aren't looked at. Corners are snapped to a grid, and one within 1.0 of the last is dropped; an edge toward +x or +y with an end inside the `wpNavigableShape` of a spawn point for an E.M.M.I. or a Chozo Robot Soldier gets a corner at every multiple of 100 (the class's byte +0x3a1; no other class was found that sets it). An open outline is joined to others that start within 1.0 of its end; **if they don't close it, the loop never ends**, also for a single one whose own ends meet. **First cut:** from each corner the generator looks straight away from its two edges, into the space. If an outline that faces it is within 80 units, the space is cut there | proven; the grid's step: unresolved, its value isn't in the repository | `fn_710028ad84`, `AddDiagonals_l28ad84.cpp`; `fn_710028f954`, `AddItemOutlines_l2919d4.cpp`; `fn_71002896f0`; `fn_7100289fdc`, `SnapOutline_l289fdc.cpp`; `fn_710028a764`, `TouchesTarget_l28a764.cpp`; `fn_710028f780`, `BuildEntry_l28f780.cpp`; the classes: `fn_710051eaa0`; `fn_710046e130`, `src/game/CCharClassChozoRobotSoldierAIComponent/` |
| 3 | **Tiles and items** cut up the space, see "Which tiles and items cut the space". Where their outlines overlap they are split into parts at the crossings, on the grid. What lies wholly in the open space is cut out of it and becomes a part of its own, so its outline is a border between cells | which are taken, their outlines, the splitting and the putting together: proven. Parts are followed end to start, taking the sharpest left turn, until the first corner is reached; a chain that doesn't close is dropped. A polygon equal to an outline of the space is left out; when two count as equal: unresolved (draft `fn_7100118ef0`) | `fn_7100294e9c`, `MergeItems_l294e9c.cpp`; `fn_7100293e30`, `ChainPolygons_l293e30.cpp`; `fn_71002919d4`, `AddItemOutlines_l2919d4.cpp`; `fn_7100293148`, `SplitOutlines_l293148.cpp`; `fn_71002a7dcc`, `CutSegment_l2a7dcc.cpp`; `fn_71002943b0`, `JoinInside_l2943b0.cpp` |
| 4 | the space is split into regions, an outline with what lies inside it, and the regions are cut, again and again until a pass gives no new corner, then once more. **A cut goes from a corner straight left, right, up or down, each way that points into the open space there**, up to 30000 units far, to the first outline of the region. Cuts that cross split each other | proven | `fn_7100295d28`, `SplitRegions_l295d28.cpp`; `fn_710029668c`, `JoinPoints_l29668c.cpp`; `fn_7100291390`, `MergeChanges_l291390.cpp`; `fn_710028f954`; `fn_7100290b20`, `LinkEdges_l290b20.cpp`; `fn_710028b724`, `CastDiagonals_l28b724.cpp`; `fn_710028ce1c` |
| 5 | each region is cut once into parts that should be convex. If one isn't, the generation gives up. No part is too small: the limit is given as -1 | proven | `fn_7100297250`, `Containers_ovb0229.cpp`; `fn_7100298590`, `CutOutlines_l298590.cpp` |
| 6 | **neighbours:** two parts are joined where a side of each has both ends within 1.0 of the other's. A long side against two short ones doesn't join. First inside each region, and after step 7 once more over all parts | proven | `fn_7100298968`, `src/game/UnkTU365/fn_7100298968.cpp` |
| 7 | parts **of one region** that share a side become one, the longest side first, while the result stays convex | proven | `fn_7100298e08`, `JoinPolygons_l298e08.cpp` |
| 8 | **cells:** one for each part, one side for each edge. No size of a mover is used in any step, so one mesh serves all enemies | proven | `fn_710029958c`, `FillMesh_l29958c.cpp` |
| 9 | **zones:** a zone grows from a cell over the cells joined to it. It stops where the group changes (a tile's cells, the cells of an item's stages, or neither) and where the test for `Tunnel` changes. So a tile or a stage whose cells don't touch, or are partly tunnel, gets several zones, and all of them open and close with it. Zones without a group are named `Zone_000` and so on. Zones side by side are linked. The test for `Tunnel`: the space through the cell's centre is under 105 units, level or upright, or under about 146 on a diagonal between two slanted sides; or the cell is 100 by 100 (5 either way) and, at each of its open sides, both corners are blocked | proven. A tile's group: the cells with every corner in its box, joined to the one at its centre. A stage's: the cells with every corner in one of its colliders, moved as the stage is; its side isn't looked at. A box is 0.4 of a grid step larger each way, and a corner may be 7.07 outside a polygon. A cell of two or more is a group of its own, and closes with each of its stages | `fn_710029e710`, `BuildZones_l29e710.cpp`; `fn_710029ccec`, `CollectRegions_l29ccec.cpp`; `fn_710029be90`, `GrowArea_l29be90.cpp`; `fn_71002b00b4`, 367 `IsBallSized_l2b00b4.cpp` |
| 10 | **named sides:** those with an end in a shape, under the shape's name. An end outside doesn't count, however near. The shapes are those of central units, of a trigger's `CForbiddenEdgesLogicAction` (`wpLogicShape`), and any with `bWantsToGenerateNavMeshEdges` (false, **default**). Only a polygon collection counts; any other shape gives an empty list under its name | proven | `fn_71002a18ac`, `Collect_l2a18ac.cpp`; `fn_71002a1bbc`, `KeyList_l2a1bbc.cpp`; `fn_7100116de0`, `src/game/UnkTU108/UnkTU108_Contains_l116de0.cpp` |
| 11 | the names of the spawn points that will have links, see "Links" | proven | `fn_710029b5dc`, `ListLinkRules_l29b5dc.cpp` |
| 12 | tiles and items are looked up, the manager gets the mesh, central units forbid their sides again | proven | `fn_710027a24c`, NM `CNavMesh/CNavMesh_Misc_ovb0018.cpp`; `fn_7100ebf67c`; `fn_7100771064`, 1176 `Reapply_l771064.cpp` |
| 13 | **corners of navigable shapes:** those in, or within 1.0 of, the `wpNavigableShape` of a spawn point, polygon collections only | proven | `fn_7100299ec4`, `SpawnVertexLists_l299ec4.cpp` |
| 14 | **links by rules**, for the whole mesh, then once more for each stage of each item but `_default`, in the cells that are reached from the actor's own cell, side by side, open or not, over cells with a corner within 1000 units each way of the actor. If the actor stands in no cell, in the whole mesh. A stage keeps only links that the mesh hasn't already | proven | `fn_710029a3c0`; `fn_71002a0d14`, `BuildSmartLinks_l2a0d14.cpp`; `fn_710027a92c`, NM `CNavMesh/CNavMesh_CellsInBox_l27a92c.cpp` |

### Which tiles and items cut the space

In step 3, all **proven** by `fn_71002919d4` (365 `AddItemOutlines_l2919d4.cpp`) and the functions named:

| What | How | Function, file |
|---|---|---|
| tiles | every tile of the groups whose actors are in the `LogicEntityGroup` of any sub-area, in any setup. An actor with a pickable item stands for the group of the tile that it is in. The tile's state isn't looked at: **broken tiles count too** | `fn_7100292e20`, 365 `Collect_l292e20.cpp` |
| a tile's outline | its box of 100 by 100, with the corners snapped to the grid | `fn_7100ca2ec4`, `src/game/CBreakableTileGroup/CBreakableTileGroup_Tiles_ovb0024.cpp` |
| items | every item of the scenario, since they join the list when their actors are made. **Disabled actors and those of other rooms count too** | `fn_71009bfae8`, ITEM `Init_l9bfae8.cpp` |
| stages | **all of them, on or not**, `_default` too. Left out: one without colliders, and one with a side (`SetStageSide`) that isn't the actor's: `Left` while it faces right, `Right` while it faces left | `CNavMeshItemComponent_InvokeSetStageSide`, ITEM `Containers_ovb0100.cpp` |
| colliders | only a box (`AABOX2D`) or a polygon collection with **exactly one** polygon. A name that the actor doesn't have, a collider without width or height, and any other shape are passed over without a word. Whether the collider is on isn't looked at | `fn_71009c5bdc`, NM `UnkNavMeshStageCollider_A6_b68.cpp` |
| an item's outline | the box, or the polygon's points moved to the collider's place. **A polygon isn't turned or scaled** with its collider. The corners are snapped to the grid, and nothing is made larger to fit a mover | `fn_71002919d4` |
| moved by | the stage's offset: 0; for a logic path the way from its first point to its last. A trigger's top is 25 higher if its actor has a liquid pool. For the animation kind, the way that its animation has moved the actor, turned with the actor: while it plays, up to a value that it holds under the key 0xf4061ff25a2163d6 (the key's name isn't known), otherwise over its whole length; 0 without an animation | `fn_71009bd560`; `fn_71009c76d0`, `src/lifted/lifted_09c.cpp`; `fn_71009b8910`, `src/game/CAnimationNavMeshItemStage/CAnimationNavMeshItemStage_EndPoint_l9b8910.cpp` |
| which way round | the points of a stage's polygon are taken backwards, those of a trigger's own as they are, and which way they run isn't tested | `fn_71009c5c5c`, `src/lifted/lifted_09c.cpp` |

## What changes the mesh while playing

No code was found that changes the shape of a finished mesh: cells open and close, sides are forbidden, links come and
go (**unresolved**: search of the functions on this page).

**Items.** An actor with a `CNavMeshItemComponent` or one of its three kinds has named stages:

| What | Mark | Function, file |
|---|---|---|
| Every item has the stage `_default`. It is on from the item's start to its stop, beside the current stage. `AddDefaultCollider` gives it colliders | proven | `fn_71009bf928`; `fn_71009c1180`; `fn_71009c28b8`, `src/game/CNavMeshItemComponent/fn_71009c2d74.cpp` |
| Scripts make more with `CreateStage(name)`, on the three other kinds `CreateAnimationStage`, `CreateLogicPathStage` and `CreateTriggerStage`, and add colliders with `AddStageCollider(stage, collider)`. A stage has room for 12 colliders, and nothing tests it: a 13th is written past its end. The mesh knows a stage by the actor's name and its number, so **the order and the number of stages must stay the same** as when the mesh was made | proven | `CNavMeshItemStage_AppendIdEntry`, `src/game/CNavMeshItemStage/CNavMeshItemStage_Ids_ovb0090.cpp`; `fn_71002b3828`; `fn_71009c1130`, `src/lifted/lifted_09c.cpp` |
| **Going on:** its zones are held closed under the actor's name; its links are added, if the mesh knows as many stages as the item has; and, but for `_default`, each way into its cells from a neighbour is forbidden for the spawn points in `tForbiddenEdgesSpawnPoints`. Before the item has started nothing happens. Going off undoes the same. **The hold is one per name, not counted:** a zone that lies in `_default` and in another stage of the same actor opens when that stage goes off | proven | `fn_71009c5d6c`; `fn_71009c6220`; `fn_710002fd10`, `src/game/UnkTU39/UnkTU39_GuiKeys_ovb0250.cpp` |
| **A change of stage**, in order: the new stage counts as current, the old one goes off, the new one goes on, the entry for the map is stored again. Before the item has started the stage is only noted, and goes on at the start | proven | `fn_71009bfda8`, `src/game/CNavMeshItemComponent/fn_71009bfda8.cpp`; `fn_71009c1180` |
| **At the start** the stage is the one stored by `OverrideInitialStage`, else `sInitialStage` ("", default), else none beside `_default`; nothing, if a stage is current already | proven | `fn_71009bfae8`, ITEM `Init_l9bfae8.cpp` |
| `ChangeStage` and `SetStage` do the same: a name that is on already changes nothing. **An unknown one switches the old stage off and nothing on**, so its cells open. `_default` changes nothing: the old stage stays on. They aren't kept over a load; **`OverrideInitialStage` is, but changes nothing now** | proven | `fn_71009bfda8`; `fn_71009c2c2c`, ITEM `Containers_ovb0100.cpp`; `fn_71009c2d74`, `fn_71009c2d74.cpp` beside it; `fn_71009c0fc8`, ITEM `b49.cpp` |
| **The blackboard** keeps `InitialStage` with the actor's name. It also keeps `NAVMESH_OCCLUDERS`, the colliders of the current stage and of `_default` (nothing without a current stage, while +0x1b8 is off, or for doors and door shields); the readers found are the minimap and the map's menu, so this is for the map | proven; that nothing else reads it: unresolved, by search | `fn_71009bffdc`, ITEM `StoreNavState_l9bffdc.cpp`; `fn_7100ea40b4`, 2566 `DrawOccluders_lea40b4.cpp` |
| **Animation** kind: changes no stage by itself; it stores the colliders for the map again on every update while its animation plays, and once when it has finished | proven | `fn_71009b7ba8`, `src/game/CAnimationNavMeshItemComponent/CAnimationNavMeshItemComponent_Item_ovb0110.cpp`; `fn_71009b7b84`, `src/lifted/lifted_09b.cpp` |
| **Logic path** kind: a stage's colliders are moved by the way from the path's first point to its last. The map uses that offset, and so does the generator, when it cuts up the space and when it picks the cells that the stage closes | proven | `fn_71009bd560`, `src/game/CLogicPathNavMeshItemStage/`; `fn_71009bffdc`; `fn_7100ea40b4`; `fn_71002919d4`; `fn_710029ccec` |
| **Trigger** kind: a stage starts with one entry with an empty name, which stands for the collider of the actor's own trigger component. Its zones count as `Water`, see "Cells and sides" | proven | `fn_71009c734c`, 1485 `AddEmptyEntry_l9c734c.cpp`; `fn_71009c742c`, `src/lifted/lifted_09c.cpp` |
| `CChangeStageNavMeshItemComponent` sits beside an item, and sets `sStage` if the setup in force lists its actor, else `sRemovedStage`; an empty name changes nothing. After each change of a setup and on `RefreshNavMeshState` | proven | `fn_71009b9ee8`, `src/lifted/lifted_09b.cpp`; `fn_71009b9f6c`, `src/game/CChangeStageNavMeshItemComponent/` |

**The game's objects change the stage of their own item by name** (steam jet and water pool: of the actors they link
to), so an item on one needs stages with these names; an unknown name leaves it without one, and its cells open.
**Proven**, with the name as a string or as its hash. The list isn't complete: a few use names whose text wasn't found.

| Object | Stages | Function, file |
|---|---|---|
| door; quarantine door | `opened`, `closed`; `opened` | `fn_71008d1944`, 1376 `SetStayOpened_l8d1944.cpp`; `fn_71007df384` |
| door shield; power bomb block | `destroyed` | `fn_71008de5a8`, `src/game/CDoorShieldLifeComponent/`; `fn_71008e3a28`, `src/game/CPowerBombBlockLifeComponent/` |
| sensor door | `opened`, `closed` | `fn_71007b877c`, `fn_71007b8adc`, `src/game/CSensorDoorComponent/` |
| action switcher; beam box; pullable grapple point; steam jet | `initial`, `finished` | `fn_7100875ed0`, `src/game/CActionSwitcherComponent/`; `fn_71008a6730`, `src/game/CBeamBoxComponent/`; `fn_710082cf08`, `src/game/CPullableGrapplePointComponent/`; `fn_710089aa8c` and `fn_7100899cb8`, `src/game/CCharClassSteamJetComponent/` |
| multiple lock-on block; platform driven by weight | `finished` | `fn_71008831d8`, `src/game/CMultiLockOnBlockComponent/`; `fn_7100953638`, `src/game/CWeightActivableMovablePlatformComponent/` |
| demolition block | `finished`; and `initial` on the items of the objects that it switches on, `finished` on those it switches off, if they have that stage | `fn_71007b0948`, `src/game/CDemolitionBlockComponent/` |
| liquid pool | `solid`, `liquid` | `fn_7100902624`, `src/game/CCharClassLiquidPoolComponent/` |
| water pool, only if the item has the stage | `move`, `move2`, `move3` and so on | `fn_7100909538`, `src/game/CCharClassWaterPoolComponent/` |
| prop switched by weight | `closed`, `opened` | `fn_7100ac9d40`, `fn_7100aca09c` |
| rotating platform; magnet sliding block | `finished` | `fn_71009d8bcc`; `fn_710092073c` |
| tunnel trap | `finished`, `initial` | `fn_7100a43a34`, `fn_7100a44074` |
| what has the life component of a demolition block or an item; hyper beam block | `destroyed` | `fn_71008c7e54`, `fn_71008e1cbc`; `fn_71008df930` |
| mushroom platform | `hold`, `retract` | `fn_710088b1f0`, `fn_710088bbbc` |
| water platform, deeper than 0, 100 and 200 units | `2m`, `3m`, `4m` | `fn_7100aa5e84`, `src/game/CWaterPlatformUsableComponent/` |

**Forbidden sides:**

| What | Mark | Function, file |
|---|---|---|
| A table belongs to one **spawn point**, by its name, and has a count for each side: forbidding adds one (up to 255), allowing takes one, and above 0 the side is forbidden. Only enemies from that spawn point heed it | proven | `fn_7100288634`, 364 `Acquire_l288634.cpp`; `fn_7100288320`, 364 `Release_l288320.cpp`; `fn_7100286798`, `src/game_lo/fn_7100286798.cpp` |
| A table is made for the spawn points in an item's `tForbiddenEdgesSpawnPoints`, and for a central unit's `wpEmmySpawnPoint`; no other maker was found. The mesh must have a list of links for that spawn point | proven; "no other": unresolved, by search | `fn_7100ec1278`; `fn_71009c1180`; `fn_7100771064` |
| **A central unit forbids every side of the mesh** for its `wpEmmySpawnPoint`, then allows those of `wpEmmyZoneShape`, if the mesh has a list of sides under that name; then it forbids those of `tEmmyForbiddenShapes`. A unit whose `eMode` is `Shipyard` does none of it and makes no table | proven | `fn_7100771064`; `fn_7100288950`, NM `CNavMeshGenerator/CNavMeshGenerator_Reapply.cpp` |
| `CForbiddenEdgesLogicAction` forbids or allows (`eState`) the sides of `wpLogicShape` for `wpSpawnPoint`. It **does nothing, without a word,** if that spawn point has no table, which it doesn't make, or the mesh has no sides under the shape's name | proven | `fn_7100a4f1f0`, `src/game/CForbiddenEdgesLogicAction/CForbiddenEdgesLogicAction_Apply_la4f1f0.cpp` |
| Its `eNavMeshGroup` (`DEFAULT`, `EMMY`, `EMMY_PROTO`, `EMMY_CAVE`, `EMMY_MAGMA`): the action doesn't read it, and no code that does was found | the action: proven; the rest: unresolved | `fn_7100a4f1f0`; search for the enum and the field |
| `wpNavigableShape` limits where the spawn point's links start and what its enemies' search along sides may use, **but for an E.M.M.I.'s**. Without it there are no links made beforehand | proven | `fn_71002a0d14`; `fn_71002847a4`, 356 `CanStep_l2847a4.cpp`; `fn_71010fb288`, 2702 `Lookup_l0fb288.cpp`; `fn_710051eaa0` |
| An E.M.M.I. adds and takes away forbidden sides of its own while it stands in one shape and Samus in the other (an empty one isn't asked), links of its own while it stands in a shape, and sides that only cost more | proven | `fn_710054d16c`, 811 `Update_l54d16c.cpp` |

## Links

A link joins two places that no side joins, such as the two ends of a jump. The search takes them from four sources:

| Source | When it counts | Mark | Function, file |
|---|---|---|---|
| a table of the mesh with the name in the class's `sNavMeshSmartLinksGroup` | always; it comes with the file | proven | `fn_710027563c`; `fn_7100283204`, 356 `Expand_l283204.cpp`; `fn_7100286798` |
| links that a door makes between the corners of its two sides, for classes with `OneWayDoor` or `All` in `sNavMeshGlobalSmartLinkTypes`; each direction only if the door's mask for it isn't 0 (+0x648 leftwards, +0x644 rightwards) | while the door's stage is `closed` and it passes `fn_71008d0db4`, see "Cells and sides". It is set each time the door sets its stage. New links are off until then, also after a generation, which makes them anew | proven | `fn_71008d8a8c`, 1376 `BuildNavLinks_l8d8a8c.cpp`; `fn_71008d1944`, 1376 `SetStayOpened_l8d1944.cpp`; `fn_71002b5708`, `src/lifted/lifted_02b.cpp` |
| **made beforehand** by rules, kept in the mesh for a spawn point | only if the group's `bGenerateInNavMesh` is true. The generator makes them either way | proven | `fn_71002842e4`, 356 `OpenLinks_l2842e4.cpp` |
| **worked out by the same rules during the search**, and not kept | only if it is false, which is the default | proven | `fn_71002842e4`; `fn_7100267254`, `src/navmesh/CDynamicSmartLinkGroup_RulesCtor_b58.cpp` |

The class names its group in `sDynamicSmartLinkRulesFile`; `sDynamicNavigationRulesFile` serves the walk instead. Both
are empty by default (**proven**: `fn_7100286798`; `fn_7100413084`). **For a generated mesh `bGenerateInNavMesh` should
therefore be false:** then nothing that the generation leaves out is needed for these links.

| Rules | Mark | Function, file |
|---|---|---|
| A rule describes runs of sides by direction, length and kind (solid, open, a hole and so on), where the link starts and ends on them, and the action that carries the enemy over | proven | `fn_710026ebe8`, NM `CFixedDynamicSmartLinkRule/CFixedDynamicSmartLinkRule_Values_ovb0112.cpp`; `fn_71002707c0`, `..._WalkSides_l2707c0.cpp` beside it |
| It gives a link only if **the enemy has the action** (during a search this is tested first), the cell's kind (tunnel, water) fits, the start side isn't forbidden, faces the right way and is in a cell whose own flag is open, whatever the mover may pass, the runs of sides fit, neither the start side nor a side that the rule records is of a kind that is avoided, and the end isn't forbidden | proven | `fn_710026f690`, the same file; `fn_710026f790`, `..._Connect_l26f790.cpp`; `fn_71002842e4` |
| Joins a side to a side, a side to a cell, or a cell to a side | proven | `fn_710026f790` |
| **"Both ways" means mirrored left to right.** The way back needs a rule of its own | proven | `fn_710026f690` |
| Made beforehand only for a spawn point with a `wpNavigableShape`, with the rules of the class it makes, under the spawn point's name. Of several `.bmslink` in the group the generator uses only the first; the search uses all | proven | `fn_71002a0d14`; `fn_71002842e4` |

## Finding a way

The whole search runs in one call: `fn_71002811b4` (356 `Query_ovb0202.cpp`). In order:

| Step | What happens | Mark | Function, file |
|---|---|---|---|
| the two points | the start's cell must be open for everyone, the goal's for the mover; a start that is given as a side needs a cell that is open for the mover only. Neither is moved to a near cell. A mover along sides (`sNavMeshNavigationModes` with `Edge`) goes to sides instead: those that the caller gives, else those of its AI (two classes have any: `CChozoRobotSoldierAIComponent` and `CYamplotXAIComponent`), else those of the goal's cell, else, if the goal lies in a cell, the nearest that is found up to 1000 units down, 400 up and 700 to each side, else the nearest within 1000 each way; with a nearest side the others of its cell count too | proven | `fn_7100286c8c`; `fn_7100473ea8`, `src/game/CChozoRobotSoldierAIComponent/`; `fn_71006f0bc0`, `src/game/CYamplotXAIComponent/` |
| the first test | zones only: is there a chain of zones that the mover gets through. It looks 512 times at most, and a zone that is closed for the mover counts again from each neighbour; more is "no way". A cell without a zone is never reached | proven | `fn_7100282e88`, 356 `AskReachable_l282e88.cpp`; `fn_7100ec1644`, 2568 `Nav_ovb0241.cpp`; `fn_71002b497c`, `src/game/UnkUnit373/UnkTextParser_b47.cpp` |
| the open list | the node with the least cost so far plus straight distance to the goal is next. A cell leads to its links and to each cell behind a side that is open and wide enough; a side leads to its links and the next side each way round. From cell to cell the **start's** own cell offers no links by rules | proven | `fn_71002814e8`, 356 `Step_l2814e8.cpp`; `fn_7100281838`, 356 `PopOpen_l281838.cpp` |
| a step's cost | from cell to cell the straight distance between the points where it crosses; along sides the length of the side; onto a link, along sides the way to it and its length, from cell to cell the straight line to its far end. A link with an action adds its extra cost (50, default) on the step after it, along sides only, and not if that is a link again. If the caller lets it, the AI changes a cost: for every AI a first step against the way it faces costs `fTurnWeightPenalization` more (400, default), and so do sides that a list of its own makes dearer. An E.M.M.I. and the Chozo Robot Soldier add rules of their own | proven | `fn_7100284cac`, 356 `StepCost_l284cac.cpp`; `fn_710110f4f4`, 2702 `Ai_ovb0264.cpp`; `fn_710110f6d8`, `src/lifted/lifted_110.cpp`; `fn_71005571e0`, 811; `fn_7100474048`, `src/game/CChozoRobotSoldierAIComponent/` |
| what refuses a step | in order: a forbidden link; a link that its rule marks as only for reaching the goal (+0x4c), if none of its sides is a side of the goal (**if one is, the goal is reached and nothing below is tested**); a kind that is avoided; along sides, a forbidden side or one out of the navigable shape; another kind of cell (`sNavMeshEnvironmentTypes`: `Tunnel`, `Water`), but for links; a closed cell; one that is done; the AI, if the caller lets it; along sides, a slope that is too steep | proven | `fn_71002847a4` |
| **forbidden sides from cell to cell** | the search doesn't test them; the AI's own test does. Going to the target passes that test to the search, and so does a path of the Chozo Robot Soldier's own; going to a point, to the last known place, an enemy that follows a search, swarms and missiles don't. So **in those searches, of what an item's stage does, only its closed cells keep a flier out**. An E.M.M.I.'s own test leaves forbidden sides out in one state (its class's +0x48a). Any link that ends on a side is refused if that side is forbidden. Beyond that, a link made beforehand is refused if one of its listed end sides is forbidden, and one worked out during the search is tested by its rule; a fixed link has no such list | proven | `fn_71002847a4`; `fn_710110f3cc`, 2702 `SideCheck_l10f3cc.cpp`; `fn_7101103080`, `src/game/CAIComponent.cpp`; `fn_71003809ec` and `fn_710037ff70`, `src/game/behaviortree/CGoToPointAction/`; `fn_71002b63a0` |
| the limit | 1200 nodes; more is "no way" | proven | `fn_710028340c`, NM `UnkNavMeshQueryState.cpp`; `fn_71002814e8` |
| the path | the openings from goal to start are drawn in by the size and pulled taut, so from cell to cell every turn is at the end of an opening or of a link; along sides the turns are corners. There is room for 250 points, and nothing tests it; whether a real room gets there: unresolved | proven | `fn_7100281a24`; `fn_71002853a4`, 356 `Crossing_l2853a4.cpp`; `fn_7100285a58`, 356 `PullTaut_l285a58.cpp` |

**The mover's size** is a whole width and height: those of its movement collider plus `vNavMeshAStarExtraSize` (0, 0,
default). An AI without such a collider gets 0 by 0, so it fits everywhere; 100 by 100 is only for a query that nobody
gives a size (**proven**: `fn_7100286a0c`, `src/game/UnkUnit357/UnkUnit357Size.cpp`;
`fn_710110f254`, 2702 `Misc_ovb0143.cpp`). It counts in these places, all **proven**:

| Where | Which size | Function |
|---|---|---|
| from cell to cell | whole **width** against a side steeper than 45 degrees, whole **height** against a flatter one. That is the other way round from what one expects, so make openings at least as large as the greater of the two | `fn_71002814e8` |
| out of the start's cell | not at all, only that the side is open | `fn_7100283970`, 356 `Start_l283970.cpp` |
| to the next side | whole height to go through a gap; a gap that has only room for the width ends that way | `fn_710027c460`, NM `CNavMesh.cpp` |
| a link's ends, but not one worked out during the search | half the width is given and doubled: a link is **refused** if the mover fits through the side at either end. An end inside a cell, or on a side that can't be crossed, never refuses | `fn_71002b63a0` |
| drawing the openings in | half, off the ends that are corners | `fn_71002853a4` |

**Results** (`fn_7100281290`, 356 `Start_l281290.cpp`; `fn_71002814e8`; `fn_71002811b4`), all **proven**. The numbers
stay in the search: a caller gets only yes or no.

| Result | When | The caller gets |
|---|---|---|
| 3, found | the goal is reached, or the start is there already | yes, with a path; from the start itself, two points |
| 4, no way | the first test fails, the goal's cell or a start's cell that was given is closed, or the list is empty or full | no |
| 4, but **the start is a point in no open cell** | as above; movers along sides start from a side, unless they have no walk, and but for the target's last known place, which every mover asks for from a point. In a mesh without cells every start is one | **yes**, with a straight line from start to goal; what lies between isn't tested |
| 5, no mesh | the manager has none | no |
| 6, no start | none was given, or a side without a cell | no |

| Who asks | On no | Mark | Function, file |
|---|---|---|---|
| go to a point; go to the target's last known place | sends no request. To a point it doesn't even ask when the mover moves neither along sides nor from cell to cell | proven | `fn_710037ff70`, `src/game/behaviortree/CGoToPointAction/`; `fn_710038eae4`, `src/game/behaviortree/CMoveToTargetLastKnownPositionAction/` |
| go to the target | the action fails, unless the AI's own search to the target found a way before. That one runs in the AI's update, only with `bUpdatePathToTarget` (false, default) and while the AI's flag +0x121e is on; `CCharClassCrazyTrack` and a test of the class's own (found for the Chozo Robot Soldier) can also stop it, and then the answer is no. With a yes the action starts and takes over that path. Only with the action's own `bUpdatePath` (false, default) does it search once more, and then it doesn't look at the answer | proven | `fn_71003817f0`, `src/game/behaviortree/CGoToTargetAction/`; `fn_71011000e0`, `src/lifted/lifted_110.cpp` |
| an enemy that follows a search while it moves | tries once more if its AI asks for that, then tells whoever wants to know | proven | `fn_7100706b10`, 1130 `FindPath_l706b10.cpp` |
| swarms | no way; without a search if either point is in no open cell, or both are on the wrong side of the water and the caller doesn't allow either side | proven | `fn_710073cbe4`, `src/game/CFlockingSwarmControllerComponent/` |
| a lock-on missile | flies to a point ahead of it, then straight at its target | proven | `fn_7100ab81bc`, `src/game/CCharClassLockOnMissileMovement/` |
| an E.M.M.I. | see [`emmi.md`](emmi.md) | | |

What a spawn asks of the mesh is in [`spawning.md`](spawning.md), and a player in no cell in [`rooms.md`](rooms.md).

## Walking along the sides

An enemy that stays on a surface gets its walk when it is reset, and moves on that. The functions are
`fn_71010fab58` (2702 `RequestPath_l0fab58.cpp`: asks for it), `fn_71010fb43c` (2702 `FindPath_l0fb43c.cpp`: finds the
side and joins both ways) and `fn_7100ebff90` (2568 `WalkSides_lebff90.cpp`: goes one way).

| Step | What | Mark | Function |
|---|---|---|---|
| who gets one | at its reset, an enemy whose movement has `bInPathMode` (false, default) and that has an AI. The AI can change the answer; the one class found to do so, `CChozoCommanderAIComponent`, only turns it off. The others are told to move freely | proven, the search for classes aside | `fn_71010c8694`, `src/game/CEnemyMovement/CEnemyMovement_Reset_l0c8694.cpp`; `fn_7100453ddc`, `src/lifted/lifted_045.cpp` |
| **who asks later** | nothing after the reset looks at `bInPathMode`: whoever sets the AI's flag +0x16e4 gets a walk asked for at the next update. It is set by a reset of a `STICKY` enemy; when a `GROUND` one enters the animation state `Walking`, `WalkingWall`, `WalkingCeil` or `Side`; when one lands; when a cell changes; and while a walk is missing or put off. Whether the AI's own reset, which clears the flag, can come after that of the movement: unresolved. `CSabotoruAIComponent`, `CAutsniperAIComponent`, `CGooplotAIComponent` and `CYamplotXAIComponent` ask by themselves | proven; that nothing else asks: unresolved, search for +0x16e4 and the slot +0x3d8 | `fn_71010cc3d8`, `src/game/CEnemyMovement/CEnemyMovement_Fall_l0cc3d8.cpp`; `fn_71011061bc`, `src/lifted/lifted_110.cpp`; `fn_7100955918`, `src/lifted/lifted_095.cpp`; `fn_7100955450`, 1436 `Ids_ovb0256.cpp`; `fn_71010fe740`, 2702 `ResetAI_l0fe740.cpp`; `fn_7100679410`; `fn_71003db2b8`; `fn_710059b324`; `fn_71006f0cc4` |
| the first side | the first that stops a line from the enemy along its **own** down, 10 longer than from its position to the bottom of its shape. **The position must lie in a cell that is open for it, else no side is found.** An opening narrower than the enemy stops the line too. If there is none, a circle as wide as the enemy is moved from its position the same way, half its width further; if it meets a collider, "down" is turned towards that point, if not, and the next line finds a side, the enemy counts as in the air (one with width 0 skips the circle). Either way the line is then tried again, 5000 long | proven | `fn_71010fb43c`; `fn_7100ebfa7c`, 2568 `UnkNavMeshManager.cpp` |
| the walk | forwards from that side, and backwards too unless forwards came all the way round. There is no limit of length | proven | `fn_71010fb43c`; `fn_71010fab58` |
| no side, no cells, or no mesh | the old walk is gone, and a new one is asked for again at each update of the AI. So an enemy in a room whose mesh is made later gets its walk then | proven | `fn_71010fab58`; `fn_7101103aa8`, 2702 `Update_l103aa8.cpp` |
| put off | asked for again at each update too, but the **old walk stays** until then, while one of three things holds: the AI's flag +0x16e5, one class of animation track (`fn_7100d0b278`), or that it is taking a link while `fn_71009745f0` says yes | proven | `fn_71010fab58` |
| a cell opens or closes | the walk is made again at the next update, if the cell holds one of its sides or lies behind one, unless the class refuses (`CShakernautAIComponent` always, `CAutsharpAIComponent` and `CInfesterBallAIComponent` for the cell behind the side they are on). A cell that it only steps through doesn't count. Only while the enemy's AI is active, and only if there was a mesh when it became active: what changes otherwise is missed | proven | `fn_71010f97ec`, 2702 `fn_71010f97ec.cpp`; `fn_71010f9a58`, 2702 `Disable_l0f9a58.cpp`; `fn_7101115f48`, `src/lifted/lifted_111.cpp`; `fn_710027da54`, NM `CNavMesh/fn_710027da54.cpp` |
| placed or landed | after the enemy was placed somewhere, a walk that it has is dropped and made again at once; if it flies or falls it is only dropped. When it lands, one is asked for at the next update | proven | `fn_71010fa940`, 2702 `ResetPath_l0fa940.cpp`; `fn_71010cc3d8`; `fn_71011061bc` |
| a generation | the cells it closes are told by their **new** numbers, and the walk holds the **old** ones. So the walk is made again only if a number happens to match. **Else the enemy keeps its old walk** until one of the cases above comes: it is placed, lands or is reset, a cell with a matching number changes later, or a `GROUND` one enters one of the four animation states | proven; that nothing else makes it again: unresolved, as above | `fn_71010f97ec`; `fn_7101115f48`; `fn_71002b3aa0` |

**What ends it**, in the order in which each side is tested, all **proven** by `fn_7100ebff90`:

| End | The walk stops when | Setting |
|---|---|---|
| 13 | there is no next side: an opening has room for its height but the way round leads back into a cell that it just stepped through, or the opening has room for its width only. An opening with room for neither is walked past, as a wall | `vNavigablePathCharacterSize` |
| 14 | a test of its own says so; found for `CAutsharpAIComponent` and `CInfesterBallAIComponent` | |
| 1 | the side is too steep: its slope is measured once more for each side, but for `STICKY` always against the up that the enemy had **when it asked** | `fMinYNormalInPath` |
| 8 | the side could be crossed to the next cell, and that isn't wanted | `bNavigablePathCanStitchEdges` |
| 3 | the cell's kind (tunnel, water) isn't that of the first cell, of those that count | `sNavMeshEnvironmentTypes` |
| 9 to 12 | the cell, or the one behind the side, holds an item that is avoided: static, dynamic, destructible, tile. A cell refused only as dynamic **in the cell itself** is passed if one of its items is a door that `fn_71008d5e08` accepts; for the cell behind there is no such exception. "Inside" can't avoid static items, see "Cells and sides" | `sForbiddenNavigateInside...`, `sForbiddenNavigateOver...`; `bGeneratePathInOpenDoors` |
| 2 | such a door was accepted, but the next side is stopped by a dynamic item too, and its cell also has a door that is accepted. The path then ends before the first door's side, with nothing cut off | `bGeneratePathInOpenDoors` |
| 2, 4 on the first side | the next corner isn't one of the spawn point's navigable shape. Not for an E.M.M.I. (its class's byte +0x3a0 is 0) | `wpNavigableShape` |
| 6, 7 on the first side | the side is forbidden for its spawn point | see "What changes the mesh while playing" |
| 0 | its length is used up. An AI's walk has no such limit | |
| 5 | it is back at the start: the path is closed | |

An end 15 stands for a list of cells that is full: 2048, both ways together, with the cell behind each side counted too.
**Then the path is a single point where the enemy stands, and it counts as found** (**proven**: `fn_71010fb43c`). It has
no side, so any target counts as in reach, and no change of a cell makes it again.

**The settings**, all of `CCharClassAIComponent`. The defaults are from `fn_7100408c20`,
`src/game/CCharClassAIComponent/fn_7100408c20.cpp`:

| Setting | Default | What it does | Mark | Function |
|---|---|---|---|---|
| `eNavigablePathType` | `NONE`; `GROUND` for robots, whose class sets it (`CCharClassRobotAIComponent`) | `STICKY` measures the slope against the enemy's **own** up when it asked, so it can walk on a wall or a ceiling when it is turned that way, but the walk still ends at a corner steeper than the next setting. A reset ends its fall. `NONE` walks as `GROUND` does | proven | `fn_71003b286c`, `src/lifted/lifted_03b.cpp`; `fn_7100ebff90`; `fn_71010c8694` |
| the same, for "is the target in reach" | | **without a walk, or with a walk of a single point, every type says yes for any target.** Else `GROUND` goes by the path and the height over it, `STICKY` by a circle or a box at the nearest point of the path, or by a closed path for a part of the answer, and **`NONE` says yes for any target**. `bCheckWeaponReachable` can add a yes. One class has a test of its own (`fn_71006a03b4`) | proven | `fn_7101106af8`, 2702 `InReach_l106af8.cpp` |
| `fMinYNormalInPath` | 0.7, about 45.6 degrees; only the class description has it | the y of a side's normal must be greater; for `STICKY` the cosine between normal and up at least as great. With 0.7 a `STICKY` walk therefore ends at the first right-angled corner; it takes 0 or less to pass one, and about -1 to get all the way round | proven | `fn_7100ebff90` |
| `vNavigablePathCharacterSize` | -1 | whole width and height, instead of the shape's, for each that is 0 or more | proven | `fn_71010fab58` |
| `fNavigablePathCutDistance` | -1 | the distance that is cut off at each end where something stops the walk, but for the ends 7, 2 at a door, and 14 unless its test asks for it; below 0 it is half the width. `fCutDistanceClockwise` and `fCutDistanceCounterClockwise` of `CAIComponent` (-1, default) go before it, each for its end | proven | `fn_71010faa5c`, `src/game/CAIComponent/CAIComponent_ReachRadius.cpp`; `fn_71010fab58` |
| `fNavigablePathCutDistanceInPathLimits` | -1 | the same, and goes before it if it is 0 or more | proven | `fn_71010fab58` |
| `fNavigablePathCutDistanceWithWalls` | -1 | the same at an end where the next side is a wall square to the last one. There it goes before the two above, but not before the two of `CAIComponent`; below 0 there is no difference | proven | `fn_7100ec2b34`, 2568 `Walk_lec2b34.cpp` |
| `eCutPathMode` | `ALWAYS` | `ONLY_IN_CLOSE_CORNERS` cuts only where a floor runs against something that faces back, not at a ledge nor where there is no next side | proven | `fn_7100ec0884`, 2568 `WalkSide_lec0884.cpp` |
| `bNavigablePathCanStitchEdges`, `bGeneratePathInOpenDoors` | true | see the ends 8 and 9 to 12 | proven | `fn_7100ebff90` |

## Following a path

`CAINavigationComponent` does nothing until a request has come. Then it runs one state for it at each update and hands
the movement its place and speed. It stands still while the life state is 2, during
`CCharClassIgnoreAINavigationTrack`, and while frozen (**proven**: `fn_71006f4668`,
`src/game/CAINavigationComponent/CAINavigationComponent_Update_l6f4668.cpp`).

**Whether a go-to follows the path that the search found is a flag of its request.** Going to a point, to the target and
to its last known place take it from `bUseNavmeshPath` of `CCharClassAIComponent` (false, **default**). Others set it
themselves: an E.M.M.I.'s chase and search, a poison fly's chase and the robot soldier's walk to where it shoots from
always follow the path, `CChaseTargetAction` never does. Without it the path is thrown away, and the enemy heads for the
path's last point, or for the request's point if it came without a path: along its walk, or straight when it moves
freely. The search is then only a yes or no (**proven**: `fn_71007077c8`, 1130 `FollowPath_l7077c8.cpp`;
`fn_7100702298`, `src/game/CAIGotoPointNavigationState/STarget/STarget_Update_l702298.cpp`; `fn_710070710c`,
`src/lifted/lifted_070.cpp`; `fn_710037ff70`; `fn_710051327c`; `fn_7100517604`; `fn_7100634174`; `fn_710046b37c`;
`fn_710037a7e4`).

| With the path | What happens | Mark | Function, file |
|---|---|---|---|
| where it goes | to the first point that is a link, else to the last. At a link it takes the link, unless its AI refuses, and at the last point it is done | proven | `fn_71007077c8` |
| moving freely | it steers for the point 150 further along the path than where it is | proven | `fn_7100704b8c`, `src/game/UnkTU1126/UnkTU1126_MoveToGoal_l704b8c.cpp` |
| arrived, moving freely | within the range of the request, else of the class, of the last point, if that is where it goes, **or of the point 150 ahead** while it has a usable path (for a link only this one counts), **or, in a straight line, of the goal itself, whatever lies between**. So with a range near 150, round a tight bend, or behind a thin wall it is done far from the goal by the path, or takes a link early | proven | `fn_7100704a1c`, `src/game/UnkTU1126/UnkTU1126_InRange_ovb0260.cpp`; `fn_7100704b8c` |
| arrived, on its walk | at a link within 10, or earlier on the link's own side if the link allows it; elsewhere within that range, and near a corner of the walk, where a side with another slope follows, with the distance to the bottom of its shape added | proven | `fn_71007061e0`, `src/game/UnkTU1128/UnkTU1128_Steer_l7061e0.cpp`; `fn_7100705cec`, `UnkTU1128_ShouldAct_l705cec.cpp` beside it; `fn_7100119800`, `src/game/UnkTU108/UnkTU108_Walk_l119800.cpp` |
| **it searches again** | at each update in which it has no usable path; a path that the action handed over is taken again first, while that one is usable. A path stops being usable when **any** cell of the mesh opens or closes, on the way or not; when a list that its AI keeps changes (found for an E.M.M.I. and for water platforms); and, for a request that brought no path, when the target moves by more than 0.001 on an axis | proven | `fn_71007077c8`; `fn_7100706b10`, 1130 `FindPath_l706b10.cpp`; `fn_71002ad688`, NM `SNavMeshPath/fn_71002ad688.cpp`; `fn_71002ae7dc`, `fn_71002ae7e8` and `fn_71002ae818`, L02a; `fn_7100702298` |
| a link that doesn't fit | if the link being taken isn't the last one of the path, the path is dropped and the enemy is told to stay. The go-to ends there: a new way needs a new request. This is looked at only while the link may be broken off, by its own flag or by an animation track | proven | `fn_71007077c8`; `fn_7100974798` |
| where the search starts | on its walk: from its cell and side. Moving freely: from its place. Else from the first side, within 10000 along its own down, that isn't an opening with room for 120 (for 90 when `fn_7100979ef0` says so); an actor without a movement component looks up instead | proven | `fn_7100706b10` |
| no way found | the place it steers to stays the last one, or (0, 0, 0) if it hasn't found one since the go-to began, and it searches at each update. Where a flier then really goes: unresolved, it needs a run | proven for the rest | `fn_71007077c8`; `fn_71007071e0`, `src/lifted/lifted_070.cpp` |

**A path that comes with the request**, such as one laid in a room, is followed by its points, or a little ahead of
them. A search brings the enemy to the point that the request names, else to the nearest one on the side that it faces,
else to the nearest on the other, unless the request says "directly" or it is there already; the test for that compares
a squared distance with half the larger side of its shape, so it is a small distance. If the search finds nothing, it
goes straight there. A point counts as reached within the distance of the request, else of the class, or once it is
passed. A passed enemy is put onto the point, unless both +0x203 and +0x204 of the state are set (**proven**:
`fn_71006fc7c4`, `fn_71006fda48`, `fn_71006ff05c` and `fn_71006fdd9c`, `Start_l6fc7c4.cpp`, `HasReached_l6fda48.cpp` and
`PickNearest_l6ff05c.cpp` in `src/game/SetPoint2DFromSourceAndOffsetToOwner/`, with that name in front).

The distances "of the class" are `fFollowPathTargetReachedDistance` (25, **default**) and `fGotoPointReachedDistance`
(10, **default**) of the enemy's `CCharClassAINavigationComponent`, which every state gets when the component starts
(**proven**: `fn_71006f43dc`, `src/clones/clones_02.cpp`; `fn_71006f45a0`, `src/lifted/lifted_06f.cpp`; `fn_7100f12504`,
`src/game/UnkTU2594/UnkTU2594_Start_lf12504.cpp`).

## What a new room needs for its enemies to move

What a spawn needs is in [`spawning.md`](spawning.md), and what the room needs besides in [`rooms.md`](rooms.md). This
table is about moving, and each row is **proven** by the function it names, unless it says otherwise:

| Needed | Why | Without it | Function |
|---|---|---|---|
| **a mesh with cells**, from a file or made by a script | walk and search both read it | an enemy on a surface gets no walk and asks at each update; without one it takes any target for in reach. The swarms get no way. **The search doesn't say no:** in a mesh without cells every start is in no open cell, so "go to a point", "last known place" and the search to the target get a straight line through walls. Only if the manager has no mesh at all do they get a no, and then a swarm reads through a null pointer | `fn_71010fab58`; `fn_7101106af8`; `fn_71002811b4`; `fn_7100281a24`; `fn_710073cbe4` |
| **the enemy's position in a cell that is open for it, and a side under it**, along its own down or towards the collider that a circle meets, within 5000 | the walk starts there | no walk, asked for again at each update, and any target counts as in reach | `fn_71010fb43c`; `fn_7100ebfa7c` |
| `bInPathMode` on its movement | the reset asks for the walk and tells the movement to keep to it | the reset tells it to move freely. A `STICKY` or `GROUND` enemy can still get a walk, which the search and the reach then use | `fn_71010c8694`; see "who asks later" |
| `eNavigablePathType` set, `STICKY` for walls and ceilings | the slope, and the reach | `NONE`: it walks as `GROUND` does, but every target counts as in reach | `fn_7100ebff90`; `fn_71003b286c`; `fn_7101106af8` |
| slopes up to 45 degrees (the limit is about 45.6), or a lower `fMinYNormalInPath`. **For `STICKY` 0 or less to get round a right-angled corner, about -1 to get all the way round** | a steeper side ends the walk | its walk ends there; what it does at the end is up to its AI | `fn_7100ebff90`; `fn_71010fb43c` |
| `bUseNavmeshPath` for one that has to go round things, unless its action always follows (see "Following a path") | the go-to then follows the search | the way found is thrown away: it heads for the point along its walk, or straight when it moves freely | `fn_710037ff70`; `fn_7100702298`; `fn_71007077c8` |
| `sNavMeshNavigationModes` with `Edge` for one that walks along sides and uses "go to a point" (empty, default) | without it no side is looked for at the goal | the first test says no, unless the request gives the sides | `fn_7100286c8c`; `fn_7100282e88` |
| `bUpdatePathToTarget` for one that uses "go to the target" | the action starts only with that search's way, which is looked for while the AI's flag +0x121e is on (detection state 0 or 3. 0: the tests pass and `fTimeForTargetDetection`, 0.2, default, is over. 3: they fail, but for less than `fTimeForTargetDetectionEnd`; with 0, default, it never comes. While the flag is on, the rules of `oExtendDetectionPerceptionRuleSet` are used in place of `oStartDetectionPerceptionRuleSet`) | the action fails | `fn_71011000e0`; `fn_71003817f0`; `fn_7101101c44`, 2702 `fn_7101101c44.cpp`; `fn_7101101dec`, 2702 `StepState_l101dec.cpp` |
| **enemy and goal in open cells** | the search needs both | enemy outside: a straight line that nothing tests; goal outside: no way from cell to cell; a mover along sides takes the nearest side that it finds | `fn_71002811b4`; `fn_7100282e88`; `fn_7100286c8c` |
| openings as large as the mover, see "Finding a way" | each step but the one out of the start's cell tests its size; the walk tests the shape's, or `vNavigablePathCharacterSize` | no way; the walk ends at the gap, or goes past it as if it were a wall | `fn_71002814e8`; `fn_7100ebff90`; `fn_710027c460` |
| a mesh that is made **before** the enemies are reset | they get their walk at a reset; one without a walk keeps asking | one that has a walk already may keep the old one, see "Walking along the sides" | `fn_71010fab58`; `fn_71010c8694`; `fn_7101103aa8` |
| after a generation: the items' stages set again, and a door link list that is long enough | see "What is missing after a generation" | closed doors count as open, and a search can read memory that isn't the mesh's | see there |

## Unresolved

- The generator's draft `fn_7100118ef0`: when two outlines count as the same. Also the grid's step.
- Which enemies have link groups, and which modes, sizes and kinds they use: in the data.
- Which enemies keep an old walk after a generation, and what that looks like; and where a flier goes that finds no way:
  a run in the game.
- What the groups `EMMY` and so on are for, and what `bConnectSubareas` of an item does: no code that reads it was
  found, and the change of a stage doesn't.

**Tests in the game** that would settle an open row. None has been made. Each needs a room of one's own, an enemy whose
settings are known, and a script that starts the generator:

| Open row | Set up | What to look for |
|---|---|---|
| the script functions' names | call `Game.GenerateNavMesh()` in `InitScenario` of a room without a `.bmsnav`, with one `GROUND` enemy that has `bInPathMode` | the enemy walks along the floor, or a script error |
| the list of door links | the same room, with a flier that has `bUseNavmeshPath` and a target behind a corner; then once more with a `.bmsnav` of at least as many cells | the first crashes or finds odd ways, the second doesn't |
| the old walk after a generation | a `GROUND` enemy that is walking; switch to a level collider with a gap in its floor and generate; no tile, no item | it walks over the gap as before, until it is placed or lands |
| paths after a generation, in a room without unbroken tiles and closing items | a flier on its way round an obstacle; generate with another obstacle | it goes on by the old way, or turns at once |
| a flier that finds no way | a flier with `bUseNavmeshPath` whose target moves into a closed chamber | it stays, goes to the last point, or towards the room's (0, 0, 0) |
| an opening of several sides on a generated mesh | a flier 150 wide and an opening made of two broken tiles; once with the mesh from a file, once generated | it goes through the first time only |

## Check

[`path_corner.cpp`](path_corner.cpp) runs the matched code that pulls a path taut on a PC, without game files, and fails
when this table is wrong. The way goes from (0, 0) to (1000, 0) through an opening at x = 500, y from 300 to 700:

| Each end of the opening drawn in by | The path turns at | Its length |
|---|---|---|
| 0 | (500, 300) | 1166.2 |
| 50 | (500, 350) | 1220.7 |
| 100 | (500, 400) | 1280.6 |
| 200 | (500, 500) | 1414.2 |

It doesn't show how a mover's size becomes that distance: `fn_71002853a4` does that, and needs a whole mesh. From the
repository's root:

```
clang++ -std=c++17 -w -Iinclude -o /tmp/corner docs/systems/path_corner.cpp \
  src/game/UnkTU356/UnkTU356_PullTaut_l285a58.cpp && /tmp/corner
```
