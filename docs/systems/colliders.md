# Colliders

What a collider is, how it gets from a file into the world, what switches it, and which colliders meet, from the code
of 2.1.0. What makes an edge a floor or a wall, standing on it, materials, and what an authored surface needs will be
`surfaces.md`. The marks (**proven**, **default**, **unresolved**) are defined in [`README.md`](README.md). Lengths
are game units. "CC" is `src/game/CCollisionComponent/`, with `CCollisionComponent_` left out of its file names; "LC" is
`src/game/logic/collision/`; "2510" and other numbers are `src/game/UnkTU2510/` and so on, with `UnkTU2510_` left out;
"L086" is `src/lifted/lifted_086.cpp`. "Kinds" are the bits of a collider's mask, "Masks" below.

## In short

- **Three things decide whether a query can find a collider:** its component is registered with the world, its own
  switch is on, and it shares at least one kind with the query. One that doesn't move must also be in the list the query
  looks through, see "Selection". The query alone chooses: what kind the asking body itself has doesn't matter.
- **For solid ground use `GENERIC`.** Enemies move against `GENERIC` and `AI`, Samus and the morph ball against
  `GENERIC` and `PLAYER_COLLISIONS`.
- **An edge is solid from one side for anything that moves into it.** The open side is to the left of the direction in
  which the file lists its two points: a floor runs left to right, a ceiling right to left.
- **Nothing checks a collision file.** A wrong shape name makes the reader misread all that follows it.
- **The track that ignores masks stops messages between colliders.** Nothing found makes a wall passable with it.

## Types

| Type | What it is | Mark | Function, file |
|---|---|---|---|
| `CBroadphaseObject` | the base of a collider and a group: name +0x20, owner +0x10, "moves" +0x28, box +0x40, kinds +0x64, **on** +0x6a (off when made), "swept" +0x6b | proven | `fn_7100d357d8`, LC `CBroadphaseObject/CBroadphaseObject_Ctor_ld357d8.cpp` |
| `CCollider` (0x188) | one shape (+0x158) and up to four groups it belongs to (+0x168) | proven | `fn_7100d36624`, L0d3 |
| `CColliderGroup` (0x330) | a list of colliders (count +0x124, from +0x128); no shape of its own | proven | `fn_7100d45754`, L0d4 |
| `CShape` | the base of the seven shapes: transform +0x8, material +0x94, `bIsSolid` +0x98; its virtual at +0x18 gives the type, a bit | proven | `fn_7100d6bfd8`, L0d6 |
| `CCollisionComponent` (0x130) | an actor's colliders: records +0x48, groups +0x70, registered +0xc8, follows +0xc9 | proven | `fn_710086068c`, CC `Records_ovb0107.cpp` |
| `CCharClassCollisionComponent` | its definition: the file's path +0x58, follows +0x88, moves +0x89, then the five fields of the reflection | proven | `CCharClassCollisionComponent_ReadFromFile`, `src/game/CCharClassCollisionComponent/CCharClassCollisionComponent_b36.cpp`; `src/reflection/CCharClassCollisionComponent.cpp` |
| a record (0x30) | one collider of a file: name, label +0x8, node +0x10, the file's kinds +0x20, collider +0x28 | proven | `include/game/UnkCollisionRecord.h` |
| the world | the scenario's object at +0x820: a tree of the colliders that move, and ten lists of the others | proven | `fn_71011a1174`, `src/lifted/lifted_11a.cpp` |
| a hit (0x48) | the collider +0x0, the asking one +0x8, polygon and edge +0x10, point +0x14, two normals +0x20 and +0x2c, how far along the way (0 to 1) +0x38, which of these are set +0x3c, material +0x40 | proven | `fn_7100d597b4`, 2510 `Collision_ovb0175.cpp` |

## The file

The same reader takes a room's camera bounds (`.bmscc`), a scenario's level colliders (`.bmscd`) and an actor's own
file, whose path is in its definition (**proven**: `fn_7100860830`, CC `LoadRecords_l860830.cpp`; its callers:
`CSubAreaManager_LoadColliders`, `src/game/CSubAreaManager.cpp`; `fn_71011a224c`, `src/game/CScenario.cpp`;
`fn_710086068c`). No code checks the extension of an actor's file. The path "Unassigned" loads nothing. In order:

| Part | Holds | Mark | Function, file |
|---|---|---|---|
| start | 8 bytes that are skipped, so nothing checks a version here; the number of layers | proven | `fn_7100860830` |
| each layer | a name that isn't used, the number of records, the records; if the file goes on, the number of groups | proven | `fn_7100860830` |
| the groups, only for an actor's file | a name, a number, and that many names of colliders read before. For `.bmscc` and `.bmscd` the number is read but no group: above 0, it misleads the reader when another layer follows. A group is made switched on. Of several colliders with one name the first joins; an unknown name is skipped. The group has the kinds of all that join, is "swept" if one of them is, and takes "moves" from the last | proven | `fn_7100860830`; `fn_710086697c`, CC `fn_710086697c.cpp` |
| a record | name; label; node; kinds, as names with "\|" between them; a byte, **on**; a byte, **swept**; the shape's name; the shape | proven | `fn_7100d45fd8`, LC `CCollisionImporter/CCollisionImporter_ReadCollider_ld45fd8.cpp` |

- **Label:** the tracks under "Selection" find colliders by it, not by the name.
- **Node:** empty or `DC_Root`, the collider follows the actor; else the joint of the model with that name, without its
  scale. Without a model or such a joint it stays where it is (**proven**: `fn_7100862278`, CC `Records_ovb0107.cpp`).
- **Kinds:** no text is no kind, so nothing finds it. An unknown name adds nothing, without a word (**proven**:
  `fn_7100d4bc00`, 2507 `ReadShapeKinds_ld4bc00.cpp`).
- **Swept:** for messages only: it is also tested along the way it has come since its last place (**proven**:
  `fn_7100d498fc`, 2506 `TestPair_ld498fc.cpp`).
- **Moves** isn't in the file: the bounds of a `.bmscc` get true, a level collider false, an actor's the definition's
  +0x89 (**proven**: the three callers).

**Shapes.** The reader knows seven names (**proven**: `fn_7100d462b4`, LC `UnkShapeFactory.cpp`). An unknown one gives a
collider without a shape and reads nothing more, so the next record starts in the wrong place; an actor's file then uses
the missing shape without a test (`fn_710086068c`). Each shape but `SEGMENT2D` first reads an offset x, y, z from its
node (`fn_7100d6c288`, LC `CShape/CShape_ReadTranslate_b46.cpp`), then (**proven**):

| Name | Type | Reads | Function, file |
|---|---|---|---|
| `SEGMENT2D` | 0x1 | start x, y; end x, y; no offset before them | `fn_7100d69428`, LC `UnkUnit2517/UnkUnit2517_Load_A6_b72.cpp` |
| `CIRCLE` | 0x2 | radius | `fn_7100d61778`, L0d6 |
| `AABOX2D` | 0x4 | width, height; the offset is its middle | `fn_7100d5e2f0`, LC `CAABoxShape2D/CAABoxShape2D_Read_ovb0074.cpp` |
| `CAPSULE2D` | 0x8 | radius, then the whole length, of which half is kept | `CCapsuleShape2D_ReadFromFile`, LC `CCapsuleShape2D/CCapsuleShape2D_Read_ovb0015.cpp` |
| `POLYCOLLECTION2D` | 0x10 | the number of polygons; for each: number of points, a float, the points (x, y, material of the edge that starts there), a byte **closed**, its box; the box of all; a byte, and if set a search tree | `fn_7100d62e3c`, `CPolygonCollectionShape_Read.cpp`, and `fn_7100d62ec0`, `CPolygonCollectionShape_Load_ld62ec0.cpp`, both LC `CPolygonCollectionShape/` |
| `COMPOUND2D` | 0x20 | a number, then that many shapes with their names. There is room for four, and nothing checks it: a fifth overwrites memory. It takes no `POLYCOLLECTION2D` | `fn_7100d61e94`, `src/game/UnkTU2514/UnkTU2514_Load_ld61e94.cpp` |
| `OBOX2D` | 0x40 | angle in degrees, width, height | `COBoxShape2D_ReadFromRntFile`, LC `COBoxShape2D/` |

The boxes are taken as written, never worked out again on loading. An open polygon has no edge from its last point to
the first. The polygon's float was found only in the z of a contact: half of it is added for a segment (`fn_7100d52fcc`,
2509 `SegmentVsPolygons_ld52fcc.cpp`), and it is the z of a polygon inside another (`fn_7100d64750`,
`CPolygonCollectionShape_Collection_ld64750.cpp` beside the loader) (**proven**).

## Masks

The names and bits are **proven** by `fn_7100d4bc00`; `ALL` is all 31, 0x7fffffff. The functions named ask for the bit
by number (**proven**); a bit can also be asked for by name in data files, which this can't show. For the bits with
"none found", all calls of the world's queries and all tests of a collider's kinds in `src/` and `drafts/` were
searched, and the constants in `src/lifted/`.

| Bit | Name | Who asks for it, and what for |
|---|---|---|
| 0 | `GENERIC` | every mover, and most lines of sight; see below |
| 1 | `AI` | enemies' movement; E.M.M.I. sight (`fn_7100572908`, `src/game/UnkTU816/`) |
| 2 | `CAMERA_RED` | the camera's bounds, see [`rooms.md`](rooms.md); a boss camera's free space (`fn_710074fa64`, `src/game/CBossCameraCtrl/`) |
| 3 | `PLAYER_COLLISIONS` | Samus's and the morph ball's movement |
| 4 | `CHARACTER_PLAYER` | an enemy's body meeting Samus's (`fn_71010cb9c0`, `src/game/CEnemyMovement/`); triggers learn of her by it, in messages with bit 16 |
| 5 | `HITTABLE_PLAYER` | what sees or hits her: the E.M.M.I. cone (`fn_7100573a60`, `src/game/UnkTU818/`) |
| 6 | `CHARACTER_ENEMY` | Samus's movement, against enemies' bodies |
| 7 | `HITTABLE_ENEMY` | shots, with bit 12; a place for an X parasite (`fn_71006e9798`, `src/game/UnkTU1102/`) |
| 8 | `DAMAGE` | what deals damage: the melee attack (`fn_710092b738`, `src/game/CMeleeComponent/`) |
| 9 | `CHARACTER_FROZEN` | Samus's and the ball's movement and floor, so she can stand on it; the ball in one mode damages it (`fn_710094cad8`, `src/game/UnkTU1428/`). That frozen enemies have it: only the name says so |
| 10 | `HITTABLE_PROP` | shots and enemies' probes; the magnet husk (`fn_7100925698`, `src/game/CMagnetSurfaceHuskComponent_A5_b62.cpp`) |
| 11 | `GRAPPLE_HELPER` | the Grapple Beam's line (`fn_7100819e90`, `src/game/CGrappleBeamComponent/`) |
| 12 | `HITTABLE_ENEMY_NO_AUTOAIM` | shots; every query found asks for it together with bit 7. When the gun's aim takes its point from a central unit, a line that meets this first doesn't reach the target (`fn_71003523bc`, `src/game/UnkTU437/`) |
| 13 | `BREAKABLE_TILE_BLOCKER` | a broken tile doesn't come back into it; a tile of type 7 does for some actors (`fn_7100c9e2a8`, `src/game/CBreakableTileGroup.cpp`); a door doesn't close on it (`fn_71008d4e14`, `src/game/UnkTU1376/`) |
| 14 | `LISTENER` | none found |
| 15 | `ROTATING` | the morph ball changes its mode on such a floor (`fn_710094e2f0`, `src/game/UnkTU1428/`) |
| 16 | `PLAYER_TRIGGER` | triggers, in messages with bit 4 (`fn_71008656d8`, CC `AddMaskItem_l8656d8.cpp`); the Shinespark's probe (`fn_7100329458`, `src/game/CAbilityShinespark/`) |
| 17 | `MAGNET_SURFACE` | the Spider Magnet, see [`spider-magnet.md`](spider-magnet.md) |
| 18 | `BREAKABLE_TILE_DESTROYER` | messages between it and bit 19, for the E.M.M.I. (`fn_710056a5fc`, `src/lifted/lifted_056.cpp`) |
| 19 | `HITTABLE_BREAKABLE_TILE` | shots; a missile's tiles (`fn_7100abb000`, `src/game/CMissileMovement/`) |
| 20 | `FLOOR_SLIDE_TUNNEL` | Samus can't stand up out of a slide in it (`fn_7100994570`, `src/game/CSamusFloorSlideMovementState/CParams/`); an E.M.M.I. has it on colliders of its own, see [`emmi.md`](emmi.md); as bit 27 |
| 21 | `NO_RUN_NEAR_WALL` | no animation of running up to this wall (`fn_71009ed9bc`, `src/game/UnkTU1501/`) |
| 22 | `DAMAGE_ENEMY_TO_ENEMY` | messages between it and bit 7, for the E.M.M.I. (`fn_710056a5fc`) |
| 23 | `MULTILOCKON` | what the multiple lock-on can take (`fn_710031acdc`, `src/game/CAbilityMultiLockon/`) |
| 24 | `WIDEBEAM` | met by the middle of a Wide Beam shot, the side shots are fired even with a wall between them and the middle; whether they then end at once is unresolved (`fn_7100868f00`, `src/game/CWideBeamGun/`) |
| 25 | `MISSILE` | none found |
| 26 | `AVOID_SCREW_AND_SPIN` | what touches the gun's own collider is passed over (`fn_7100858818`, `src/game/CSamusGunComponent/`) |
| 27 | `FLOOR_SLIDE_TUNNEL_ALT` | an enemy's attack doesn't count on Samus while she slides (movement state 3), is the morph ball or plays a `CCharClassIgnoreDamageInFloorSlideTunnelTrack`, and touches a collider of that enemy with this bit or bit 20; a room's doesn't count. Only with `bAllowFloorSlideTunnel` of the enemy's `CCharClassAIAttackComponent` (false, default) (`fn_7101134f04`, `src/game/CAIAttackComponent/`). The E.M.M.I.'s attack doesn't ask this for her (`fn_710056a8d0`, `src/game/UnkTU812/`) |
| 28 | `DOOR_BLOCKER` | a door doesn't close on it (`fn_71008d4e14`) |
| 29 | `IGNORE_GHOST_AURA` | left out of the box round an enemy's colliders with bit 8 that the Flash Shift's trail tests first; the test of the single colliders after it doesn't leave them out (`fn_710030d92c`, `src/game/CAbilityGhostAura/`) |
| 30 | `MELEE_REACTION` | the melee attack, with bits 7 and 12 (`fn_710092b0f0`, `src/game/CMeleeComponent/`) |

**What movers ask for** (**proven**; no code was found that changes these afterwards, and no field sets them):

| Who | Body +0x3cc | Floor, and body while she can't be hurt +0x3d0 | +0x3c8 | Function, file |
|---|---|---|---|---|
| a character | bit 0 | bit 0 | bit 0 | `fn_7100975d8c`, `src/game/CCharacterMovement/CCharacterMovement_Construct_l975d8c.cpp` |
| an enemy | bits 0, 1, 4 | 0, 1 | 0, 1: its sweep | `fn_71010c7920`, `src/game/CEnemyMovement/CEnemyMovement_Core_ovb0013.cpp`; `fn_71010cb9c0`, `CEnemyMovement_MoveCollider_l0cb9c0.cpp` |
| Samus, the morph ball | 0, 3, 6, 9 | 0, 3, 9 | 0, 3 | `fn_71009df4ac`, `src/game/UnkTU1501/UnkTU1501_Ctor_l9df4ac.cpp`; `fn_710093db00`, `src/game/UnkTU1428/UnkTU1428_Ctor_l93db00.cpp` |

Samus and the ball sweep with the second column, or with the third during invulnerability and the ghost time of the
Flash Shift (`fn_71010d32b8`, `src/lifted/lifted_10d.cpp`). An enemy first makes a sweep of its own against bit 4, if it
has a collider named `CharacterPlayerCollision`, no `CCharClassIgnoreCharacterPlayerCollisionTrack` runs and Samus can
be hurt. +0x3c8 picks, in the last step of a move, which colliders push a body out that already reaches into them
(**proven**: `fn_7100d4d924`, `src/game/UnkTU2508/UnkTU2508_AddContact_ld4d924.cpp`).

## Selection

| Step | What happens | Mark | Function, file |
|---|---|---|---|
| made from the file | on or off as the file says; its kinds are remembered in the record as the default | proven | `fn_7100d45fd8` |
| made by code | always on; joins the world at once if the component is registered and active; joins again later only if its maker asked for that | proven | `fn_7100862924`, CC `CreateCollider_l862924.cpp` |
| the component becomes active | all its records are placed, and its groups, and the colliders in no group, join the world, those that are off too | proven | `fn_71008618cc`, CC `fn_71008618cc.cpp`; `fn_71008617d0`, CC `Records_ovb0107.cpp` |
| the component stops being active, with its actor or alone | they leave the world; each keeps its switch | proven | `fn_7100861a5c`, L086; `fn_7100861148`, CC `fn_7100861148.cpp` |
| the actor dies | the whole component leaves the world, if `bDisableCollidersOnDead` of its `CCharClassLifeComponent` is set (true, default) | proven | `fn_710116064c`, `src/lifted/lifted_116.cpp` |
| each update | they follow the actor or the joint only if the definition's +0x88 is set; one with no kinds isn't moved | proven | `fn_7100861af8`, CC `Update_A5_b68.cpp` |
| code switches one | +0x6a, usually for a fixed name. No Lua function for a single collider was found: only `EnableEntity` and `EnableEntityComponent` and their opposites | proven | `fn_7100d35a98`, LC `CBroadphaseObject/fn_7100d35a98.cpp` |
| the actor faces x above 0.5, or below -0.5, when it is placed | a collider **named** "Left", or "Right", loses its kinds for good and leaves the world. Nothing mirrors a shape | proven; when else it runs: unresolved | `fn_7100860c64`, CC `Orient_l860c64.cpp` |
| the level collider | [`rooms.md`](rooms.md), "What is loaded, and who holds it" | | |

- **Moving or not:** a collider that moves goes into the tree, which is built again. The others go into every one of ten
  lists that shares a kind with them, and a query looks through **only the first list that holds all its kinds**. So a
  still collider with none of the kinds in those lists is found by no query of the world and gets no messages (code that
  tests an actor's colliders directly still reaches it), and a query whose kinds aren't all in one list finds no still
  collider at all (`fn_7100d59994`, `QueryCollisionTreeForTransformedShapeOverlaps_AddActor_ld59994.cpp` in
  `src/game/QueryCollisionTreeForTransformedShapeOverlaps/`; `fn_7100d5c518`, `src/game_hi/fn_7100d5c518.cpp`). The
  lists: bits 0, 1, 3, 5, 7, 10, 11, 12, 19, 30 in one; 0, 1, 3, 4, 6, 9 in one; and one each for 8, 13, 16, 17, 20,
  27, 22 and 28 (`fn_71011a1174`). **Proven**.
- **A group** is one entry in those lists, with all the kinds of its colliders. Those that don't move are found only
  through it, so switching it off hides them; those that move are in the tree one by one as well, and stay. Each always
  needs its own switch and kinds. No rule was found that only one of a group is on (**proven**: `fn_7100d5a304`,
  `QueryCollisionTreeForTransformedShapeOverlaps_AddGroup_ld5a304.cpp` beside the last but one; `fn_7100d57d68`, LC
  `UnkCollisionWorld.cpp`; `fn_7100d4598c`, LC `CColliderGroup/CColliderGroup_Mask_ovb0066.cpp`).

**Tracks**, while an action runs. All of them need an actor with an animation:

| Track | What it does | Mark | Function, file |
|---|---|---|---|
| `CCharClassModifyColliderStateTrack` | adds the kinds of `sLayersEnabled` to the colliders **labelled** in `sCollidersEnabled`, and takes those of `sLayersDisabled` from `sCollidersDisabled`; the same twice more with "2" and "3". In that order, so "2" can put back what the first took. It never touches the switch: a collider that is off stays off. Without layers it does nothing | proven | `fn_7100861e38`, L086; `CCollisionComponent_SyncAnimationColliderTracks`, CC `Records_ovb0107.cpp` |
| the next one straight after it | starts from the file's kinds, not from what the first left; all that is added first, then all that is taken, so taking wins. It writes the result by name: with two colliders of one name both lose kinds, but only the first gains any | proven | `fn_7100861bb4`, CC `ApplyTrack_l861bb4.cpp` |
| its end | every collider of the actor gets the file's kinds back, also where other code had changed them | proven | `CCollisionComponent_SyncAnimationColliderTracks` |
| `CCharClassModifyColliderStateBaseTrack` | holds the fields; one subclass, the track above | proven | `src/reflection/CCharClassModifyColliderStateBaseTrack.cpp` |
| `CCharClassDisableCollidersTrack` | the whole component leaves the world, and joins again at the end if it was in it | proven | `CCollisionComponent_SyncAnimationColliderTracks` |
| `CCharClassIgnoreCollisionMaskTrack` | no messages from colliders with a kind of `sMasksToIgnore` and none of `sMasksToEnforce`, see below | proven | `fn_7100865d38`, CC `Filter_l865d38.cpp` |
| `CCharClassChangeCharacterColliderTrack` | the character moves with the collider **named** in `sCollider`; an unknown name leaves the usual one. No switch, no kinds change | proven | `fn_7100976468`, `src/game/CCharacterMovement/fn_7100976468.cpp` |

## Who meets whom

Two systems share the world. **Queries** answer whoever asks: movement, probes, shots. **Messages** tell two colliders
each frame that they touch. In both, `fn_7100d5761c`, `fn_7100d57d68` and `fn_7100d58ab4` (LC `UnkCollisionWorld.cpp`)
take a group apart into its colliders.

**A message**, in order. Each row is a test that must hold:

| # | Test | Mark | Function, file |
|---|---|---|---|
| 1 | the first collider is on, and has a kind that some component has asked to be told about | proven | `fn_7100d47a40`, 2506 `UpdateShapes_ld47a40.cpp` |
| 2 | the other is on, has the kind that was paired with it, isn't the same one, and the pair isn't done yet in this frame. Pairs of kinds count both ways; two colliders of one actor aren't left out | proven | `fn_7100d498fc`, 2506 `TestPair_ld498fc.cpp`; `fn_7100d49144`, 2506 `Link_ld49144.cpp` |
| 3 | they overlap; or, for a swept collider that has moved, met on the way | proven | `fn_7100d498fc`; `fn_7100d51368`, see "Overlap" below |
| 4 | each side's listeners that asked for the other's kind are told in turn, until one returns 1: **1 means "stop here"**. The caller drops the result, so the pair counts as touching all the same | proven | `fn_7100d35cfc` for a new touch, `fn_7100d35d98` for one that goes on, both LC `CBroadphaseObject/fn_7100d35cfc.cpp`; `fn_7100d498fc` |
| 5 | a component's own listener returns 1, and asks none of its filters, when either actor's track ignores the other and that other isn't exempt: by a `CCharClassCollideAgainstIgnoredCollidersTrack`, or by having a collision component but no animation | proven | `fn_7100865d38` for a new touch, `fn_7100866034` for one that goes on |
| 6 | else it asks its filters. A 1 ends only the current list of them, and the last answer is the result | proven | `fn_7100865d38` |

When a touch ends, the listener looks at the kinds of its own collider instead, and nothing is exempt (**proven**:
`fn_7100866330`, CC `Contact_l866330.cpp`, called through `fn_7100d35e34`). Of the code in `src/` and `drafts/`, only
these three filters read the ignore track, so nothing found makes a character's movement heed it.

**A query** finds a collider that is on, shares a kind, and isn't the asking one (**proven**: 2510
`Collision_ovb0175.cpp`). It visits them in the order of the tree, not by distance; whoever asks decides whether the
first, the nearest or all count, and can stop it. Asked about one collider directly, `fn_7100d57d68` and
`fn_7100d58ee4` (a segment) test neither switch nor kinds; for a group they do so for each collider in it (**proven**).

| | Overlap | Sweep | Segment |
|---|---|---|---|
| Asks | does this shape, here, touch it | does it on the way by an offset; an offset of 0 finds nothing | does a point on the way from A to B |
| Function, file | `fn_7100d5b484`; pairs: `fn_7100d51368`, `src/game/UnkCollisionContacts.cpp` | `fn_7100d5b720`, LC `UnkCollisionWorld.cpp`; pairs: `fn_7100d541c0`, `src/game_s7/fn_7100d541c0.cpp` | `fn_7100d5c518`; shapes: `fn_7100d56604`, `src/game_hi/fn_7100d56604.cpp` |
| Takes | any two but two segments, two capsules, and anything with a compound | circle with any but a compound, though a turned box that moves never meets a circle; box with segment, box, capsule and polygons; capsule with polygons; turned box with segment. The rest never meet | any shape but a compound |
| From behind an edge | meets it | doesn't | doesn't |
| Mark | proven | proven | proven |

- **A compound** meets nothing: none of the three has a case for it (**proven**: `fn_7100d51368`, `fn_7100d541c0`,
  `fn_7100d56604`).
- **One shape wholly inside another** overlaps it, polygons apart (see `bIsSolid` under "Edges"), unless the asker sets
  option bit 0. Then only outlines that cross or touch count: so a change of the camera's bounds tests
  (`fn_7100763fc0`, [`rooms.md`](rooms.md)), and Samus before she stands up (`fn_7100994570`). Messages don't set it
  (`fn_7100d47a40`) (**proven**: `fn_7100d51368`).
- **Shapes that only touch** overlap, as far as rounding lets them: a line or circle that is tangent to a circle, two
  boxes side by side, a box's side that ends on an edge (**proven**: `fn_71001271d0`, `fn_7100127720`, `fn_710012b330`,
  all `src/game/malloc/`; `fn_7100128510`, `src/engine/SystemStartup.cpp`). Two cases don't: a circle, or the round end
  of a capsule, must reach into a box that isn't turned (`fn_7100126bf0`, `src/game/malloc/`); and a segment that lies
  along an edge of a polygon doesn't meet that edge (`fn_7100d644d0`, LC `CPolygonCollectionShape.cpp`).
- **A segment that starts inside** a box, circle or capsule doesn't meet it, in a query of the world on a single
  collider (**proven**: `fn_7100d5d0bc`, 2510 `Collision_ovb0175.cpp`, asks so; `fn_7100d56604`).
- **A turned box** against a segment is reported to the asker, but the sweep's own answer stays "no hit" (**proven**:
  `fn_7100d541c0`).
- **A circle that already reaches over an edge** isn't stopped by it, nor one whose middle is on or behind its line
  (**proven**: `fn_710012f260`, `src/game/malloc/malloc_SweepCircle_l12f260.cpp`).

## Edges

- **The front of an edge** is to the left of the way from its first point to its second: the normal is that way turned a
  quarter turn anticlockwise (**proven**: `fn_7100125e78`, `src/game/malloc/fn_7100125e78.cpp`). With y up, a closed
  polygon with its points clockwise is solid inside, and one anticlockwise is open inside: a room.
- **A point is stopped only from the front**, or from on the edge, moving against its normal (**proven**:
  `fn_710012bcd0`, `src/game/malloc/malloc_SweepSegment_l12bcd0.cpp`; "Check"). `SEGMENT2D` is one edge with the same
  rule.
- **An overlap has no front:** outlines that cross meet from either side (**proven**: `fn_710012be70`,
  `src/game/malloc/fn_710012be70.cpp`; `fn_71001271d0`, `malloc_SegmentCircle_l1271d0.cpp` beside it).
- **`bOutwardsNormal`** isn't in the file. Set by code on polygons, it turns the points of each closed one clockwise
  (true) or anticlockwise (false), so it swaps the solid side; for a file only the order of the points counts. On boxes,
  circles and capsules it is only stored: no test that reads it was found (**proven**: `fn_7100d635c8`, L0d6;
  `fn_7100125338`, `src/engine/render/anim/CSkeletalAnimTree/fn_710014be78.cpp`).
- **`bIsSolid`** isn't in the file either, and is false on every shape that is loaded, whatever the reflection's default
  (true) says. It matters only for overlaps with polygons: a circle, box or capsule wholly inside a closed polygon,
  touching no edge, meets it only if the polygons have this set, as code does for some it builds. For a segment the
  polygon's points must run anticlockwise as well (**proven**: `fn_7100d5283c`, `fn_7100d5244c`, `fn_7100d52bd0`,
  `fn_7100d52fcc`, all `src/game/UnkTU2509/`; `fn_7100116de0`, `src/game/UnkTU108/`; `fn_71001247c8`,
  `src/base/spatial/CPolygonCollection2D/`). A polygon whose first point is in the shape is met either way. Two shapes
  don't ask for it: a polygon inside another closed one meets it always (**proven**: `fn_7100d64750`), and a turned box
  must cross an edge, so one wholly inside a polygon or round it doesn't meet it (**proven**: `fn_710012c580`,
  `src/engine/SystemStartup.cpp`).
- **A hit's two normals:** +0x2c is that of what was hit, +0x20 belongs to the asker. For a segment they are the edge's
  front and the way the segment goes. For a swept box +0x20 is +0x2c turned round, and near an edge's end +0x2c is
  straight up, down, left or right, not the edge's. For a swept circle +0x2c is the edge's front, and +0x20 points from
  its middle to where it touches (**proven**: `fn_710012bcd0`, `fn_710012ce70`, `fn_710012f260`, all `src/game/malloc/`;
  `fn_7100d53a50`, `src/game/UnkTU2509/`).
- **A swept box** is stopped only by an edge's front, and not by an edge that it already reaches over, moves along, or
  only passes flush with the end of. **A swept capsule** meets an edge with its straight side only when the hit is
  level, else with its upper and then its lower round end (**proven**: `fn_710012ce70`, `fn_710012f750`, both
  `src/game/malloc/`).
- **At the end of an edge** a swept shape's hit counts only if its direction lies between the normals of the two edges
  that meet there, 0.1 either way (**proven**: `fn_71001244ac`).
- **A point in a polygon** is asked in two ways, and an open polygon never holds one. One counts crossings, whatever the
  order of the points: of an upright box the left side and the bottom belong to it, the right side and the top don't.
  The other takes every point within a given distance of an edge, and else asks whether the point is in front of the
  nearest edge, so the polygon's points must run anticlockwise (**proven**: `fn_7100116de0`).

## Unresolved

- The events `CCharClassEnableCollidersEvent` and `CCharClassDisableCollidersEvent`: no code that uses them was found
  but the reflection.
- What the 8 bytes at the start are for, and which kinds, labels and tracks the game's files
  use: in the data.

## Check

[`collider_edges.cpp`](collider_edges.cpp) runs the matched code of a point against one edge on a PC, without game
files, and fails when this table is wrong:

| The edge runs | The point | |
|---|---|---|
| left to right | comes from above; starts on it and goes down | hit, normal up |
| left to right | comes from below; goes along it; stops short; passes its end | no hit |
| right to left | comes from below | hit, normal down |
| right to left | comes from above | no hit |

From the repository's root:

```
clang++ -std=c++17 -w -Iinclude -o /tmp/edges docs/systems/collider_edges.cpp \
  src/game/malloc/malloc_SweepSegment_l12bcd0.cpp && /tmp/edges
```
