# Spawning

How an actor of a room's file, a spawn point and a spawn group come alive, and what is left when the player goes away
and comes back, from the code of 2.1.0. The marks (**proven**, **default**, **unresolved**) are defined in
[`README.md`](README.md); a default is what `src/reflection/` gives a field that the room's file leaves out. Lengths are
game units, times are seconds. "2704" is `src/game/UnkTU2704/`, with `UnkTU2704_` left out of its file names; "SG" is
`src/game/CSpawnGroupComponent/`, with `CSpawnGroupComponent_` left out; "Holders" is `Holders_ovb0065.cpp` there;
"L111" and so on are `src/lifted/lifted_111.cpp`. [`rooms.md`](rooms.md) has the layers and groups of a room.

`fn_7100deba8c`, which finds an actor by name, isn't proved. Where a row needs an actor found by its name, the finding
itself is unresolved. As its source (`src/game/CGameManager.cpp`) reads, it looks among the actors registered with the
game, then among those about to be, then in the scenario's layers, so also in rooms that are off.

## In short

- **Spawn points and spawn groups are components of ordinary actors.** The group lists its points; a point's place is
  its actor's place.
- **A group spawns only while it is on, not saturated, and the player is inside its area.** Without an area the player
  always counts as inside.
- **A plain group spawns all its points once, as the player enters. A generator (`bIsGenerator`) also spawns by its
  timer**, but with `fGenerateEvery` above 0 the timer runs only if `iMaxSimultaneous` is above 0: 0 is "no limit" for
  the limit and "never" for the timer.
- **Leaving the area takes away every spawned actor that still lives**, seen or not. That isn't a death: the total is
  given back.
- **For a group, a point spawns by default only while it is off screen, and only a class that a script has registered**
  or whose name contains one of four built-in texts.
- **The plain point's tests never ask for `GENERIC`, the kind that movement takes for walls and floors.**

## Types

| Type | What it is | Mark | Function, file |
|---|---|---|---|
| actor | `CEntity` if its definition is a `CCharClass`, else `CActor`; components from +0xa0 | proven | `fn_7100dea8d0`, `src/game/UnkTU2553/UnkTU2553_CreateEntity_ldea8d0.cpp` |
| `CActorDef`, `.bmsad` | the definition: one entry per component, each with an order, updates per second (+0x1c; 0: at every update, negative: never), a start value for "enabled" (+0x20) and "make it" (+0x21) | proven | `fn_7100255ce8`, `src/game/CActorDef/CActorDef_Load_l255ce8.cpp`; `fn_71002563dc`, `CActorDef_ReadComponents_l2563dc.cpp` beside it; `fn_7100253ad4`, L025, and `fn_7100232d4c`, `src/game/UnkTU341/UnkTU341_Actor_ovb0226.cpp` (the updates); `fn_710024fb4c`, L024; `fn_7100232160`, `UnkTU341_Actor_ovb0226.cpp` |
| the factory | one for the game; finds a definition by id and makes an actor of it. No definition: no actor, no message | proven | `fn_710119438c`, `src/lifted/lifted_119.cpp`; `fn_7101193f88`, `src/game/CreateAndCacheResourceOnLookupMiss/CreateAndCacheResourceOnLookupMiss_SpawnEntity_l193f88.cpp` |
| `CSpawnPointComponent` | a spawn point; `sCharClass` (+0x48) is the class it spawns | proven | `fn_7101129b08`, 2704 `Spawn_l129b08.cpp` |
| `CSpawnerActorBlueprint` | values that are read over the new actor, in `voActorBlueprint` (+0x390). Only the first one is used. Place and angles are set to 0 after it is read, so it can't place the actor | proven | the same; `fn_7101193f88` |
| `CSpawnGroupComponent` | a spawn group; `vectSpawnPoints` (+0x68) links to its points | proven | `fn_710111b31c`, SG Holders |
| a point's group, +0x60 | one link, set by the group as the scenario starts. If two groups list a point, the last to run has it | proven | `fn_7101119fec`, SG `Update_l119fec.cpp` |

## An actor of the room's file

| Step | What happens | Mark | Function, file |
|---|---|---|---|
| 1 | `.brfld` is read; a missing file reads nothing | proven | `fn_71011a2190`, `src/game/CScenario.cpp`; `fn_7101062398`, `src/game/UnkObjectFileRead.cpp` |
| 2 | every actor of every room is made then, with its components, in the definition's order. One named `Samus`, `morphball` or `samuszero` isn't made, nor is one whose name exists already | making, and the three names: proven (`fn_7100de8e18`, `src/game/UnkTU2553/UnkTU2553_Manager_ovb0205.cpp`); when the reader calls it, and the test for a name that exists: unresolved | `fn_71002548c0`, `src/game/UnkTU344/UnkTU344_Spawn_l2548c0.cpp`; `fn_7100232160`, `src/game/UnkTU341/UnkTU341_Actor_ovb0226.cpp` |
| 3 | each component is reset: its "enabled" (+0x20) becomes the definition's start value (triggers and smart objects take a flag of their own). A group has put that value into `bAutoenabled` when it was made, and takes it from there. Steps 2 and 3 are one call, so the room's file is read over the result | proven | `fn_7101193f88`; `fn_710023272c`, `UnkTU341_Actor_ovb0226.cpp`; `fn_7101119738`, L111; `fn_7100a11070`, L0a1; `fn_710024f918`, `src/game/CActorComponent/CActorComponent_KeyedMap_ovb0062.cpp` |
| 4 | as the scenario starts, slot 0x88 of every component of every room's actors runs once: points restore what was saved, and a group links its points and makes its area | proven | `fn_71011a4050`, `src/game/CScenario.cpp`; `fn_7101126c34`, 2704; `fn_7101119fec` |
| 5 | a room switched on brings in the actors of its group (`dctActorGroups`): the actor joins the scenario (+0x1a8), slot 0xf8 of every component runs, and slot 0x108 of the enabled ones if the actor is enabled. When a cutscene switches a room on, actors with a cutscene component are left out. An unknown group name does nothing; **an actor in no group isn't brought in by this** | proven | `fn_71011a32d8`, `src/game/CScenario/CScenario_Register_l1a32d8.cpp`; `fn_71011a2770`, `CScenario_Actors_ovb0032.cpp` beside it; `fn_71002337f4`, `UnkTU341_Actor_ovb0226.cpp`; the cutscene: `src/game/CCutsceneComponent/CCutsceneComponent_ActivateSubareas_l7a6e18.cpp` |
| 6 | the first time only, slots 0x50 and 0x58 start it (+0x1b2). **A group restores what was saved here**, so when its room is first switched on | proven | `fn_7100dec088`, `src/game/UnkTU2553/UnkTU2553_Refresh_ldec088.cpp`; `fn_7101119e4c`, SG Holders |
| 7 | from then on it is updated while it is active and there is a player (or in the mode `MAINMENU`). An actor whose definition has a certain flag (`fn_7100255268`) goes into another list, which isn't walked there: which definitions have it is unresolved | proven | `fn_7100dec38c`, `src/game/UnkTU2553/UnkTU2553_Visit_ldec38c.cpp`; `fn_7100de9f78`, `UnkTU2553_Add_lde9f78.cpp` beside it |

An actor that isn't in the new room leaves the scenario (+0x1a8 cleared, slots 0x100 and 0x110). It isn't deleted, reset
or disabled: place, life and switches stay, and it comes back by step 5 without step 6 (**proven**: `fn_71011a3574`,
`src/game/CScenario/CScenario_Refresh_l1a3574.cpp`; `fn_71011a2a24`, `CScenario_Actors_ovb0032.cpp`).

**An actor in both rooms** isn't touched by a change at once: the two groups are compared (**proven**: `fn_71011a3a5c`,
`CScenario_HandOver_l1a3a5c.cpp`; `fn_71011a3714`, `CScenario_BringIn_l1a3714.cpp`). **In a change behind a black screen
the old room is switched off whole and then the new one on**, so every actor of both leaves and comes back, and a shared
group's enemies start afresh (**proven**: `fn_7100ee5dcc`, `src/game/UnkTU2577/UnkTU2577_CompleteChange_lee5dcc.cpp`;
`fn_7100fac2d4`, `src/game/UnkSubareaSetupState.cpp`). Where a setup is swapped during such a change the two groups are
compared, but an actor with a spawn point or a group counts as not shared (**proven**: the two comparing functions, with
the sub-area manager's state +0x110 at 2; [`rooms.md`](rooms.md) has the two kinds of change).

## The switches

| Switch | Meaning | Who sets it | Mark | Function, file |
|---|---|---|---|---|
| actor +0x1b4 | enabled | `bEnabled`, a property the room's file can give (default true); `EnableEntity`, `DisableEntity`, much of the game | proven | `fn_710023e8f0`, `src/game/CActor/CActor_ReflBoolSetters_b60.cpp`; `fn_7100232864`, `src/game_lo/fn_7100232864.cpp` |
| actor +0x1b3 | visible. Not part of "active": hidden actors are updated | cutscenes, items, events; none of the four script functions | proven | `fn_71002334fc`, `src/game_lo/fn_71002334fc.cpp` |
| actor +0x1b5 | removed. Not "life is 0" | removing the actor | proven | `fn_7100debc28`, `src/game/UnkTU2553/UnkTU2553_Remove_ldebc28.cpp` |
| actor active | not removed, enabled, and in the scenario (+0x1a8), the last only while +0x1b0 is set. A `CEntity` with a time running until its removal (+0x3ac, 0 or more) is active without those two | - | proven | `fn_7100233f48`, `src/game/CActor/CActor_CanRegister.cpp`; for a `CEntity` `fn_7100d7b1f8`, `src/game/CEntity_2.cpp` |
| component +0x20 | enabled (`bWantsEnabled`) | the definition's start value; then `bWantsEnabled` where the room's file gives it (`fn_71010c5858`, L10c); `EnableEntityComponent`, `DisableEntityComponent`, much of the game | proven | `fn_710024fa0c`, `src/game/CActorComponent/fn_710024fa0c.cpp` |
| component active | +0x20, its actor enabled, and in the scenario as above | - | proven | the same |
| a point's own switch | sets **both** component +0x20 and actor +0x1b4; with the point's `bAutomanaged` also stores "Enabled" | the saved state, the reflected functions `Activate` and `Deactivate`, the game's code | proven | `fn_71011269c0`, `fn_7101126af4`, 2704 `Enable_l1269c0.cpp`, `Disable_l126af4.cpp` |
| a group's own switches | on +0x138, saturated +0x13f, player inside +0x1b8: none of them is one of those above | see "A spawn group" | proven | `fn_710111b31c` |

- `EnableEntity` and `EnableEntityComponent` don't undo each other's opposite, and neither saves anything. The script
  functions are in `src/game/UnkTU2666/`, `UnkTU2666_lua_ovb0158.cpp` and `UnkTU2666_lua_ovb0162.cpp` (**proven**).
- An actor enabled while its room is off stays inactive until the room brings it in (**proven**: `fn_7100233f48`;
  `fn_7100d7b1f8`).
- `DeleteEntity` on a room's actor takes it out of its layer: it isn't back until the scenario is loaded again
  (**proven**: `fn_7100232c68`, L023; `fn_7100263608`, L026). Which rooms' actors the script functions find: unresolved
  (`fn_7100deba8c`). The part that looks in the layers takes those of every room, on or off, but no removed one
  (**proven**: `fn_71011a3d74`, `src/game/CScenario/fn_71011a3d74.cpp`; `fn_71002636b0`, L026).
- No reader of the point's `bStartEnabled` (default true) was found: unresolved.

## A spawn point, before it spawns

A group asks `fn_710112a558` (2704 `fn_710112a558.cpp`), with a time. A generator passes the seconds it has run, not
counting those while saturated, since it was switched on, the player came in or `ResetSpawnGroup`; a plain group passes
-1. In this order; the first "no" ends it. All **proven**:

| # | Test | Case | If not | Function |
|---|---|---|---|---|
| 1 | an X cell's request (+0x330) | there is one, and `fGenerateEvery` seconds since +0x184 aren't over: the last time the player left, the group's actor or component stopped being active with the player inside, or the group was switched off. It is noted only with `fGenerateEvery` above 0 | refused, unless the request allows it (+0x331); that also skips 2. If they are over, or neither has happened, the request is dropped and the tests go on | the same |
| 2 | component +0x20 and its actor's +0x1b4 | always | refused | the same |
| 3 | the class is registered (script function `AddSpawneableCharClassInFINAL`), or its name contains "centralunit", "emmy", "xparasite" or "big_x" | always | refused | `fn_710112a3bc`, 2704 `IsSpecialName_l12a3bc.cpp` |
| 4 | no E.M.M.I. counts. One counts whose AI component is active: in phase 1 only in `CHASE`, in phase 2 always ([`emmi.md`](emmi.md)). The classes named exactly "rinka" and "cucannon" pass | the point lay in the shape of the actor `LS_EmmyZone` as the scenario started (`fn_7101126c34`, 2704 `fn_7101126c34.cpp`) | refused | `fn_7100daa560`, `src/game/CAIManager/CTunableAIManager/CTunableAIManager_Lists_ovb0025.cpp`; `fn_71005436e8`, `src/game/CEmmyAIComponent/CEmmyAIComponent_IsStateId_b63a3.cpp` |
| 5 | time ≥ `fTimeToActivate` (default 0) | time isn't negative: so **never in a plain group** | refused | `fn_710112a558` |
| 6 | spawned (+0x388) < `iMaxNumToGenerate` (default -1). Negative: no limit; **0: never** | the group is a generator | refused | the same |
| 7 | `fGenerateEvery` seconds since +0x184, as in 1 | a plain group with `fGenerateEvery` above 0; this point's last actor died, and its `iMaxNumToGenerate` is negative | refused | the same; `fn_710112bc00`, L112 |
| 8 | an actor is left in the class's pool | the class has one | refused | the same |
| 9 | its tunable `bCanBeSpawned` | the name contains "autector" | refused | the same |
| 10 | free space, see below | `bCheckCollisions` (default false) | refused, **and the group's timer starts again** | the same |
| 11 | the point is off screen: its own position, even if the actor will come elsewhere | `bAllowSpawnInFrustum` is false (default) | refused | `fn_7100d7bea0`, `src/game/UnkTU2523/fn_7100d7bea0.cpp` |

**Free space (10).** A box, never turned, at the place below, before any drop to the floor, and raised by the
definition's +0x148: width and height of the definition (+0x14c, +0x150), each with `v3SpawnPointCollisionSizeInc` added
once, so half on each side. It is asked against bits 5, 7 and 12 (mask 0x10a0): `HITTABLE_PLAYER`, `HITTABLE_ENEMY`,
`HITTABLE_ENEMY_NO_AUTOAIM`. **`GENERIC`, the kind that movement takes for walls and floors, isn't among them**
(**proven**: `fn_710112a558`; the bits, and what counts as an overlap: [`colliders.md`](colliders.md)). Level geometry
counts only if its own file gives it one of the three.

**Without these tests.** `fn_7101129b08`, the spawn itself, tests nothing. The script function `SpawnEntity`
(`UnkTU2666_lua_ovb0161.cpp`) calls it directly: no test of the point, no limit of the group (**proven**).
So does some of the game's own code, such as the drop of X parasites
(`src/game/CDropComponent/CDropComponent_DropXParasites_l7c3a38.cpp`).

## What is spawned, and where

In the order of `fn_7101129b08` (2704 `Spawn_l129b08.cpp`), all **proven**:

| # | What | Function, file |
|---|---|---|
| 1 | The group's `sOnBeforeGenerateEntity`, then the point's `sOnBeforeGenerate`, each with one table: `SpawnGroup`, `SpawnPoint`, `Name`, `CharClass`, `Generate`. What counts is the table the function **returns**; a key it leaves out keeps its value | `fn_7101126d28`, L112; `fn_710111c010`, L111; `fn_7101127144`, 2704 `ReadGenerateName_l127144.cpp` |
| 2 | `Generate` false calls the spawn off. Another `CharClass` is spawned instead, with the same blueprint; no test above is made for it. Another `Name` isn't used here | `fn_7101129b08` |
| 3 | The actor is made, or taken from the pool; a class that isn't loaded gives none. The first blueprint is read over it. **A new one is named after its class**; if an actor registered with the game or about to be has that name, a number follows it, in place of what stands after its last `_` (`fn_7100de9c74`, `src/game/UnkTU2553/`). An actor whose room is off isn't asked there. One from the pool keeps its name | `fn_7101193f88`; `fn_7100dea8d0` |
| 4 | It is put in its place, see below | `fn_710112b0c0`, 2704 `PlaceActor_l12b0c0.cpp` |
| 5 | It joins the scenario if the group's actor is in it; without a group, if the point's is | `fn_7101129b08` |
| 6 | The group counts it, and calls `sOnMaxSimultaneous` and `sOnMaxGenerated` (generators only, when the number is exactly reached), then `sOnEntityGenerated` with the names of point and actor; then the point's `sOnEntityGenerated`. Nothing can be called off any more | `fn_710111b64c`, SG `OnSpawned_l11b64c.cpp`; `src/game/CSpawnPointComponent/CSpawnPointComponent_Lua_b50.cpp` |
| 7 | +0x388 counts one more. With `fSpawnFromXCellProbability` (default 0) it may come as an X cell, and with an X cell's request that asks for it (+0x332) it does, but both only once `QUARENTINE_OPENED` is set in the blackboard or with the tunable `bForceXParasiteDrop`; after a spawn without one, `...AfterFirst` (default 0) takes its place | `fn_7101129b08` |

`sStartAnimation` (default empty) is the action a spawned actor plays as its animation component starts (**proven**:
`fn_7101176784`, `src/game/CAnimationComponent/CAnimationComponent_Restart_l176784.cpp`).

A generator whose spawn is called off at step 2 doesn't start its timer again, so it asks again at the next update. If
`EnableSpawnGroup` starts a generator's spawn at once and it gives no actor, called off or with a class that isn't
loaded, **the script function reads a null pointer**: `fn_710111a708` lists the empty result too, and its name is read
without a test (**proven**: SG `Collect_l11a708.cpp`; `UnkTU2666_lua_ovb0164.cpp`).

**The place** (**proven**: `fn_710112ab08`, 2704 `SpawnTransform_l12ab08.cpp`) is the point's actor's position and
angles. With `bUseDynamicSpawnPosition` (default false) it is that of another actor: one set by the reflected
function `SetDynamicSpawnPositionOverride` first, else one of `tDynamicSpawnPositions`; an empty list keeps the point's.

| `eDynamicSpawnPositionMode` | Takes | The point itself |
|---|---|---|
| 0 `ClosestToPlayer` | the nearest to the player | is one of the candidates, and wins a tie |
| 1 `FarthestToPlayer` (**default**) | the farthest | the same |
| 2 `Random` | any of the list | isn't one, but is used if the link drawn is empty |

There is no smallest or largest distance and no test of the view. **With `Random` the free space is tested at one draw
and the actor is put at another** (`fn_710112a558` and `fn_710112b0c0` each ask `fn_710112ab08`).

**Down to the floor** (**proven**: `fn_710112b0c0`):

| Option | For | What it does |
|---|---|---|
| `bSpawnOnFloor` (default false) | every actor | looks 2000 down and stands the actor there (`fn_7100d7b540`, `src/game/UnkTU2523/UnkTU2523_GroundPoint_ld7b540.cpp`). No slope limit, no turn |
| `bEntityCheckFloor` (**default true**) | only one whose movement has `bInPathMode`, unless its AI answers otherwise (`fn_71010c8f4c`, L10c) | looks down from the actor's middle, as it would stand on the place, to 500 below the place (`fn_7100977e50`, `src/game/CCharacterMovement.cpp`), puts it on the surface **and turns it to the slope**, at any slope. With `eNavigablePathType` 2 (`STICKY`) it looks four ways from the actor's middle, down first, half its height and 50 more, and takes the first hit. A hit replaces the result of `bSpawnOnFloor` |

If nothing is found the actor stays at the place as it is.

## A spawn group

**On and off.** +0x138, all **proven**:

| Who | What | Function, file |
|---|---|---|
| `bAutoenabled` (default false, **but a new group starts with the definition's "enabled"** (`fn_7101119738`, L111), so write it in the room's file) | without `bAutomanaged`, every update switches the group on if it is off: **`DisableSpawnGroup` lasts only until the next update**, and so does `bDisableOnAllDead`. `sOnEnable` is called again, and with the player inside it spawns as on entering, beside those still alive | `fn_710111abb8`, SG Holders |
| `bAutomanaged` (default false) | the saved state, or `bAutoenabled` if none is saved, once, when its room is first switched on; then it stays as it is set | `fn_7101119768`, SG `Restore_l119768.cpp` |
| `EnableSpawnGroup` | on: calls `sOnEnable`, asks whether the player is inside, spawns as on entering, and returns the names. Nothing if it is on already | `fn_710111b230`, L111; `UnkTU2666_lua_ovb0164.cpp` |
| `DisableSpawnGroup` | off, and no longer saturated: calls `sOnDisable`, even if it was off. **What has been spawned stays** until the player leaves | `fn_7101119a50`, `fn_710111b528`, L111 |
| `SaturateSpawnGroup`, `DesaturateSpawnGroup` | +0x13f: it stays on but spawns nothing. Taking it back spawns nothing at once: a generator's timer goes on from where it stood, a plain group waits until the player comes in again. It isn't saved | `UnkTU2666_lua_ovb0158.cpp` |
| `DisableEntity` on its actor, or its component switched off | the same as the player leaving | `fn_710111a450`, L111 |

The group is updated only while its component +0x20 is set as well: a group switched on without it spawns once and then
notices neither the timer, nor the player leaving, nor its room switched off (**proven**: `fn_7100232d4c`,
`fn_71002337f4`, `UnkTU341_Actor_ovb0226.cpp`).
`EnableSpawnGroup` doesn't set +0x20, and neither does `bAutoenabled` where it is read: the definition's start value
does, or `bWantsEnabled` in the room's file (step 3 above).

**The player inside**, +0x1b8 (**proven**: `fn_710111ad64`, SG `Touches_l11ad64.cpp`; `fn_7101119fec`): the player's
collider overlaps the group's, tested at each update. A player wholly inside counts too; but in an area of polygons,
touching no edge, only if the polygon is closed and `bIsSolid` is set ([`colliders.md`](colliders.md), "Edges"). That it
counts then (`fn_7100116de0`, a draft), and what a logic shape of the room's file has there: unresolved.
The group's is the logic shape named by `sLogicCollisionShapeID`, or its own actor's if that is empty. **If there is
none, a misspelt name included, the player is always inside.** Neither the camera nor the room is asked.

**What spawns when** (**proven**: `fn_710111b31c`, `fn_710111abb8`, SG Holders; `fn_710111a708`, SG
`Collect_l11a708.cpp`):

| | Plain group | Generator (`bIsGenerator`) |
|---|---|---|
| on entering, and when switched on inside | every point once, in the order of the list; a refused one is passed over | up to `iInitToGenerate` (default 0) if that is above 0; with `fGenerateEvery` 0, all. Once round, so never more than there are points, and at time 0, so none with `fTimeToActivate` above 0 |
| later | nothing until the player comes in again | with `fGenerateEvery` (default 0) above 0, one each time the timer is full; with 0, all that may at every update |
| the timer, +0x17c | - | runs only while the living (+0x198) are **fewer than `iMaxSimultaneous`, as it stands: with 0 it never runs** (but for a number below 0 after `ResetSpawnGroup`), and `bIsInfinite` doesn't help. It starts again at each spawn, but not on entering |
| order | the list's | from a random point on, once round; with `bGenerateEntitiesByOrder` from the first point **every time**, so a first point that may spawn is always the one |
| `bSpawnPointsNotInFrustrum` | not read | while **any** point of the group is on screen, none spawns |
| `bCheckActiveDrops` | not read | the timer spawns nothing while drops of its actors lie about (+0x1a4), and starts again after the last (up: `fn_7100f05ce0`, `src/game/CPickable/`; down: `fn_710111f5e0`, SG); entering isn't held back |

**The limits** (**proven**: `fn_710111f610`, SG `CanSpawn_b48a3.cpp`), asked before each spawn, in both kinds: spawned
(+0x194) < `iMaxToGenerate` and living (+0x198) < `iMaxSimultaneous`. Here 0 and less mean no limit, and `bIsInfinite`
switches both off. All defaults are 0 or false.

**Script calls** (**proven**) of the group need a script on its actor, those of a point one on the point's. Besides
those above: `sOnEntityDead` (group, point, actor) and `sOnAllEntitiesDead` (group). No caller of `sOnEntityDamaged` and
no reader of `fDropAmmoProb` was found: unresolved.

**The arena.** With `sArenaId` the arena is told when all are dead (`fn_710111bc50`, L111), and switches off the
group it runs (`fn_7100e14d74`, `CTunableArenaManager_Entries_ovb0108.cpp`). To start a group it switches off the one
before, disables the actors of all the new one's points and enables the first whose name doesn't contain "Intro". If a
saved flag of the arena is set it enables the first that does, and starts a trigger instead of the group (**proven**:
`fn_7100e15cec`, `CTunableArenaManager_SetGroup_le15cec.cpp`; both in
`src/game/CArenaManager/CTunableArenaManager/`).

## Death, leaving and saving

| Event | What happens | Mark | Function, file |
|---|---|---|---|
| an actor dies, of anything | living - 1; **the total stays used**. `sOnEntityDead`; with `bAutomanaged` the deaths (+0x19c) go up and are stored | proven, but one flag of the hit (+0x30) leaves this out: who sets it is unresolved | `fn_710116064c`, L116; `fn_710111bd1c`, SG `Remove_l11bd1c.cpp`; `fn_710111bb74`, SG Holders |
| all are dead | none lives; and a generator that is on must also have spawned exactly `iMaxToGenerate`. Then `bDisableOnAllDead` switches the group off, the arena is told, `sOnAllEntitiesDead` is called. A plain group can report it more than once; **a generator that is on without `iMaxToGenerate` doesn't**, unless its total was set back to 0 | proven | `fn_710111bb34`, `fn_710111bc50`, L111 |
| the player leaves, or the group's actor leaves the scenario | every spawned actor that hasn't died is removed, and so are the shock waves given to the group (+0x40). A body has left the group's list with its death and isn't touched. For each removed one with a life component, total, living and the point's +0x388 go down by one (+0x388 to 0 instead while the game manager's +0x178 is set: when, unresolved). No death is counted or called | proven | `fn_710111a458`, SG `SetInside_l11a458.cpp`; `fn_710111bd1c`, SG `Remove_l11bd1c.cpp`; `fn_710111b96c`, `fn_710111c56c`, SG Holders |
| the player comes back | a plain group spawns every point again that passes, also one whose actor was killed, after test 7. `iMaxToGenerate` is what ends that, not `iMaxNumToGenerate`. It is a number and doesn't know which one died: **the first points that pass spawn again** | proven | `fn_710111b31c`, `fn_710112a558` |
| `DeleteSpawnGroupEntities` | the actors go as on leaving, but the time of tests 1 and 7 doesn't start again; the group stays on, so a generator fills up again | proven | `UnkTU2666_lua_ovb0159.cpp` |
| `ResetSpawnGroup` | generators only: both timers, total and living to 0. Those alive stay, and each of their deaths still takes one off living, which goes below 0 until the player leaves: more than `iMaxSimultaneous` can live, and "all are dead" may not come | proven | `fn_710111b634`, L111 |

**What is saved** (**proven**), only with `bAutomanaged`, in the scenario's section of the blackboard: for a group
`<actor>:SPAWNGROUP:Enabled` and `...:NumDeaths` (`fn_710111f418`, `src/reflection_statics/statics_01.cpp`;
`fn_7101119b7c`, SG `StoreFlag_b49.cpp`; `fn_7101119a5c`, SG Holders), for a point its "Enabled". When it is read back
(steps 4 and 6 above):

- a group that was on, or has nothing saved and `bAutoenabled`, is switched on, so **`sOnEnable` is called again**;
- the total becomes the saved deaths, or `iMaxToGenerate` if that is less: the dead stay used up after loading. **But
  the group is switched on before that number is read**, so with a player already there and inside (without an area:
  already there) it first spawns as if none had died. Whether the first room after loading has a player by then:
  unresolved. Without `iMaxToGenerate` the total becomes 0. **Which point's actor died isn't saved**: the first points
  that pass spawn again;
- a point is switched as saved; with nothing saved it stays as the room's file has it (`fn_710112688c`, 2704
  `LoadEnabled_l12688c.cpp`). Its count isn't saved.

## The kinds

What each changes against the plain point or group; its own fields with their **defaults**, the rest **proven** unless
marked. "L0a1" is `src/lifted/lifted_0a1.cpp`; the others are in `src/game/<class>/`, unless the row says so.

| Class | Own fields | What it changes | Function |
|---|---|---|---|
| `CAutsharpSpawnPointComponent` | `eSpawnDir` `Both`, `wpSpawnShape` | after the tests: the player is in `wpSpawnShape` (**without one the game reads a null pointer**), on the side `eSpawnDir` asks for by twice the player's +0x37c and 50, without optic camouflage, `fn_7101053a7c` is false (what it means: unresolved), and the point is **on** screen. So it needs `bAllowSpawnInFrustum`: without it no spawn can pass. On the event `CCharClassActivateAutsharpEvent` an Autsharp reads its point's `eSpawnDir` without a test, so from any other kind of point it reads a null pointer | `fn_7100a141e8`; `fn_71003c930c`, `src/game/CAutsharpAIComponent/` |
| `CAutsniperSpawnPointComponent` | `eSpawnDir` `Clockwise` | nothing. Reader of the field: unresolved | - |
| `CCaterzillaSpawnPointComponent` | `eSpawnDir` `Front`, `eSpawnOrder` `InFrustrum`, `NumCaterzillas` 5, `bInOutSpawnPoint` false, `fTimeToGenerateNextWave` 10, `wpSpawnPointLinked`, `fTimeToRespawnAllCaterzillas` 30, `aHomeLandmarks` | waves. Two linked points take turns. A death by an attacker makes both waves one smaller; when none is left, both are full again after `fTimeToRespawnAllCaterzillas`, or as soon as one is taken away. A point without a link keeps its number. **After the tests, one of its own:** it is this point's turn, and each spawn holds the next back until the one before has died or its AI has called `fn_71003f81e0`, or a new wave begins. Before the first of a wave, with a linked point, one of the two must be on screen; and with `aHomeLandmarks`, this point or one of the landmarks | `fn_7100a16300`, `fn_7100a16554`, `fn_7100a16a3c`, `fn_7100a16abc`; `fn_71003f80f4`, `fn_71003f81e0`, L03f; `fn_71003f8210`, `src/game/CCaterzillaAIComponent/`; `fn_7100a166d4` |
| `CChozoZombieXSpawnPointComponent` | none | no test. As it starts it makes three models on the ground under it, shown while the point is active, and marks that ground's edges until it ends. **If it finds no ground made of polygons, ending reads a null pointer** | `fn_7100a180e4`, `fn_7100a18e98`; `fn_7100a18d9c`, `fn_7100a18e1c`, L0a1 |
| `CEmmySpawnPointComponent` | none; the function `AddPatrolShape` | nothing. `AddPatrolShape` adds to a list (+0x3b8); its reader: unresolved | `fn_7100a199a0` |
| `CGobblerSpawnPointComponent` | `wpDoor`, `wpWeb` | `wpWeb` is hidden and disabled as the point starts, and shown and enabled after the spawn. The Gobbler ties itself to one side of `wpDoor`, by the way it looks, and asks the door to close. When it dies, its point is switched off and the web plays a timeline, or is removed if it has none | `fn_7100a1a4d0`, `fn_7100a1a57c`, L0a1; `fn_7100581de0`, `CGobblerAIComponent_Face_l581de0.cpp`, and `fn_710058252c`, both in `src/game/CGobblerAIComponent/` |
| `CRockDiverSpawnPointComponent` | `fTimeToSpawn` 5 | the player must be in `wpAreaOfInterest`, and not too near a place ahead of the point (as far ahead as the smallest distance allowed, a number in the game's program: unresolved). Once the test has passed, being in `wpAreaOfInterestEnd` is enough, until it is asked with the player too near or in neither area. No optic camouflage. **Without `wpAreaOfInterest` never.** `fTimeToSpawn` is the wait after one has died, not before the first and not after one taken away | `fn_7100a1b2e4`; `fn_7100a1b260`, `fn_7100a1b580`, L0a1 |
| `CSabotoruSpawnPointComponent` | `wpDoor`, `wpHomeLandmark`, `bRightSideDoor` false | no test; after the spawn it shows the eggs of a nest on `wpDoor`, or its slime if the door is open, on the right side with `bRightSideDoor`, else on the left. Its AI reads `wpDoor` without a test for null | `fn_7100a1c3c8`, L0a1; `fn_71008db6c4`, `src/game/CDoorShieldLifeComponent/`; the two parts by the names they are given in `src/game_s7/fn_71008da6c0.cpp`, which isn't proved; `fn_71006786ec`, `src/game/CSabotoruAIComponent/` |
| `CSlidleSpawnPointComponent` | `eDespawnDir` `ByDot` | **isn't a spawn point**: its base is `CComponent` | `src/reflection/CSlidleSpawnPointComponent.cpp` |
| `CSlowNailongSpawnPointComponent` | none | nothing of its own, but a Nailong that comes from it moves by the `fSlow...` values of `CCharClassNailongAIComponent` | `fn_7100622194`, L062; `fn_710060e308`, `src/game/behaviortree/CNailongFollowPathAction/`; `fn_7100615118`, `src/game/COffset/COffset.cpp` |
| `CBossSpawnGroupComponent` | `sBossBattleLabel` | "all are dead" also needs as many deaths as points, exactly; deaths are counted only with `bAutomanaged` | `fn_7100a10f88` |
| `CSwifterSpawnGroupComponent` | `eDirection` `Right`, `eMode` `Surface`, `fTimeToSpawn` 5 | moves its points to the nodes of its actor's model and switches them off; the event `CCharClassSwifterSpawnGroupSpawnEvent` with the same `eDirection` switches the one at `iSpawnPoint` on, until it has spawned. A wave ends when 3 live at once; the next comes `fTimeToSpawn` after the last of them is gone, **never if that is 0 or less**. With limits that let fewer than 3 live it doesn't end | `fn_7100a128f0`; `fn_7100a13034`, `fn_7100a13064`, `fn_7100a13280`, L0a1; `CSwifterSpawnGroupComponent_Step_ovb0114.cpp`, `CSwifterSpawnGroupComponent_Tick_b49a4.cpp` |
| `CMassiveCaterzillaSpawnGroupComponent` | `iNumCaterzillas` 5, `fTimeToSpawn` 5, `fTimeToSpawnAfterDespawn` 1 | once `iNumCaterzillas` live at once, nothing until all are gone. One that dies before that is made up for, so more than `iNumCaterzillas` can come. No reader of the two times was found: unresolved | `fn_7100a11734`, `fn_7100a11764`, `fn_7100a117a4`, `fn_7100a11874`, `fn_7100a118a4`, L0a1 |

## What a new enemy in a new room needs

Every "why" is **proven** by the function named, except where a row says so.

| What | Why the code needs it | Without it |
|---|---|---|
| the group's actor in the room's `LogicEntityGroup`; best its points and area too | only its actors are brought in (`fn_71011a32d8`). For a plain point and the area no test of this was found: a point is asked for its two switches (test 2), and the area is made as the scenario starts (`fn_7101119fec`) | the group exists, but isn't updated |
| each point in `vectSpawnPoints` of one group | the group asks its points (`fn_710111b31c`) | no group spawns it; only the script or the game's code can |
| `sCharClass`, registered with `AddSpawneableCharClassInFINAL` by a script | test 3 (`fn_710112a3bc`) | no group spawns it, no message. Only the four texts of test 3, a class put in by a script function before the spawn, and a spawn without the tests (`SpawnEntity`) do without |
| the class loaded: see `sCharclassGroupId` in `rooms.md` | the factory looks the definition up (`fn_710119438c`) | no actor; with `EnableSpawnGroup` on a generator a null pointer is read |
| the group on: `bAutoenabled`, a script, or the saved state; and its component enabled, in the definition or by `bWantsEnabled` in the room's file | `fn_710111b31c`; `fn_7100232d4c` | nothing spawns; or once only, and it isn't taken away |
| an area: a logic shape on the group's actor, or `sLogicCollisionShapeID` | `fn_7101119fec` | the player is always inside: all comes at once, and goes only with the room |
| `bAllowSpawnInFrustum` on points the player sees on entering | test 11; a plain group asks once | that point stays empty until the player comes in again |
| for a generator, `fGenerateEvery` **and** `iMaxSimultaneous` above 0 | the timer (`fn_710111abb8`) | without the second only up to `iInitToGenerate` come, each time the player enters; without the first all points that pass spawn at every update, without end if no limit is set |
| `iMaxToGenerate`, to make an enemy stay dead, **with one point in the group**: with more, the first that pass spawn again, whoever died; `bAutomanaged`, to keep that when loading, with an area the player isn't in as the room is first switched on | `fn_710111f610`; `fn_7101119768` | it is back when the player comes in again |
| colliders: nothing under or around the point is asked, except by `bCheckCollisions` for the player and enemies | `fn_710112a558` | an actor can come inside a wall |
| a floor within 500 below the point (for `STICKY`, a surface near enough, see "Down to the floor"), for a class with `bInPathMode`; else a point at the right height, or `bSpawnOnFloor` | `fn_710112b0c0` | it stays in the air where the point is |
| the navigation mesh: **the plain point asks nothing of it** | neither its tests nor the placing read it, or the point's `wpNavigableShape` | what the enemy's own AI needs belongs to the page on the mesh |
| not inside `LS_EmmyZone`, unless it may be missing then | test 4 (`fn_7100daa560`) | refused while one counts: in phase 1 while it chases, in phase 2 always |

## Unresolved

- Finding an actor by name (`fn_7100deba8c`, in `src/` but neither matched nor proved): which actors a script reaches in
  rooms that are off, and the refusal of a name that exists.
- When the reader of `.brfld` makes an actor, and whether it writes defaults for fields the file leaves out
  (`bWantsEnabled`, true, would then replace the definition's start value).
- Which classes the game's own scripts register.
- Readers of `bStartEnabled`, `sOnEntityDamaged` and `fDropAmmoProb`; the hit's flag at +0x30.
- How many classes can be registered: `AddSpawneableCharClassInFINAL` adds without a test
  (`src/game/lua_bind/lua_bind_door_ovb0087.cpp`).

## Check

[`spawn_limits.cpp`](spawn_limits.cpp) runs the game's `fn_710111f610`, the two limits of a group, with nothing standing
in for other code: 0 and less are no limit, equal is full, `bIsInfinite` skips both. It needs no game files:

```bash
clang++ -std=c++17 -w -Iinclude -o /tmp/spawn_limits docs/systems/spawn_limits.cpp \
  src/game/CSpawnGroupComponent/CSpawnGroupComponent_CanSpawn_b48a3.cpp && /tmp/spawn_limits
```
