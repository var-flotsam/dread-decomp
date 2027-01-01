# Player movement

How Samus starts a move and what changes her speed in 2.1.0. Lengths use engine units. Time is in seconds,
velocity in units per second and acceleration in units per second squared. Positive y is up. See
[Surfaces](surfaces.md) for the angle tests and corner push, [Colliders](colliders.md) for shapes and
[Spider Magnet](spider-magnet.md) for magnetic surfaces.

Use the [system marks](README.md). In a row marked **proven** the test is in matched or proved code.
Numbers marked **default** come from reflection metadata. Actor definitions (`.bmsad`) or tunables
(`.btunda`) can replace them. No measurements or game files enter the figures below.

File keys under `src/game/` are M for `UnkTU1501/UnkTU1501_`, B for `UnkTU1428/UnkTU1428_`, and
Air, FloorSlide, Stand, Hang and Ground for `CSamus…MovementState/CParams/CParams_` with the stated word
in place of the ellipsis. Other game paths start under `src/game/`. L098 means `src/lifted/lifted_098.cpp`, and likewise for other numbers.
Offsets are in Samus's movement unless a row names another object.

## In short

- A ground jump request chooses an action before it writes the impulse. A track can preserve either velocity component.
- The air state tries a late ground jump before it tries the extra jumps. Touching a wall changes which one can win.
- Reaching the slide distance asks for an exit. The exit can fail. A room needs an exit Samus can actually use.
- A velocity limit alone cannot predict a gap width. The step adds motion from the body as well as velocity and acceleration.

## Types and states

`fn_71009df4ac` (M `Ctor_l9df4ac.cpp`) constructs the following objects. `fn_71009e0754` (M
`InitStates_l9e0754.cpp`) registers them by the id at +0x10 and asks for 2. The ids are **proven**.
For the class column use the reflected parameter family in the constructor's unit (`data/tu_map.csv`,
units 1455–1470). Expand Air, for example, to `CSamusAirMovementState::CParams`. These are family
labels, not an assertion that the state object itself is its parameter record.

| Id | Family | Object | Constructor and file |
|---|---|---|---|
| 1 | Air | +0x2da8 | `fn_7100988d78` `CSamusAirMovementState/CParams/fn_7100988d78.cpp` |
| 2 | Stand | +0x2fc8 | `fn_71009b3ad0` L09b |
| 3 | FloorSlide | +0x3170 | `fn_7100991b30` `FloorSlide Slide_ovb0004.cpp` |
| 4 | Crouch | +0x3420 | `fn_710098ff98` L098 |
| 5 | Grapple | +0x35d0 | `fn_7100999e5c` `UnkTU1461/UnkTU1461_Construct_l999e5c.cpp` |
| 6 | Hang | +0x4188 | `fn_71009a0018` `Hang Ctor_l9a0018.cpp` |
| 7 | Death | +0x4370 | `fn_7100991548` L099 |
| 8 | AnalogAim | +0x44f8 | `fn_710098e660` L098 |
| 9 | Impact | +0x4688 | `fn_71009a3638` L09a |
| 10 | MorphBall | +0x4810 | `fn_71009affbc` L09a |
| 11 | Grab | +0x4998 | `fn_7100997878` L099 |
| 12 | Interact | +0x4b20 | `fn_71009a3fa0` L09a |
| 13 | MagnetGlove | +0x4ca8 | `fn_71009a610c` `CSamusMagnetGloveMovementState/CParams/fn_71009a610c.cpp` |
| 14 | Shinespark | +0x4ff0 | `fn_71009b3460` L09b |

The following are **proven requests**. `fn_710098ae04` (Air directory, `fn_710098ae04.cpp`) checks the
parameter class, reads the id through slot +0x18 and passes the parameters to the state at +0x30 if
found and in range. A busy machine leaves the request pending. Parameter vtables are identified in
`data/vtable_classes.csv`.

| From | Request | When | Function and file |
|---|---|---|---|
| Initial setup | Stand | after registration | `fn_71009e0754` `M InitStates_l9e0754.cpp` |
| Absent or other than 3 | FloorSlide | State 3 takes the repeat helper. The optional wall branch sets +0x51a4 and +0x51a5 and returns success (`bConvertToMorphBallOnWallNoLowerTunnel` defaults to false). After eligibility, the normal path requests FloorSlide | `fn_71009e1fd4` `M FloorSlide_l9e1fd4.cpp` |
| FloorSlide handler | Air | movement +0xf9 set. It then writes the air limit times the sign of facing to x and carries y and z over | `fn_71009968ec` `FloorSlide Leave_l9968ec.cpp` |
| FloorSlide handler | Stand | +0xf9 clear | `fn_71009968ec` `FloorSlide Leave_l9968ec.cpp` |
| Ground parkour | Stand | an action was selected and the current state is absent or not 2. In 2 the request goes straight to animation | `fn_710099e714` `Ground StartParkour_l99e714.cpp` |

## Input and the jump request

Item names below come from `fn_7100ae39e0` (`src/game_s7/fn_7100ae39e0.cpp`). Track names use the
class getters in `include/base/reflection/UnkClassGetters.h`. The spin test in `fn_71009e75e8`
(`src/clones/clones_03.cpp`) asks for `CCharClassSpinJumpTrack`. Input ids refer to events reaching
movement. The physical button assignment is **unresolved** here.

| Test, in order within each path | Mark | Function and file |
|---|---|---|
| Ignoring input clears queued events. Press 0x20 requests a jump. Release 0x20 sets +0x22fa for this sample. A late veto can still suppress the request | proven | `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| A jump attempt on `CCharClassIgnoreJumpTrack` copies `bBufferInput` and returns. Otherwise it clears the buffer flag and calls the current state's +0x98 if present and allowed | proven | `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| With that flag set, the update checks again after input. Once the track disappears it tests permission again, clears the flag and, if allowed, calls +0x98 on the saved reaction if present | proven | `fn_71009e13b4` `M Update_l9e13b4.cpp` |
| Vetoes include IgnoreJump, rejected contact and Shinespark state 6. A contacted floor component with state +0x42c clear requires its owner to pass frost checks. Current state (+0x2d08) ids 2–4 test a sweep shifted down 5, except id 2 on successful Morph Ball selection. With aim and inventory present, the aim veto requires the aim test and either `ITEM_CENTRAL_UNIT_ENERGY` or the forced setting | proven | `fn_71009e9bb8` `M CanStand_l9e9bb8.cpp` and `fn_71009b45a8` `Stand Morph_ovb0103.cpp` |
| With permission, an action track can fill the request. Otherwise the state gets slot +0xe8 before the fallback action tests. A nonempty action after either path permits the impulse write | proven | `fn_71009ed058` `M JumpRequest_l9ed058.cpp` |

For the settings below S is `CCharClassSamusMovement`, T is `CSamusMovement::CTunableSamusMovement`,
P is `CPlayerMovement::CTunablePlayerMovement`. Field offsets are in `data/reflection_fields.csv`.
Defaults are in `src/reflection/CCharClassSamusMovement.cpp`, `CSamusMovement_CTunableSamusMovement.cpp`
and `CPlayerMovement_CTunablePlayerMovement.cpp` respectively. Read S through the pointer at +0x5458.
The boost test here means a returned ability passes `fn_710033cf20` (L033). It accepts a null state
pointer at ability +0x3b8 or a state whose id is not 1. This differs from a test for state 6.

| Impulse before the request is sent | Mark | Function and file |
|---|---|---|
| Start x with S `fRunningImpulseX` 600 times T `fJumpHorizontalImpulseFactor` 1.2, giving 720. Start y with S `fImpulseY` 1720 | proven, defaults | `fn_7100796590` L079 and `fn_71009ecf34` `UnkTU1501/fn_71009ecf34.cpp` |
| Boost multiplies x by `fVelocityXFactor` 2.5 (`src/reflection/CAbilitySpeedBooster.cpp`). The slow branch then scales x by a global float and y by P `fSlowDownImpulseFactor` 0.72 | proven, defaults | `fn_71009ecf34` `UnkTU1501/fn_71009ecf34.cpp` and `fn_71010d6858` L10d |
| With +0x7e4 set, apply P `fWalkingJumpHorizontalMultiplier` 0.65 and `fWalkingJumpVerticalMultiplier` 0.85. An aim component with +0x360 set and a false `fn_710034f8dc` `CAimComponent/fn_710034f8dc.cpp` result zeros x. So does zero +0x7c when the caller asks to stop | proven, defaults | `fn_71009ecf34` `UnkTU1501/fn_71009ecf34.cpp` |
| Multiply x by the selected direction. For each axis, `CCharClassTweakJumpImpulseTrack` either keeps the old velocity (`bKeepExistingVelocityX/Y`) or scales the new component (`fImpulseMultiplierX/Y`). Without it the factors are 1. The request carries z through | proven | `fn_71009ed058` `M JumpRequest_l9ed058.cpp` |

## Gravity and the step

The slow branch above checks the manager's +0xc8 or +0x10c, with +0xc4 set and +0xc6 clear.
The step's clamp additionally compares the owner with the selected player.

| Part | Mark | Function and file |
|---|---|---|
| After input and timers, the update prepares the body, updates states and calls the gravity routine. A timed factor moves toward +0x2294, otherwise toward S `fNoJumpingDefaultGravityFactor` 2.5. Nonnegative rates approach by rate × dt without overshoot. Negative rates snap. The default path skips changes within 0.00001 | proven, default | `fn_71009e13b4` `M Update_l9e13b4.cpp` |
| Gravity returns early on a flying track (`fn_71010d0e38` `CMovementComponent/fn_71010d0e38.cpp`) or a hang track. Failing slot +0x180 instead zeros vertical speed. The base magnitude here is 3700. A `CCharClassTweakGravityTrack` supplies `fGravity` once air time reaches `fMinTimeOnAirToApply` | proven | `fn_71009e29ec` `M Gravity_l9e29ec.cpp` |
| A grapple track replaces that magnitude with 3700 times `fGravityMultiplier` (1.25 in `src/reflection/CSamusGrappleMovementState_CTunableSamusGrappleMovementState.cpp`) | proven, default | `fn_71009e29ec` `M Gravity_l9e29ec.cpp` |
| `CCharClassApplyNoJumpingGravityFactorTrack` applies +0x2290 even on descent. Otherwise multiply only while rising and either +0x2308 is set or all three tests pass (release flag clear, no grapple track, melee test false). The release flag being set therefore removes that latter route | proven | `fn_71009e29ec` `M Gravity_l9e29ec.cpp` and `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| With +0x3a8 set and +0x6f4 clear the routine subtracts the component along the supplied normal. It adds the resulting acceleration to +0x208 | proven | `fn_71009e29ec` `M Gravity_l9e29ec.cpp` |
| After gathering motion and calling slot +0x208, clamp y velocity to S `fMinImpulseY` −1800 through `fMaxImpulseY` 2085. The selected player's slow branch scales both by P `fSlowDownImpulseFactor` 0.72 | proven, defaults | `fn_71009e2c34` `M Step_l9e2c34.cpp` |
| For body time t, add the body displacement, t × velocity and ½t² × acceleration to the translation. The step can still adjust the position afterwards | proven | `fn_7100978c24` `CCharacterMovement/CCharacterMovement_Advance_l978c24.cpp` and `fn_71009e2c34` `M Step_l9e2c34.cpp` |

**Unresolved.** The request and step do not fix the action's own motion, the changing track values,
the slow x scale or collision corrections. Neither a maximum height nor a horizontal span follows.


## More jumps

Air caches tests for a jump. Here “rising” means y speed > 0. The wall flag can change
between the refresh and the actual kick. State 6 below means the test in `fn_7100df5874` `src/game_aca57c/fn_7100df5308.cpp` on the player,
distinct from the boost predicate above.

| Test or result | Mark | Function and file |
|---|---|---|
| Add dt to Air +0x190 during spin, reset it outside spin. Refresh compares this clock with S `fMinTimeToSpaceJump` and `fMinTimeToDoubleJump`, both 0.29 | proven, defaults | `fn_7100989278` `Air Update_l989278.cpp` and `fn_710098908c` `Air Refresh_l98908c.cpp` |
| Refuse if movement slot +0x3b8 returns true, cached Air +0x211 and +0x212 are both clear (neither free of IgnoreJump nor buffered), or cached Shinespark +0xa8 result at Air +0x219 is true with movement +0x40 zero. Then recheck the wall | proven | `fn_710098908c` `Air Refresh_l98908c.cpp` and `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |
| Try a late ground jump first if the cached air-time test passed (≤ S `fTimeOnAirAllowingJump` 0.1) and cached rising is false. Even on failure clear +0x2308, raise live air time to at least the limit plus float epsilon and return | proven, default | `fn_710098908c` `Air Refresh_l98908c.cpp` and `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |
| Refresh caches Space Jump eligibility at Air +0x215. It needs spin and `ITEM_SPACE_JUMP`, plus a clear wall flag unless `bAllowKickJumpWithSpaceJump` is true and state 6 false. After the wall recheck use that cached eligibility, cached clock at or above the limit and cached rising false. On success reset the clock and return | proven, default true | `fn_710098b734` L098 and `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` and `fn_710098908c` `Air Refresh_l98908c.cpp` |
| Refresh checks `ITEM_DOUBLE_JUMP` for Spin Boost with Air +0x19c zero and manager +0x430 clear. The handler needs cached eligibility, clock limit met and rising false, then tests spin and the rechecked wall with the same exception. Success sets manager +0x430 and resets the clock. A later magnet branch can replace the clock and x | proven | `fn_710098908c` `Air Refresh_l98908c.cpp` and `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |
| Each extra jump initially preserves x and increments the count. Wall or magnet handling later in the Spin Boost path can change x. With the Space Jump item use S `fHighJumpBootImpulseY` 2107, else 1720. Here the slow branch uses the absolute current y speed for both. The true kick setting clears the wall flag on success | proven, defaults | `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |
| During spin, active grab in state 2 or walking with P `bStealthAbortsSpinJump` builds a timer. Otherwise reset it. Above S `fTimeToAbortSpinJump` 0.1 recheck spin, then send an action and pass a zero velocity vector. The walking route is off by default | proven, defaults | `fn_7100989278` `Air Update_l989278.cpp` and `fn_710098d8b8` `CSamusAirMovementState/CSamusAirMovementState_Send_b56.cpp` |
| Reaching the final else after wall and magnet handling sets +0x2304 to P `fTimeToScheduleLandingJump` 0.15. Count down by dt to zero | proven, default | `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` and `fn_71009e244c` `M Timers_l9e244c.cpp` |
| While positive, +0x3a8 set and +0x2300 clear, missing input or a false 0x20 test reissues the jump and clears the timer. The later veto still applies | proven | `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| A separate release path can request a jump when the release timer is positive and within its limits, Air +0x194 exceeds it and the spin/count veto passes. If +0x2f48 (Air +0x1a0) is clear it first tries a wall recheck. The flag must then be set | proven | `fn_71009e1714` `M ReadInput_l9e1714.cpp` and `fn_7100989ef0` `Air CheckWallJump_l989ef0.cpp` |

**Unresolved.** The spin timer and action send do not date the last frame of the spin track. Check
the action's `.bmsact` and its replacement. Air settings here and below use
`src/reflection/CSamusAirMovementState_CParams.cpp`.

## Horizontal motion

| Part | Mark | Function and file |
|---|---|---|
| Use −π for stick length within 0.001 of zero, else atan2(y, absolute x). Inside gun or fallback aim limits request +1 for positive x, −1 otherwise, weight 1. Zero the weight for a Crouch track below the crouch angle or +0xf9 clear with a gun whose shot time + 0.04 exceeds the clock. Ability and movement gates can preserve prior facing | proven | `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| Air limit in priority order. Spin uses S `fSpinJumpVelocityX` 600 × 1.2 = 720. Then +0x7e4 uses `fAirWalkingVelocityX` 285. Else `fAirRunningVelocityX` 400 × 1.2 = 480 | proven, defaults | `fn_71009e754c` `M Movement_ovb0152.cpp` and `fn_71007965a8` L079 and `fn_71007965c0` L079 |
| Apply boost afterwards to those three limits, giving 1800, 712.5 and 1200 respectively | proven, defaults | `fn_71009e754c` `M Movement_ovb0152.cpp` |
| Slot +0x3b0 can veto steering. Target starts at zero. After ability and melee gates use +0x58.x × limit for boost, spin or an opposing push with `fn_7100df5740` true. Otherwise +0x7c > 0 gives +0x40 × limit. ReadInput can write these fields separately from the raw stick | proven | `fn_7100989c80` `Air Steer_l989c80.cpp` and `fn_7100df5740` `src/game_aca57c/fn_7100df5308.cpp` and `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| Unless pushed along the target or on the dash melee track, write x immediately on turning from rest or across zero, spinning or undershooting the target magnitude. Strict reversals keep the smaller of old magnitude and limit, with the new sign. Other writes take the target. Then adjust for corners | proven | `fn_7100989c80` `Air Steer_l989c80.cpp` |
| A zero target can stop spin x in this write or leave ordinary x unchanged. Releasing the stick can retain +0x58. The friction query starts at (0, 10). First applicable override wins. `CCharClassTweakAirFrictionTrack` gives (limit × `fNonAffectedSpeedFactorFromAirVelocityX`, `fFrictionFactor`), spin (limit, 1), grapple (FLT_MAX, 0), then an action-name match (limit, 1) | proven | `fn_7100989c80` `Air Steer_l989c80.cpp` and `fn_71009e73cc` `M Movement_ovb0152.cpp` and `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| Movement can carry a supplied transform's translation, add positive drive × speed × direction × dt and apply a timed push. The step also takes body motion | proven | `fn_71010d2118` `CMovementComponent/CMovementComponent_AddMotion_l0d2118.cpp` and `fn_7100978c24` `CCharacterMovement/CCharacterMovement_Advance_l978c24.cpp` |

**Unresolved.** The limit selector and steering show three base choices and a boost multiplier.
A fourth independent limit, the ground run's animation contribution and a time to reach full speed
need the active action and its motion plus the dispatch through motion slots +0x238 and +0x240
(`fn_71010d1e88` `CMovementComponent/CMovementComponent_Motion_ovb0048.cpp`).

## Floor slide

| Part | Mark | Function and file |
|---|---|---|
| Press 0x8000 tries a slide. Failure sets +0x51a4 and +0x51a5. With +0xf9 clear it also sets +0x51cd and loads +0x51d0 with T `fTimeToScheduleFloorSlide` 0.1. Update subtracts dt while positive, possibly passing zero. Retry needs +0x51cd, positive timer and nonzero stick x. Successful retry clears +0x51cd | proven, default | `fn_71009e1714` `M ReadInput_l9e1714.cpp` and `fn_71009e13b4` `M Update_l9e13b4.cpp` |
| Inventory, if present, must have `ITEM_FLOOR_SLIDE`. After the slow timer test, with +0x170 clear a CantFloorSlide track can copy its +0x18 to +0x51cc and return success without starting a slide | proven | `fn_71009e1fd4` `M FloorSlide_l9e1fd4.cpp` |
| Ordinary success requires +0xf9 and +0x7e4 clear, repeat permission if sliding, animation at owner +0x220, no Grapple, Hang or CantFloorSlide track, positive stick length, front angle and facing dot ≥ 0. If aim exists it needs state id 1 and a false aim test | proven | `fn_71009ea19c` `M Reset_ovo0310.cpp` and `fn_710034f8dc` `CAimComponent/fn_710034f8dc.cpp` |
| With +0x170 set and repeat allowed, replace that answer with the absence of IgnoreFloorSlide45 on the animation component (true if absent). State 6 additionally tests the dot against the vector at +0x154 | proven | `fn_71009ea19c` `M Reset_ovo0310.cpp` and `fn_71010d1598` L10d |
| In slide substate 2 accumulate absolute x changes. Compare with T `fFloorSlideDistance` 900 less slide +0x1c8 and +0x1cc, or in state 6 `fFloorSlideSpeedBoosterDistance` 1500 less +0x1d0 and +0x1d4. Subtract another 50 for +0x1b4 ≥ 0 | proven, defaults | `fn_710099295c` `FloorSlide Update_l99295c.cpp` |
| Elapsed time (advanced when the byte at manager +0x38 → +0xf4 is nonzero, `fn_7100f0e228` L0f0) reaching slide +0x1a4 (initialized to 1) or reaching distance sets +0x1c4. This is an end test, not a guaranteed second of motion | proven | `fn_7100991b30` `FloorSlide Slide_ovb0004.cpp` and `fn_710099295c` `FloorSlide Update_l99295c.cpp` |
| For absolute normal x > 0.98 the sweep branch requires support below and flag 0x10. In the ended tunnel branch with +0x1b4 ≥ 0 and the Morph Ball item, two capsule overlaps, the second displaced down by twice the sum of its half length and radius, can select kind 3 | proven | `fn_7100995c28` `FloorSlide PickEnd_l995c28.cpp` |
| On reaching either limit, slot +0x130 true resets slide +0x1b4 to −1, false raises a negative value to 0. The exit rejects kind 0. With +0x170 set reject kinds other than 4. On failure the update has a fallback to substate 3 with negative +0x1b4, +0x170 clear and no FloorSlide45 track | proven | `fn_7100992c0c` `FloorSlide EndSlide_l992c0c.cpp` and `fn_710099295c` `FloorSlide Update_l99295c.cpp` |
| For the movement body's kind 8 test, shrink the capsule by 0.999 before testing overlap. For the Air and Stand requests see the state table, for slopes see [Surfaces](surfaces.md) | proven | `fn_7100994570` `CSamusFloorSlideMovementState/CParams/fn_7100994570.cpp` and `fn_71009968ec` `FloorSlide Leave_l9968ec.cpp` |
| Entry saves the selected kind 8 body’s y offset, twice +0xb0 and +0xb4. A later slot +0x130 test can restore the offset and half the saved length. On the alternative path `ITEM_MORPH_BALL` selects slide substate 4. The movement permission test separately gates setting +0x51a4 and clearing +0x51a5 | proven | `fn_7100992044` and `fn_710099230c` `FloorSlide Slide_ovb0004.cpp` |

**Unresolved.** In the update and end selector, reaching distance under a long ceiling does not
establish where Samus stands up. The complete wall, drop, blocked exit and jump outcomes need the
selected action's tracks and the reaction at +0x98. Check both sides of the tunnel exit in play.

## Walls and ledges

| Test | Mark | Function and file |
|---|---|---|
| A kick needs spin, +0x51ac ≤ 0 and the manager's slow test clear. The default kick setting then passes. With it off, Space Jump or an unused Spin Boost can require state 6 | proven, default | `fn_710098d5a0` `Air CanJump_l98d5a0.cpp` |
| With keep false, use 75% of body width and height, centred 37.5% of width toward facing (saved facing if marked). Missing body returns without clearing the wall. On a completed probe without blockers or magnet, acquire with ≥2 qualifying hits, retain with ≥1. Count flag 0x10 hits passing rejection with absolute normal y ≤ 0.1 | proven | `fn_7100989ef0` `Air CheckWallJump_l989ef0.cpp` |
| Block on a counted hit closer horizontally to the actor than half width minus 1, or a type 7 tile. With a saved wall and changed facing, a flag 0x10 hit passing rejection with absolute normal x and y both above 0.1 also blocks. Flag 0x40 kind 14 ends the scan, forgetting the wall and recording the magnet hit when keep is false. The jump handler passes false | proven | `fn_7100989ef0` `Air CheckWallJump_l989ef0.cpp` and `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |
| With the wall still set, ≥2 overlaps in a 112 × 56 box centred at (actor x − 56 × sign(saved facing x), actor y) block the kick. Otherwise push at +720 for negative saved facing x, −720 otherwise (boosted magnitude 1800), with the extra jump’s y rule. `bWallDoubleJump` resets count and manager +0x430 if enabled (off by default) | proven, defaults | `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |
| Start the top search at the supplied point plus (40 × supplied x component, 63.5). Require two colliders and reject type 7 tiles. After the applicable tile, gun, ability and moving-body checks, require `fn_7100f0e214` (L0f0) true to cast down 250 from the top. Accept a miss or a hit deeper than 200 with normal 45° from up within 0.001 radians. Place y at top − 63.5 | proven | `fn_710098afb0` `Air FindWallTop_l98afb0.cpp` |
| One hang test needs 50 clear up and then 100 clear against the normal. It returns true on a hit going up 50.1 at the far end or 100.1 from the original point | proven | `fn_710099f3e0` `Hang Clearance_l99f3e0.cpp` and `fn_71009a2060` `Hang JumpOff_l9a2060.cpp` |
| With both grab movement flags set, stick strength > 0.2, the up test and leave permission, call Hang +0x98 | proven | `fn_71009a02f4` `Hang Update_l9a02f4.cpp` |
| Parkour needs P `bParkourUpEnabled` (true), absolute direction x > 0.1 and a capsule. Probe ahead by `fParkourAnticipationDistance` 110 or its SpeedBooster setting 175 in state 6 | proven, defaults | `fn_710099df18` `Ground FindParkourWall_l99df18.cpp` |
| At 100 above the starting centre height require a clear capsule and a clear sweep by direction × diameter, then overlap 10 lower at the far end. Close and near action tests use P `fParkourWallMaxDistance` 15 and `fParkourNearMaxDistance` 35 | proven, defaults | `fn_710099df18` `Ground FindParkourWall_l99df18.cpp` and `fn_710099e714` `Ground StartParkour_l99e714.cpp` |

**Unresolved.** The wall refresh and kick show a spatial recheck. A grace time after losing contact
and automatic climbing without stick input need timing tests. The hang probes do not measure a full
standing body's clearance.

## Morph Ball

Offsets in this section refer to ball movement. Speed fields use `src/reflection/CMorphBallMovement.cpp`,
brake and acceleration use `src/reflection/CCharClassMorphBallMovement.cpp`.

| Mode or change | Mark | Function and file |
|---|---|---|
| From Stand, check `ITEM_MORPH_BALL`, either entry test and a nonzero conversion kind. The kind selector includes a corner test and an alternative using a point halfway along x | proven | `fn_71009b45a8` `Stand Morph_ovb0103.cpp` and `fn_71009b4de0` `Stand MorphKind_l9b4de0.cpp` |
| Entry can take velocity from `CCharClassTweakConvertToMorphBallVelocityTrack`, using facing or the incoming vector divided by (length + 0.0001), then scaling. A later gated probe 120 upward can replace y with 1000 on a hit or 0 on a miss | proven | `fn_7100947aa4` `B EnterFrom_l947aa4.cpp` |
| Zero speed or a set turn flag clears +0x2644. Without a leave request this flag must remain set. After area and position checks, hits at both x offsets ±50 with the selected player’s current collider shape block this path. Outside mode 3, permission can then set leave state 3 | proven | `fn_7100940490` `B Input_l940490.cpp` and `fn_7100defcd4` L0de |
| 1 starts with `fRunningSpeedX` 700 as limit | proven, default | `fn_71009439dc` `B Accelerate_l9439dc.cpp` |
| 2, 4 and 5 start with `fSpiderRunningSpeedX` 350 | proven, default | `fn_71009439dc` `B Accelerate_l9439dc.cpp` |
| 3 sets target and replaces the limit using `fSpiderImpulseSpeedX` 4000, with the boost factor if applicable. Other ids outside 1–5 start with limit zero | proven, default | `fn_71009439dc` `B Accelerate_l9439dc.cpp` |
| Unboosted outside 3, use `fAirRunningSpeedX` 600 if airborne or missing the contact collider. Also use it with contact when +0x3a8 is clear and either +0x3ac is nonzero or each input component is within 0.001 of zero. Walking scaling follows. Boost uses `fMorphballVelocityXFactor` 2.75 | proven, defaults | `fn_71009439dc` `B Accelerate_l9439dc.cpp` |
| In ordinary unboosted mode 1 with +0x2658 zero, opposing input changes projected speed to zero or, airborne, 0.75 of its magnitude in the input direction (`fOnAirImpulseFactor`). Add `fXImpulseStrenght` 2000 × input x × dt before limiting | proven, defaults | `fn_71009439dc` `B Accelerate_l9439dc.cpp` |
| A jump request tests permission before launch. With inventory, permission queries `ITEM_SPRING_BALL` but discards the result. It uses air time, contact, mode, floor and ability tests | proven | `fn_7100940490` `B Input_l940490.cpp` and `fn_710094a4c8` `B CanLeaveGround_l94a4c8.cpp` |
| Launch requires contact flag +0x3a8 or air time ≤ `fTimeOnAirAllowingJump` 0.1. Mode 1 writes `fSpeedY` 1490 before possible redirection, subject to slow scaling. Other modes with contact can halve x and halve downward y in the launch direction | proven, defaults | `fn_710094a6f4` `B Launch_l94a6f4.cpp` |
| After a gate that rejects mode 5, increment push count and send `onbombexplosionpushed`. In modes 2 or 4, return if squared planar distance to the bomb exceeds the Morph Ball tunable at +0x38, else request mode 1. A clear +0xf9 resets count to 1. Slow motion can adjust count from a downward sweep and applies slow and count-dependent factors to jump speed × supplied factor. Along the contact-derived direction (up without live contact), keep the old projection if it exceeds speed squared. After lateral adjustment clamp x to supplied bounds and take the larger of old y and absolute new y | proven | `fn_710094b8b0` `B Launch_l94a6f4.cpp` and `fn_710094b7c4` `B Ball_ovb0240.cpp` |
| A mode selector requests 2 or 4. See [Surfaces](surfaces.md) for the edge tests. The switch `fn_710093efdc` (`drafts/game/UnkTU1428/UnkTU1428_SetMode_l93efdc.cpp`) is a draft. The resulting mode remains open | proven request, unresolved result | `fn_7100946a9c` `B ChooseMode_l946a9c.cpp` |

**Unresolved.** The entry selector and leave-state write give no general tunnel height or guarantee
of automatic conversion at a slide exit. The explosion handler and launch routine leave the exact
bomb trigger, supplied forces and launcher binding open.

## Other movement controls

| Control | Mark | Function and file |
|---|---|---|
| Walking (+0x7e4) changes the jump and air limit above. With P `bMoveDuringWalk` false and the exception test false it can suppress directional input | proven, default | `fn_71009e1714` `M ReadInput_l9e1714.cpp` |
| Slow motion changes the jump and vertical clamp above. For the ball the initial mode limit can take the global slow scale before the mode 3 or air replacement | proven | `fn_71009439dc` `B Accelerate_l9439dc.cpp` |
| Water, lava, suit protection and freezing. Searching the impulse, gravity, steering and ball acceleration paths for a material or suit test leaves the binding and factors open | unresolved | `fn_71009ecf34` `UnkTU1501/fn_71009ecf34.cpp` and `fn_71009e29ec` `M Gravity_l9e29ec.cpp` and `fn_7100989c80` `Air Steer_l989c80.cpp` and `fn_71009439dc` `B Accelerate_l9439dc.cpp` |
| Speed Booster maps to `ITEM_SPEED_BOOSTER`. IgnoreSpeedBooster and slow gates precede the allow track. Boost scales the air limit above | proven | `fn_71002fc970` `CAbilityComponent/CAbilityComponent_FindDefinition_l2fc970.cpp` and `fn_710033c174` `CAbilitySpeedBooster/CAbilitySpeedBooster_CanBoost_l33c174.cpp` and `fn_71009e754c` `M Movement_ovb0152.cpp` |
| Shinespark shares that item. Its permission test distinguishes state 3 with direction 0 from aimed states 4 and 5. Its readiness can veto an air jump | proven | `fn_71002fc970` `CAbilityComponent/CAbilityComponent_FindDefinition_l2fc970.cpp` and `fn_710032edd0` `CAbilityShinespark/CAbilityShinespark_CanSpark_l32edd0.cpp` and `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |
| Flash Shift (`CAbilityGhostAura`, `ITEM_GHOST_AURA`) checks target range and can refuse in slide state 3 with slide +0x1b4 ≥ 0. Planning needs `ITEM_GRAVITY_SUIT` if manager +0xc8 or +0x10c is set. Active steering against dash x plans 200, otherwise 800. The trail can collapse or change endpoint. States 3–5 can submit an interpolated trail point minus player position as motion | proven plan, unresolved actual distance | `fn_71002fc970` `CAbilityComponent/CAbilityComponent_FindDefinition_l2fc970.cpp` and `fn_710030bf8c` `CAbilityGhostAura/CAbilityGhostAura_CanUse_l30bf8c.cpp` and `fn_710030a8fc` `CAbilityGhostAura/CAbilityGhostAura_PlanDash_l30a8fc.cpp` and `fn_71003139c0` `CAbilityGhostAura/CAbilityGhostAura_PositionOnTrail_l3139c0.cpp` and `fn_71003136a4` `CAbilityGhostAura/CAbilityGhostAura_DriveMotion_l3136a4.cpp` |
| Grapple start calls target slot +0x188 for a point and requires squared planar distance > 0.00001 before building the action. The grapple track changes gravity above. The item registry names `ITEM_WEAPON_GRAPPLE_BEAM`. Whether callers require it remains open | proven tests, unresolved item gate | `fn_710099b5b8` `UnkTU1461/UnkTU1461_StartGrapple_l99b5b8.cpp` and `fn_71009e29ec` `M Gravity_l9e29ec.cpp` and `fn_7100ae39e0` `src/game_s7/fn_7100ae39e0.cpp` |

## What a room needs

For body sizes check the actor's `.bmsad` collider selection and the [shape reader](colliders.md).
For a capsule look for `CCapsuleShape2D.fHalfHeight` and `fRadius` (`data/reflection_fields.csv`).
Use the shape active on the action frame. Probe dimensions below are in game units.

| Opening | What to check | Mark | Function and file |
|---|---|---|---|
| Standing and crouching | Neither height follows from jump permission. Identify both active bodies and their dimensions | unresolved | `fn_71009e9bb8` `M CanStand_l9e9bb8.cpp` |
| Slide | Test the movement capsule and the exit separately. The 0.999 scale is for a query | proven scale, unresolved height | `fn_7100994570` `CSamusFloorSlideMovementState/CParams/fn_7100994570.cpp` |
| Ball | Check the ball and the returning player separately. The ±50 probes use the selected player’s current collider shape. A standing shape is unconfirmed | proven offsets, unresolved height | `fn_7100940490` `B Input_l940490.cpp` |
| Ledge | Check the 250 drop probe and overhead space separately. The 100 parkour lift is a test offset | proven probes, unresolved climb range | `fn_710098afb0` `Air FindWallTop_l98afb0.cpp` and `fn_710099df18` `Ground FindParkourWall_l99df18.cpp` |
| Wall shaft | Check acquisition and the 112 × 56 kick box centred at (actor x − 56 × sign(saved facing x), actor y). Zero saved facing x centres the box on the actor and selects the negative x kick. Minimum width also depends on body size and hit count | proven probe, unresolved width | `fn_7100989ef0` `Air CheckWallJump_l989ef0.cpp` and `fn_710098b7e8` `Air JumpInAir_l98b7e8.cpp` |

## Check without game files

Recompute the unboosted horizontal impulse from S +0xa8 and T +0x48, then apply the walking
multiplier. With the defaults, 600 × 1.2 × 0.65 gives 468 before direction and track changes.
The impulse and clamp routines also need live component, manager and ability state. A standalone
check of those routines would need more than a few stand-ins.
