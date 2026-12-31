# Spider Magnet

How Samus holds, moves along and leaves a magnetic wall or ceiling, in 2.1.0. The marks (**proven**,
**default**, **observed**, **unresolved**) are defined in [`README.md`](README.md). Lengths are game units, y points up, angles are
in degrees. Files without a folder are in `src/game/CSamusMagnetGloveMovementState/CParams/`, and `CParams_` is left
out of their names.

Three functions hold most of the state: `fn_71009a9cdc` enters it (`Enter_l9a9cdc.cpp`), `fn_71009aaa98` updates it
(`Update_l9aaa98.cpp`), and `fn_71009ab50c` is the movement step, which reads the stick and calls the functions of
"Move" (`StepOnSurface_l9ab50c.cpp`). A row is marked by the functions it names.

## In short

```
             stick into the surface, or grapple
   AIR ------------------------------------------> HOLD (wall, ceiling or 45 degree ceiling)
    ^                                                |  ^
    |  fall: hang2fall, magnetceiling2fall           |  | the turn's animation fires its "completed" event
    |  jump: walljump, spinjumpinit                  v  |
    +------------------------------------------- end of the edge: TURN onto the next one,
                                                 or stay, fall or go to the ledge hang
```

- She holds an **edge** of a collider marked as a magnet surface, never a floor and never a slope that faces up.
- She turns wall to ceiling, ceiling to wall, and either to or from a sloped ceiling. Never wall to wall.
- **There is no climbing speed in the code**: a step is the animation's own motion, and so is the length of a turn.

## Types

| Type | What it is | Source |
|---|---|---|
| `CSamusMagnetGloveMovementState` | movement state 13; the number is proven (`fn_71009a6104`); the object is made by `fn_71009a610c` (vtable 0x7101a87520) | `src/lifted/lifted_09a.cpp`, `fn_71009a610c.cpp` |
| `CSamusMagnetGloveMovementState::CParams` | the request to enter it (0xa8 bytes, vtable 0x7101a874f0): surface kind +0x48, hang point +0x4c, direction into the surface +0x58 (straight up for a 45° ceiling), edge +0x64, entity +0x80, collider +0x88 | `FindSurface_l9a64cc.cpp` fills it |
| `ESurfaceType` | `WALL` 0, `CEILING` 1, `CEILING_45` 2 (the game's own names) | `include/reflected/`, `data/reflection_enum_values.csv` |
| `CTunableSamusMagnetGloveMovementState` | 17 tunables, "Values" below | `src/reflection/CSamusMagnetGloveMovementState_CParams.cpp` |
| `CMagnetSurfaceComponent` | a magnet surface that can be switched on and off | `src/game/CMagnetSurfaceComponent/` |
| `CMagnetSurfaceHuskComponent` | a magnet surface that breaks; it has tunables for coming back | `src/game/CMagnetSurfaceHuskComponent/` |
| `CMagnetSlidingBlockComponent`, `...WithCollisionsComponent`, `...RailComponent`, `CMagnetMovablePlatformComponent`, `CMagnetSlidingBlockCounterWeightMovablePlatformComponent`, `CHangableGrappleMagnetSlidingBlockComponent` | magnet surfaces that move | `src/game/<class>/` |

A state is chosen by the request: slot 3 of a request's vtable returns the state's number (`fn_71009a6104`: 13; air 1
`fn_7100314990`, stand 2 `fn_71003149a0`, grapple 5 `fn_710099cfb4`, ledge hang 6 `fn_7100314970`).

## Attach

From the air, all of these must hold (**proven**, but for the values marked default):

| Condition | Function, file |
|---|---|
| Samus has the item `ITEM_MAGNET_GLOVE`, isn't in the state already, and isn't in the middle of a Flash Shift (`CAbilityGhostAura` in state 3 to 6) | `fn_710098abc0`, `src/game/CSamusAirMovementState/CParams/CParams_CheckMagnetGlove_l98abc0.cpp` |
| the stick isn't at rest: the limit (0.2, default) is compared with 1 whenever the stick is pushed at all | `fn_710098abc0`; `fn_71009a6310`, `Check_ovb0082.cpp` |
| the stick points into the surface, within 40° (default). For a 45° ceiling whose part she can hold is 100 or shorter, "into" is straight up | `fn_71009a6310` |
| for the edge she just left, within 30° (default) during the first 0.5 s (default) | `fn_71009a6310` |
| for a wall, she faces it | `fn_71009a6310` |
| the collider has collision mask bit 17, "MAGNET_SURFACE", and belongs to an entity's `CCollisionComponent` | `fn_71009a64cc`, `FindSurface_l9a64cc.cpp`; the name: `src/game/UnkTU2507/UnkTU2507_ReadShapeKinds_ld4bc00.cpp` |
| the edge is a wall (\|nx\| within 0.1 of 1), a flat ceiling (ny within 0.1 of -1) or a ceiling at 45° (within 0.1 rad); anything else is refused | `fn_71009a64cc` |
| for either ceiling, she is on its open side | `fn_71009a64cc` |
| her shape fits at the hang point, and that point is on the part of the edge she can hold ("Reach along an edge"), if that part has any length | `fn_71009a64cc` |
| nothing holds back hanging: the action (`CCharClassIgnoreHangTrack`), a timer at +0x2314 of the movement that jumps off a ledge set, or a flag of the game (`fn_7100f0ca8c`) | `fn_71009ebe04`, `src/game/CSamusMovement/CSamusMovement_b47.cpp` |
| the speed booster isn't in state 6 | `fn_71009a64cc` |

- **How near:** two circles are tried, one of radius 20 and one of 1.1 times a radius that Samus carries at +0x37c.
  From the air and from a Flash Shift the first is moved up by 80 and the second by 40, constants of the original at
  0x710164b3b8 and 0x710164b3b0 (**proven**: `fn_71009a64cc`). What the radius at +0x37c is: **unresolved**.
- **At a corner** both edges are candidates: the one she is beside, else the one whose normal her movement lines up
  with more, towards or away; beside neither and at rest, she doesn't attach (**proven**: `fn_71009a64cc`).
- **Order in the air:** when a ledge is found, the magnet is tried at the ledge's hang point, and if that fails she
  takes the ledge hang (`fn_710098996c`, `src/game/CSamusAirMovementState/CParams/CParams_Start_l98996c.cpp`). Her own
  place is tried when no ledge was found (`fn_7100989ba4`, `CParams_Request_l989ba4.cpp` beside it). **Proven**:
  `fn_7100989278`, `CParams_Update_l989278.cpp`.
- **Other ways in** skip the four rows about the stick and facing (**proven**). The pull of the Grapple Beam also
  skips the Flash Shift's (`fn_710097e088`, `src/game/UnkTU1449/UnkTU1449_MagnetGrab_l97e088.cpp`). The end of a Flash
  Shift skips that one and "nothing holds back hanging"
  (`src/game/CAbilityGhostAura/CAbilityGhostAura_PlanDash_l30a8fc.cpp`).
- **Entering** (**proven**: `fn_71009a9cdc`, `fn_71009aaa98`): her speed is zeroed, and she is moved to the hang point
  within 0.1 s, or to where the entity has carried it since. The stick does nothing in that time (`fn_71009ab50c`).

## Reach along an edge

She hangs beside the edge, and the part she can hold stops short of its ends (**proven**; the check below runs the
distances' code):

| Surface | Hang point, from the edge | How far from each end it stops | Function, file |
|---|---|---|---|
| wall | 42 out | bottom 36.5; top 63.5, or 100 under a flat ceiling that joins it, or 58 under a joining 45° ceiling | `fn_71009a79dc`, `SurfaceReach_l9a79dc.cpp` |
| ceiling | 100 below | 42; but on an edge exactly 100 long, 50 at an end that joins no wall and no 45° ceiling | `fn_71009a7fdc`, `FitWall_l9a7fdc.cpp` |
| 45° ceiling | 100 straight below | 42, measured level | `fn_71009a8378`, `FitCeiling_l9a8378.cpp` |

The hang point is `fn_71009a768c`, `SnapToEnd_l9a768c.cpp`. So a 100-unit ceiling tile with only ceiling beside it
holds her at one point, and so does a wall of 100 with no ceiling at its top. There she can't move or go on to the
next edge; on a ceiling the stick still turns her round or starts the spider pose (**proven**: `fn_71009ab50c`).

## Move

The step (`fn_71009ab50c`) picks the row by the surface and the angle of the stick, or of the direction held after a
turn. The same limits hold for going on when an action ends (`fn_71009aea30`, `AnimEvent_l9aea30.cpp`). All **proven**;
45° is a **default** (`fFrontUp`, `fFrontDown`).

| Surface | Stick | What happens | Function, file |
|---|---|---|---|
| wall | 45° or more up or down | climbs, `magnetwallrunupinit` or `magnetwallrundowninit`, unless at that end or blocked within 1 unit | `fn_71009ad794`, `ReachCorner_l9ad794.cpp` |
| ceiling | less than 45° up or down | moves the way she faces, `magnetceilingruninit`, unless at that end or blocked; else turns round first, `magnetceilingturn` | `fn_71009acd24`, `MoveOnWall_l9acd24.cpp` |
| 45° ceiling | any | pushed within 22.5° of straight into it: stays. Else moves along it, `magnetceiling45upruninit` or `magnetceiling45downruninit`, or turns round first, `magnetceiling45turnup` or `magnetceiling45turndown` | `fn_71009ad000`, `Turn_l9ad000.cpp` |

- **Spider pose:** on a flat ceiling with the stick 45° (default) or more up, `magnetceilingspiderinit`, then
  `magnetceilingspiderloop` while it stays there, and `magnetceilingspiderend` when it drops below. It waits 0.5 s
  (default) after attaching, less when the stick drops below 45°, which ends the wait at once; with
  `bSpiderPoseRequiresRetap` only that ends it. No pose while a direction from a turn is held. **Proven**:
  `fn_71009ab50c`; `fn_71009aaa98`; `fn_71009ad610`, `FollowInput_l9ad610.cpp`.
- **No movement** (**proven**: `fn_71009ab50c`): while an action forbids it
  (`CCharClassIgnoreMagnetGloveMovementTrack`), while the flag of her aim that stops a jump is set (+0x360), during the
  0.1 s of entering, and in two more cases that have no name in the code.
- **Speed:** a step starts from the animation's own motion for that frame (`fn_71010d2118`,
  `src/game/CMovementComponent/CMovementComponent_AddMotion_l0d2118.cpp`), adds the movement's speed (`fn_7100978c24`,
  `src/game/CCharacterMovement/CCharacterMovement_Advance_l978c24.cpp`), which entering has zeroed, and is put back on
  the edge (`fn_71009a768c`). **Proven**.
  The climb uses the play rates below. `fMagnetCeilingRun` and the stealth variants also default to 1.0.
- **On a moving surface** both ends of the edge are moved, before every step, by as much as the entity's position has
  changed in x and y since the last one. This follows a shift only: if the entity turns, this code doesn't turn the edge
  (**proven**: `fn_71009ab3e8`, `fn_71009ab3e8.cpp`).
- **Aiming:** the angles to the two ends of the part she can hold are worked out as limits (**proven**:
  `fn_71009ac780`, `SurfaceAngles_l9ac780.cpp`), but `bAnalogAimLimitAngles`, which turns them on, is false by
  default.

### Wall climb in the base action set

In 2.1.0, select the unprefixed action in `samus.bmsas`. Follow its default clip to the skeletal animation
(`.bcskla`). For the mean vertical motion, subtract the first `DC_RootMotion` position Y key from the last
and divide by the difference in their frame numbers. This is the animation input to the step above, before
playback rate and edge correction. It need not be constant within a cycle.

- `magnetwallrunup` averages about +4.085 animation units per clip frame (*observed (data)*).
- `magnetwallrundown` averages about −10.401 animation units per clip frame (*observed (data)*).

For the same actions read the frame count and nominal duration together in the `.bmsas` action definition
(+0x24 and +0x28, `fn_7100b89854`, `src/game/CAction/CAction_Read_lb89854.cpp`). The action clock compares
elapsed seconds with +0x28 (`fn_7100c95f74`, `src/game/CActionInstance/CActionInstance_SetTime_lc95f74.cpp`).
The Y keys above span the full 32 frames of each climb clip. Durations below are rounded to four decimals.

- *Observed (data)*, `magnetwallrunup` has a nominal duration of 0.6667 seconds.
- *Observed (data)*, `magnetwallrundown` has a nominal duration of 0.7111 seconds.

On each action, follow `CCharClassTweakPlayRateTrack.sTunableId` into `CTunableCharClassTweakPlayRateTrack`
in the 2.1.0 `.btunda`. The named float lookup is `fn_7100c61474`
(`src/game/CCharClassTweakPlayRateTrack/CCharClassTweakPlayRateTrack_Value_ovb0106.cpp`).

Read the bounds on the action's own track in tenths of a frame (`fn_710006afd4`,
`src/base/global/timeline/CTrack/CTrack_ReadFields_l06afd4.cpp`). Both tracks cover frames 0 through 32
(*observed (data)*, 2.1.0), the whole action in each case. The last frame is included by `fn_710006bb80`
(`src/game/nn/time/time_Timeline_ovb0044.cpp`).

- Up selects `fMagnetWallRunUp`, default 1.0×, *observed (data)* 1.2× in 2.1.0.
- Down selects `fMagnetWallRunDown`, default 1.0×, *observed (data)* 1.5× in 2.1.0.

**Proven:** `fn_710070ddf8` (`src/lifted/lifted_070.cpp`) checks the action's own tracks at the current frame.
It multiplies the step by the selected rate while the track runs, otherwise by 1. Other factors can change the step:
`CCharClassTweakAttackPlayRateTrack`, `CCharClassMeleeHitStopTrack`, the playing track's +0x164 (initially 1.0)
and, for the player in water, `fn_710117a994`. Then `fn_710070d970`
(`src/game/UnkUnit1134/UnkUnit1134_Update_b68a4.cpp`) passes the step to the action.
The action adds it to its time (**proven**: `fn_7100c96870`,
`src/game/CActionInstance/CActionInstance_Advance_lc96870.cpp`).

For nominal vertical motion, multiply the change in root Y over the full clip by the rate and divide by the
nominal duration. Using unrounded inputs gives about +235.31 animation units/s up and −702.09 down, before
other modifiers and edge correction. These are derived means. Gameplay speed remains unmeasured.

## Turn at a corner

At the end of the part she can hold, the next edge of the same outline is tried; from a 45° ceiling also when
something blocks her. The animation is all that sets how long it takes: the next edge becomes the held one when
`CCharClassMagnetSurfaceTransitionCompletedEvent` fires (**proven**: `fn_7100bc10e0`, `src/lifted/lifted_0bc.cpp`,
calls `fn_71009a8a34`, `AdvanceSurface_l9a8a34.cpp`). "up" and "down" say whether the next edge's middle is higher.

| From | To | Action | Function, file |
|---|---|---|---|
| wall | ceiling | `magnetwallrunup2ceilingrun`, `magnetwallrundown2ceilingrun` | `fn_71009ade14`, `NextCeiling_l9ade14.cpp` |
| wall | any other edge that faces down | `magnetwallrunup2ceiling45run`, `magnetwallrundown2ceiling45run` | same |
| ceiling | wall (\|nx\| 0.98 or more) | `magnetceilingrunup2wallrun`, `magnetceilingrundown2wallrun` | `fn_71009ae110`, `NextWall_l9ae110.cpp` |
| ceiling | any other edge that faces down, a flat one too | `magnetceilingrunup2ceiling45run`, `magnetceilingrundown2ceiling45run` | same |
| 45° ceiling | wall (\|nx\| 0.98 or more) | `magnetceiling45runup2wallrun`, `magnetceiling45rundown2wallrun` | `fn_71009ae460`, `NextSurface_l9ae460.cpp` |
| 45° ceiling | ceiling | `magnetceiling45runup2ceilingrun`, `magnetceiling45rundown2ceilingrun` | same |
| wall | wall, floor, or a slope that faces up | none | `fn_71009ade14` |
| 45° ceiling | another slope | none | `fn_71009ae460` |

All **proven**; "flat" is within 0.001 here. An action name is proven when its hash is the number in the code (CRC-64,
`StringCrc64`, `src/base/global/fn_7100001570.cpp`).

For wall to ceiling, check the two unprefixed 2.1.0 base actions as for the climb, including their default
`.bcskla` clips. In the `.bmsas`, count the four untimed event lists after the timed list (`fn_7100068f5c`,
`src/base/global/UnkTimelineEvents.cpp`). Both actions put the completion event in list four (+0xa0)
(*observed (data)*). Check the main and named child track lists in each. Neither action has a
`CCharClassTweakPlayRateTrack` (*observed (data)*). List four fires on playback completion (**proven**:
`fn_7100068e08`, `src/base/UnkEventDispatch_Lists_A1_b76.cpp`, called by `fn_7100c965a0`,
`src/game/CActionInstance/CActionInstance_Start_lc965a0.cpp`). The held edge therefore changes at the end
of each action. The nominal times below assume uninterrupted playback at rate 1. Elapsed time in play is unmeasured.

- `magnetwallrunup2ceilingrun`, 18-frame clip, *observed (data)* 0.5000 seconds.
- `magnetwallrundown2ceilingrun`, 18-frame clip, *observed (data)* 0.5333 seconds.

- **The held direction carries over:** after a turn the stick keeps meaning what it meant when the turn began, until
  it moves away from there by more than `fMaxAngleToKeepReferenceInputAfterTransition` or is let go (**proven**:
  `fn_71009ad610`, `FollowInput_l9ad610.cpp`).
- **No next edge, or blocked:** on a flat ceiling she stays (**proven**: `fn_71009acd24`). On a wall, going up, she
  goes to the ledge hang if there is a ledge and the wall isn't moving (**proven**: `fn_71009ad794`; `fn_71009a9784`,
  `ShotRequest_l9a9784.cpp`); going down, she falls once the stick is more than 67.5° (default) down (**proven**:
  `fn_71009ad794`), and stays until then.

## Let go

| Cause | From | Next | Mark | Function, file |
|---|---|---|---|---|
| stick 45° (default) or more down, while no direction from a turn is held | ceiling | falls | proven | `fn_71009ab50c` |
| stick more than 67.5° (default) down on a part of no length; no other row about the stick applies there | any | falls | proven | `fn_71009ab50c` |
| stick between -112° and -22° (0° is right, -90° down) for a surface that faces down and right, -157.5° and -67.5° for down and left; while no direction from a turn is held | 45° ceiling | falls | proven | `fn_71009ad000` |
| stick more than 67.5° (default) down, at the bottom end with no next edge or blocked below | wall | falls | proven | `fn_71009ad794` |
| jump, stick 45° (default) or more down | wall | falls | proven | `fn_71009a8ba4`, `JumpOff_l9a8ba4.cpp` |
| jump, pushing into the wall, with a ledge there, the wall not moving and nothing holding back hanging | wall | the ledge hang; or `hanginitspinjumpinit` where the action (`CCharClassAllowEarlyJumpOverHangTrack`), `fn_71009e9fe0` and the game's mode allow it | proven | `fn_71009a8ba4` |
| jump otherwise | wall | jumps away, `walljump`; the stick towards the wall is ignored for 0.2 s, or 0.4 s in Phantom Cloak (defaults) | proven | `fn_71009a8ba4` |
| jump | either ceiling | `spinjumpinit`, from rest | proven | `fn_71009a8ba4` |
| the surface's entity or collider is gone or off | any | falls | proven | `fn_71009aaa98` |
| she overlaps something while the surface moves, or her place is no longer beside the part she can hold | any | falls | proven | `fn_71009ab50c` |
| the movement's virtual at +0x3b8 is true and `fn_71009e12d0` isn't | any | stands (`CSamusStandMovementState`) | proven | `fn_71009aaa98` |

- **Falling** is `hang2fall` from a wall and `magnetceiling2fall` from either ceiling, unless the action replaces it
  (`CCharClassTweakFallActionTrack`). **Proven**: `fn_71009a9434`, `Fall_ovb0082.cpp`.
- **A jump does nothing** when `fn_71009e9bb8` refuses it or while a flag of her aim (+0x360) is set, and an action
  can make it count as one from another kind of surface (`CCharClassTweakMagnetJumpSurfaceTypeTrack`). **Proven**:
  `fn_71009a8ba4`.
- **With the flag at +0x7e4 of the movement**, a jump from a wall is `jumpinit` (`fn_71009a9628`, `Dir_ovb0082.cpp`)
  and one from a ceiling `magnetceiling2fall` (**proven**: `fn_71009a8ba4`). `CAbilityOpticCamouflage` (Phantom Cloak)
  sets it (**proven**: `fn_7100323e10`, `src/game/CAbilityOpticCamouflage/fn_7100323e10.cpp`).
- **Leaving** starts the 0.5 s in which the same edge needs the stricter push (**proven**: `fn_71009ab200`,
  `Enter_ovb0082.cpp`). A jump clears it, but not one that falls or goes to the ledge hang (**proven**:
  `fn_71009a8ba4`).
- **A husk** has its timer set to `fTimeToRespawn` less `fTimeToRespawnAfterMagnet` when she leaves it, 5.0 less 0.5
  by default (**proven**: `fn_710092567c`, `src/lifted/lifted_092.cpp`). When it then comes back is **unresolved**:
  what reads the timer wasn't found.

## Values

The **defaults** come from `src/reflection/CSamusMagnetGloveMovementState_CParams.cpp`. The aim angles are
`CAimComponent::CTunableAim`'s. To check an *observed (data)* value, open the tunables file (`.btunda`) from your own
copy of 2.1.0, find the `MagnetGlove` entry for `CTunableSamusMagnetGloveMovementState` and read the named field.
These are settings. No gameplay timings were measured.

| Tunable | Default and any observation |
|---|---|
| `fSurfaceHangMinInputMagnitude` | 0.2; compared with 0 or 1 only |
| `fMinInputTowardsSurfaceNormalToHang` | 0.76604444 (the cosine of 40°) by default. 0.392699 (dimensionless) *observed (data)* in 2.1.0. `fn_71009a6310` in `Check_ovb0082.cpp` compares the input dot product directly with this threshold. |
| `fMinInputTowardsSurfaceNormalToHangLastSurface` | 0.8660254 (the cosine of 30°) |
| `fTimeToRequireStrictInputToHangLastSurface` | 0.5 s by default. 0.45 s *observed (data)* in 2.1.0. `fn_71009ab200` in `Enter_ovb0082.cpp` stores the interval for the stricter input check on the same edge in `fn_71009a6310` (`Check_ovb0082.cpp`). |
| `fTimeToIgnoreHangToMagnetAfterExit` | 0 |
| `fMaxAngleToKeepReferenceInputAfterTransition` | 0.70710677; compared with an angle in radians (40.5°) while following the stick, and with a cosine (45°) when an action ends, `fn_71009aea30`, `AnimEvent_l9aea30.cpp` |
| `fMinInputToMove` | 0; the stick counts when pushed more than this |
| `fTimeToEnableSpiderPose`, `bSpiderPoseRequiresRetap` | 0.5, false |
| `fMagnetWallJumpIgnoreMovementTime`, `fOpticalCamouflageMagnetWallJumpIgnoreMovementTime` | Defaults are 0.2 s without Phantom Cloak and 0.4 s with it. 0.2 s *observed (data)* in 2.1.0 for `fMagnetWallJumpIgnoreMovementTime` alone. `fn_71009a8ba4` in `JumpOff_l9a8ba4.cpp` uses it to ignore input towards the wall after jumping away without Phantom Cloak. |
| `bAnalogAimLimitAngles` | false |
| `bAnalogAimSnapToAxisHorizontal`, `fAnalogAimSnapToAxisHorizontalAngleToleranceDegrees` | true, 5 |
| `bAnalogAimSnapToAxisVertical`, `fAnalogAimSnapToAxisVerticalAngleToleranceDegrees` | true, 3 |
| `fMinInputTowardsDownToDrop` | 0.76604444; nothing that reads it was found |
| `fFrontUp`, `fFrontDown`, `fFrontDownDown` (aim) | 45°, -45°, -67.5° |

## Unresolved

- Effective climbing speed and elapsed corner time in play: which of the other factors apply, and the edge correction.
- How near a surface must be (the radius at +0x37c).
- Which of the remaining tunables the game's file replaces.
- The names of five actions, known only by hash: 0xac5125a8ec96858b and 0x9e113822e8f190c5 (entering a ceiling),
  0x1de0218d852e1765 and 0xc524ab14f1f4c0e0 (a ceiling from the Grapple Beam, by its angle), and 0xffdf32709742b79c (a
  ledge hang, `fn_71009a9784`).

## Check

[`spider_magnet_reach.cpp`](spider_magnet_reach.cpp) runs the matched code of "Reach along an edge" on a PC, without
game files, and fails when a number in the column of distances is wrong; it doesn't run the hang points. From the
repository's root, in bash:

```
M=src/game/CSamusMagnetGloveMovementState/CParams; G=src/game/malloc
clang++ -std=c++17 -w -Iinclude -o /tmp/reach docs/systems/spider_magnet_reach.cpp \
  $M/CParams_{SurfaceReach_l9a79dc,FitWall_l9a7fdc,FitCeiling_l9a8378}.cpp \
  $G/fn_7100125e78.cpp $G/fn_7100125fbc.cpp src/game/UnkTU108/fn_71001186d8.cpp && /tmp/reach
```

The rest is conditions on live objects, which a small test would only repeat, so its evidence is the source named in
each row. Whether those sources still match is the last column (`O`) of:

```
grep -E "^0x71009(a[4-9a-e]|af)" data/functions/main_09.csv
```
