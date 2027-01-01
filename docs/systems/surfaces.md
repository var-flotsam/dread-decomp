# Surfaces

What makes an edge of a collider a floor, a slope, a wall or a ceiling, what holds a mover on it, and what a surface's
material does, from the code of 2.1.0. Colliders, their masks and their files are in [`colliders.md`](colliders.md). The
marks (**proven**, **default**, **unresolved**) are defined in [`README.md`](README.md). Lengths are game units, y
points up. "Samus" is `src/game/UnkTU1501/UnkTU1501_`, "Ball" is `src/game/UnkTU1428/UnkTU1428_`, "Slide" is
`src/game/CSamusFloorSlideMovementState/CParams/CParams_`, "CM" is `src/game/CMovementComponent/CMovementComponent_` and
"EM" is `src/game/CEnemyMovement/CEnemyMovement_`.

Code this page touches that isn't proved, so what rests on it is marked unresolved: the draft `fn_710092b970` (a melee
hit).

## In short

- **There is no single definition of a floor.** Each mover, and often each step of one mover, has its own number.
- **45° is a case of its own**: the code asks whether a floor is at 45°, within 0.001 rad, not whether it is steep. A
  floor at 44° or 46° isn't that. Build a 45° slope exactly.
- **A short 45° slope doesn't hold Samus.** Where the slope is less than 100.001 wide she slides off it.
- **Nearly every other slope up to 72.5° is a floor** to Samus and, by default, to enemies.
- **Two of the 16 materials change a movement in the code found:** `OIL` stops wall jumps, and `OIL` and `END_WORLD`
  decide how the morph ball holds a surface.

## The two normals

A hit holds two (**proven**: `fn_710012bcd0`, `src/game/malloc/malloc_SweepSegment_l12bcd0.cpp`, for a point and an
edge):

- **N**, at +0x2c, is the surface's own and points out of it. Straight up is a flat floor. For a swept box near an
  edge's end it is straight up, down, left or right, whatever the edge's slope.
- **I**, at +0x20, belongs to who asks. For a segment it is the way the segment goes; the floor probe replaces it with N
  turned round, so it points into the surface (`fn_7100977e50`, `src/game/CCharacterMovement.cpp`). For a swept box it
  is N turned round. For a swept circle it points from its middle to where it touches, which is N turned round except at
  the end of an edge (**proven**: `fn_710012ce70`, `fn_710012f260`, both `src/game/malloc/`; `fn_7100d53a50`,
  `src/game/UnkTU2509/`).

The angles below are from a flat floor: 0° floor, 90° wall, 180° ceiling. "Up to" includes the limit; "over" and "under"
don't.

## Limits

**Every mover**, when it takes a floor (**proven**: `fn_71010d1204`, CM `Motion_ovb0048.cpp`; "Check"). It tests N, and
sets two answers that others read:

| Floor | "at 45" | "sloped" |
|---|---|---|
| up to 11.25° (0.19634955 rad) | no | no |
| over 11.25° and under 45° (0.7853982 rad) | no; yes from 0.001 rad below 45° | yes |
| 45° | yes, to 0.001 rad above | no |
| steeper | no | no |
| a circle, whatever its normal | no | no |

It refuses no angle: whether something is a floor is decided before, by the rows below.

| Who, and what for | Limit in the code | In degrees | Tests | Mark | Function, file |
|---|---|---|---|---|---|
| **Samus**, sweep: the contact she may stand on | dot(-down, I) ≤ -0.3, down is (0, -1, 0) | floor to 72.54 | I | proven | `fn_7100d4d054`, `src/game/UnkTU2508/UnkTU2508_MoveAndCollide_ld4d054.cpp`; the number: `fn_71009e87d0`, Samus `Sweep_l9e87d0.cpp` |
| Samus, probe below her | dot(down, N) ≤ -0.3 | floor to 72.54 | N | proven | `fn_71009e5330`, Samus `Ground_l9e5330.cpp`; `fn_7100977e50` |
| Samus, a 45° floor that doesn't hold her | within 0.001 rad of 0.7853982, and under 100.001 wide | 45 | N | proven | `fn_71009e6684`, Samus `LedgeProbe_l9e6684.cpp` |
| Samus, in the air | N.y > 0 and \|N.x\| within 0.001 of N.y, for every surface she touches | 45 | N | proven | `fn_71009e5330` |
| Samus, pushed off a corner, when her probe finds no floor: sideways at `fImpulseOnPushOutOfCorner` (200, default) or more | the sweep's floor contact, or else one with I.y > -0.3 and < -0.15; only in a move's last step, with the step's +0x14 at 0, and with its upward speed at +0x24 at most 20 or N at 45°, to 0.001 rad | to 72.54 with a floor contact; else over 72.54, under 81.37 | I; N | proven | `fn_71009e6454`, Samus `SlopeSide_l9e6454.cpp` |
| Samus, a ceiling: takes away one of the step's velocities (+0x14) | I.y > 0.1 | over 95.74 | I | proven | `fn_71009e4988`, Samus `HitSurface_l9e4988.cpp` |
| Samus, a wall: the hit is kept as hers | \|N.x\| > 0.9 | over 64.16, under 115.84 | N | proven | `fn_71009e4988` |
| Samus in the air (+0xf9), a floor too steep to steer up: for 0.05 her steering towards it does nothing | N.y > 0.001 and \|N.x\| > 0.85 | over 58.21, under 89.94 | N | proven | `fn_71009e4988`; `fn_7100989c80`, `src/game/CSamusAirMovementState/CParams/CParams_Steer_l989c80.cpp` |
| Samus, a wall to jump from | N.y within 0.1 of 0, at two contacts or more | 84.26 to 95.74 | N | proven | `fn_7100989ef0`, `src/game/CSamusAirMovementState/CParams/CParams_CheckWallJump_l989ef0.cpp` |
| **Floor slide**, the next floor | turns by over 0.1 rad from the present one, and is under 1.6707964 rad from the way she faces | over 5.73; rises by under 5.73 | N of both | proven | `fn_71009933dc`, Slide `ProbeSlope_l9933dc.cpp` |
| Floor slide, onto or off a 45° slope | the turn is 0.78539819 rad, 0.1 either way | 39.27 to 50.73 | N of both | proven | `fn_71009933dc` |
| Floor slide, off any other slope | \|N.x\| ≤ 0.1 | to 5.74 | N | proven | `fn_71009933dc` |
| Floor slide, the wall that ends it | \|N.x\| > 0.98 and N.y ≥ -0.02, with a floor before it | over 78.52, to 91.15 | N | proven | `fn_7100995690`, Slide `FindEndWall_l995690.cpp` |
| **Magnet**: a wall, a flat ceiling, a 45° ceiling | [`spider-magnet.md`](spider-magnet.md), "Attach" | | | | |
| **Morph ball**, sweep and probe | the same dot ≤ `fMaxYCollisionNormalToBeFloor` of its definition (-0.3, default); in modes 2 to 5 ≤ the definition's +0x98 (1.0, set by its constructor and in no class description: `include/reflected/CCharClassMorphBallMovement.h`) | floor to 72.54; any | I in the sweep, N in the probe | proven | `fn_710094dcd0`, `src/lifted/lifted_094.cpp`; `fn_710094e2f0`, Ball `Contact_l94e2f0.cpp` |
| Morph ball, a slope that pulls it | "at 45", or over 0.7853982 and under 1.5707964 rad | 45, or over 45 and under 90 | N | proven | `fn_71009438e8`, Ball `CanTurn_l9438e8.cpp` |
| **An enemy**, sweep | the same dot ≤ `fMaxYCollisionNormalToBeFloor` (-0.3, default) | floor to 72.54 | I | proven | `fn_7100977620`, `src/lifted/lifted_097.cpp`; `fn_7100d4d054` |
| An enemy, probe that keeps it up | dot(down, N) ≤ -0.3, whatever its definition says | floor to 72.54 | N | proven | `fn_71010cb540`, EM `Ground_l0cb540.cpp` |
| An enemy, a wall | \|N.y\| < 0.4 | over 66.42, under 113.58 | N | proven | `fn_71010cb304`, EM `Core_ovb0013.cpp` |
| **An actor put on the floor** | I.y < -0.2 | see below | I | proven | `fn_71010d15d0`, CM `GroundProbe_l0d15d0.cpp` |

- **One edge can be two things.** From 64.16° to 72.54° it is both a floor and a wall to Samus, and from 66.42° to
  72.54° to an enemy.
- **"Down"** is (0, -1, 0) for Samus and by default for an enemy (slot 0x1a8). The ball's probe with a
  contact goes into the surface at its +0x128, if there is one, in mode 3, and in modes 2, 4 and 5 unless the time at
  +0x2520 runs; else, and without a contact, it goes straight down (**proven**: `fn_710094e2f0`).
- **Of several contacts** a sweep takes as floor the nearest in the steps before a move's last, if its slope passes, and
  in the last step the one that faces "up" most of those that pass. Samus and the ball have 3 steps, an enemy
  `iNumScenarioCollisionSteps` (2, default) (**proven**: `fn_7100d4d054`, `fn_7100d4c198`, both `src/game/UnkTU2508/`).
  Samus and enemies then drop it if its point lies outside the body's width; the ball doesn't (**proven**).
- **The placing probe** is a segment straight down, whose I is its own way, so its limit lets any edge through that the
  segment hits (**proven**: `fn_710012bcd0`, `fn_7100d53a50`).
- **Circles:** a floor that is a circle never counts as 45° or sloped, but the rows above still test its normal.
- **Some states come first:** neither the push off a corner nor the 45° rules below run for Samus in movement state 13
  (the Spider Magnet's), while her object at +0x35d0 is in its state 2, or in movement state 5 while that object is in
  its state 3 and the one at +0x3c30 in 2 or 3 (**proven**: `fn_71009e5330`; `fn_710099cbe8`,
  `src/lifted/lifted_099.cpp`; `fn_710097e3f4`, `src/lifted/lifted_097.cpp`).
- **Not looked at:** the Shinespark's own limits. `fSlopeToSpeedBoosterTransitionAngleMin` and `...Max` are 0.43633232
  and 0.7853982 rad (25° and 45°, **default**: `src/reflection/CAbilityShinespark.cpp`).

## Which side is solid

- **The front of an edge** is to the left of the way from its first point to its second, and only the front stops a
  mover: [`colliders.md`](colliders.md), "Edges". So a floor is listed left to right, a ceiling right to left, the wall
  on the right of a room upwards and the one on its left downwards.
- **`bOutwardsNormal`**, set by code only, turns the points of a closed polygon round and so swaps its solid side.
  **`bIsSolid`**, set by code only, changes no floor or wall: it matters to overlaps alone, for a shape wholly inside a
  polygon (both: the same page).
- **Shapes that only touch, turned boxes and pairs that never overlap:** [`colliders.md`](colliders.md), "Who meets
  whom". One case more: an upright edge that lies along the side of a box doesn't meet it (**proven**: `fn_7100128510`,
  `src/engine/SystemStartup.cpp`: the place along the edge is divided by its width, 0).

## Standing and leaving

| | Samus | An enemy | The morph ball |
|---|---|---|---|
| How far below the feet a floor is looked for | 20, plus `fExtraDistance` of a `CCharClassCheckFloorHitExtraDistanceTrack`; 0.001 while she falls; 10 more in movement state 3 | `fSupportedOnFloorTolerance` (65, default); not at all while it falls | 20 with a contact, not at all if it holds a surface already; 40 without a contact, but not while it falls or in modes 2, 4 and 5 |
| What lands it | that probe, if she isn't moving away from the floor and her body has room; or the animation's own rules | only a contact of its sweep | a contact: in mode 1 it ends the fall at once; but it stands only if the probe then finds a floor or it holds a surface already |
| What keeps it up | the probe hits, and the floor holds her ("Limits") | the probe hits and its +0x1c10 is set, as it is when made; or a `CCharClassIgnoreRelocateInPathTrack` plays. None of this runs during a `CCharClassFlyingTrack` | the probe hits, or it holds a surface already |
| Mark | proven | proven | proven |
| Function | `fn_71009e5330` | `fn_71010cb540` | `fn_710094e2f0` |

- **The probe is one line** under the middle of the body, and takes the nearest hit. Samus's starts at most 20 above her
  feet, the others' halfway up. If that one is too steep, no other is tried (**proven**: `fn_7100977e50`). So the floor
  must be under the middle, or the sweep must have a contact.
- **The probe doesn't pull a mover down.** It only says "still standing", with a gap of up to its length. A step down
  longer than that makes it fall (**proven** for the three functions above). One thing found does put Samus down: while
  a `CCharClassSetOnFloorTrack` plays and she stands, her collider is moved down until it meets something, from 5 above
  her place and by up to 200 (**proven**: `fn_71009e5330`; `fn_71009e0ec8`, Samus `CastDown_l9e0ec8.cpp`).
- **An animation's own motion** follows a slope only while a `CCharClassProjectDisplacementOnFloorTrack` plays: `bX` and
  `bY` say which part of it is turned along the floor (**proven**: `fn_71010d23c4`, CM `AddMotion_l0d2118.cpp`).
- **Gravity** pulls straight down, not along the slope, and not while a `CCharClassFlyingTrack` plays (**proven**:
  `fn_71010d17c0`, CM `Motion_ovb0048.cpp`). For a ball on a surface the part along the surface is taken away, so
  gravity doesn't roll it down; the pull below does (**proven**: `fn_7100945008`, Ball `BallGravity_l945008.cpp`;
  `fn_7100942550`, Ball `Step_l942550.cpp`).
- **What a motion loses** when it meets a surface: the move's two velocities lose what goes into it, by I. If N points
  down they also lose (1 + N.y) / 2 of the rest: nothing at a flat ceiling, nearly half at a wall that barely overhangs.
  In a move's last step they become 0 if an earlier contact pushes against this one; for an enemy with
  `bOnLastCollisionStepHitResetTickVelocities` (false, default) instead at any surface that it didn't already reach into
  (**proven**: `fn_710097762c`, `src/game/CCharacterMovement/`). A body that already reaches into a surface is pushed
  out within the step (**proven**: `fn_7100d4d924`).
- **The velocity that is kept** loses what goes into the surface too (**proven**: `fn_71009778e8`, `fn_71009e4988`). At
  the edge of a corner Samus loses only the upright part beyond one step of gravity, and that only on a floor or when
  her own speed sideways goes into the surface.
- **The edge of a corner** is where the surface ends ahead of her at an upright or level edge, and her body's side is
  within +0x37c of that end; or where her only contact, on a level or upright surface, is under 0.5 from her side
  (**proven**: `fn_71010d8854`, `src/game/UnkTU2689/UnkTU2689_TouchesSide_l0d8854.cpp`; `fn_71010d87a0`). What +0x37c is
  worth: **unresolved**.

**A 45° slope and Samus** (**proven**: `fn_71009e6684`, `fn_71009e5330`). The floor doesn't hold her when all of these
hold. Her speed sideways becomes N.x times 600 (`fImpulseOnIgnoredSlopeSupport`, default), downhill, and her speed down
at least 600; and she falls:

- it is at 45°, or the floor she took last was, and it belongs to a `POLYCOLLECTION2D`;
- no grapple track and no `CCharClassIgnoreFloorSlide45Track` plays, she isn't in movement state 3, and the player isn't
  in the state that `fn_7100df5874` tells;
- its collider's `bShouldIgnoreSlopeSupport` is set, **or** the slope is under 100.001 wide. The width is measured
  sideways, over this edge and those that follow it on either side while their normals stay within 25.8° of its own
  (`fn_71001182bc`, `src/game/UnkTU108/UnkTU108_ProbeAlong_l1182bc.cpp`).

In the air, but in movement state 3, the same push comes without the other tests, when every surface she touches is at
45°.

The two settings belong to an actor's `CCharClassCollisionComponent`, so a room's own collider can't have them:

| Setting | What it does | Mark | Function, file |
|---|---|---|---|
| `bShouldIgnoreSlopeSupport` (+0xc8, false) | no 45° edge of the actor's polygons holds Samus, however wide. No other use found | proven; false: default | `fn_71009e6684` |
| `bForceSlopeDirectionOnFloorHit` (+0xc9, false) | when the ball is pulled by a slope of the actor and touches the upper end of its edge, the pull goes the way the actor faces, not the way of N. An E.M.M.I. acts so without it. No other use found | proven; false: default | `fn_7100944ca0`, Ball `BallPush_l944ca0.cpp` |

**The ball on a slope** of 45° up to under 90° is pulled downhill while it doesn't fall, unless a
`CCharClassIgnoreFloorSlide45Track` plays or the player is in a state that `fn_7100df5874` or `fn_7100df5a4c` tells,
harder with time: from `fSlopeMinImpulse` (5000) to `fSlopeMaxImpulse` (10000) over `fSlopeTimeToAccelerate` (1.0)
(**proven**: `fn_71009438e8`, `fn_7100942550`, `fn_7100944ca0`; the numbers: default).

## Materials

`EColMat`: `Invalid` -1, `DEFAULT` 0, `SCENARIO_GENERIC` 1, `FLESH_GENERIC` 2, `DAMAGE_BLOCKED` 3, `METAL` 4, `ENERGY`
5, `DIRT` 6, `ROCK` 7, `ICE` 8, `UNDER_WATER` 9, `UNDER_WATER_SP` 10, `MID_WATER` 11, `MID_WATER_SP` 12, `PUDDLE` 13,
`OIL` 14, `END_WORLD` 15 (**proven**: `data/reflection_enum_values.csv`).

| How a surface gets one | Mark | Function, file |
|---|---|---|
| in a file, each point of a `POLYCOLLECTION2D` has the material of the edge that starts there | proven | `fn_7100d62ec0`, `src/game/logic/collision/CPolygonCollectionShape/CPolygonCollectionShape_Load_ld62ec0.cpp` |
| an actor's collider: the one that `mExplicitCollisionMaterials` gives for the collider's name, else `eDefaultCollisionMaterial` | proven | `fn_710079a8b8`, `src/game/CCharClassCollisionComponent/CCharClassCollisionComponent_Lookup_l79a8b8.cpp` |
| it goes over every edge of the collider's polygons, **unless it is `DEFAULT`: then the file's own stay** | proven | `fn_7100d63604`, `src/game/logic/collision/CPolygonCollectionShape/CPolygonCollectionShape_SetMode_b46.cpp` |

A query puts the material into the hit, at +0x40, but only for a hit that says which edge it was; otherwise it is 0
(**proven**: `fn_7100d597b4`, `src/game/UnkTU2510/UnkTU2510_Collision_ovb0175.cpp`).

| Who reads it | What depends on it | Mark | Function, file |
|---|---|---|---|
| Samus in the air | **`OIL` beside her takes the wall jump away**: she forgets the wall. A jump there plays an effect and a sound | proven | `fn_7100989ef0`; `fn_710098b7e8`, `src/game/CSamusAirMovementState/CParams/CParams_JumpInAir_l98b7e8.cpp` |
| the morph ball, of a surface it hits | **`END_WORLD`**, but in mode 1: in modes 2, 4 and 5 its next contact stops it and locks an input for a time. `OIL` picks another effect | proven | `fn_710094de1c`, Ball `Impact_l94de1c.cpp`; `fn_710094e2f0` |
| the morph ball, of the edge it holds (its +0x2480) | **`OIL` and `END_WORLD`**: only on these does `fn_7100946a9c` put it in mode 2 (N.y ≥ 0.7) or 4 (N.y ≥ -0.01). In modes 2, 4 and 5 it is pushed straight down. If the hit at +0x178 has N.y > 0.7: at 15000 on these two, while others put it in mode 2. Else, with the input along its way: at 25000 on these, while others put it in mode 2; against its way: at 15000 on all; without input: at 15000 on these, at 5000 on others. When a contact stops it on `OIL` that doesn't face down, it is thrown down at 400 | proven; whether the ball ever gets into modes 2 to 5: unresolved, see "Unresolved" | `fn_7100946a9c`, Ball `ChooseMode_l946a9c.cpp`; `fn_7100943f3c`, Ball `TrackEdge_l943f3c.cpp`; `fn_71009453a0`, Ball `Drive_l9453a0.cpp`; `fn_710094e2f0` |
| `CCollisionMaterialCacheComponent`, the Grapple Beam | effects and sounds | proven | `fn_7100798e98`, `src/game/CCollisionMaterialCacheComponent/`; `fn_710081bcd0`, `src/game/CGrappleBeamComponent/` |
| projectiles, for the gun that shot them | which sound the hit plays, for every gun: the two that do more there don't look at the material | proven | `fn_7100ac5b8c`, `src/game/CProjectileMovement/`; `fn_7100836340`, `src/game/CGun/CGun_Sound_A5_b66.cpp`; `fn_7100ed659c`, `src/game/CShotManager/`; `fn_7100853c14`, `src/game/CPowerBeamGun/`; `fn_7100867ee0`, `src/lifted/lifted_086.cpp` |
| a melee hit on an actor | `METAL` picks other events for its animation or sound | unresolved: draft `fn_710092b970` | |

No other use was found. That comes from two searches of the sources and the drafts, for what reads a hit's +0x40, a
shape's material (slot 0x90) or a copy of either, not from reading everything. So that `ICE` isn't slippery and `PUDDLE`
doesn't slow is **unresolved**: no code that does it was found.

## What an authored surface needs

| Setting | Why | Without it |
|---|---|---|
| points in the order that puts the open side to the left | `fn_7100125e78`, `src/game/malloc/fn_7100125e78.cpp` | movers go through it from the open side |
| a kind the mover asks for, and the byte **on** | [`colliders.md`](colliders.md), "Masks" | they go through it from both sides |
| a floor no steeper than 72.54° | the rows with -0.3 | nobody stands on it |
| a slope either at exactly 45° or clearly off it | "at 45" is 0.001 rad wide | at 45.1° the code that asks for a 45° slope doesn't see one |
| a 45° slope 100.001 wide or more | `fn_71009e6684` | Samus slides off |
| the parts of a 45° slope in one polygon, one after the other | the width is measured along one polygon | each part counts alone |
| a wall for wall jumps within 5.74° of upright, not `OIL` | `fn_7100989ef0` | no wall jump |
| a floor for an enemy without steps deeper than its tolerance | `fn_71010cb540` | it falls |
| the material on each edge; for an actor `DEFAULT` in its definition, to keep the file's | `fn_7100d63604` | the definition's goes over all of them |

## Unresolved

- Whether the ball ever holds a surface. Modes 2, 4 and 5 run at `fSpiderRunningSpeedX` (350, default) and mode 3 at
  `fSpiderImpulseSpeedX` (4000, default) (**proven**: `fn_71009403c4`, Ball `SpeedLimit_l9403c4.cpp`). They need the
  byte +0x2538, and no code that turns it on was found: search of `src/` and `drafts/` for the offset.
- The rules of Samus's movement modes that answer a contact themselves (slots 0x80 and 0x88 of the mode).
- Which limits, tolerances and materials the game's own files use: in the data.

## Check

[`surface_slopes.cpp`](surface_slopes.cpp) runs the game's code for "at 45" and "sloped" on a PC, without game files,
with one function and the objects around it stood in for, and fails when this table is wrong:

| Degrees | 0 | 11.2 | 11.3 | 44.9 | 44.96 | 45.04 | 45.1 | 90 |
|---|---|---|---|---|---|---|---|---|
| sloped | no | no | yes | yes | yes | no | no | no |
| at 45 | no | no | no | no | yes | yes | no | no |

From the repository's root:

```
clang++ -std=c++17 -w -Iinclude -ffunction-sections -Wl,--gc-sections -o /tmp/slopes \
  docs/systems/surface_slopes.cpp src/game/CMovementComponent/CMovementComponent_Motion_ovb0048.cpp && /tmp/slopes
```
