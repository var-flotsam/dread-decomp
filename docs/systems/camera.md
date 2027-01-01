# Camera

Where the view goes in 2.1.0. Marks as in [README](README.md). Lengths are engine units, y points up.
Offsets are hexadecimal bytes. Search by basename under `src/game/` unless another path is given.
The rail placement draft `fn_71009d6d2c` is **unresolved**.

## In short

- Flat view at eye z 2250, plane z 0, 45° horizontal and assumed 16:9 gives **1864 × 1048** with **1784 × 972** probes.
- Follow point, destination, current view and shaken scene can differ. Deferred base activation saves the bound
  scene pose. The controller determines the blend. Immediate activation at the front can cut to the new view.
- Priority can hide an authored view. A rail can step two sets of settings on one controller.

## Types

| Type | What to look for | Mark and source |
| --- | --- | --- |
| CCameraComponent | priority list, interpolation speed, effects, scene camera | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| CCameraCtrl | current view +38 and destination +68, each position, direction, up, FOV, roll and target distance | proven, `fn_71010ed044`, `CCameraCtrl_Ctor_l0ed044.cpp`, `include/game/CameraView.h` |
| CCameraBoundaryCtrl | builds a destination from a followed point and offsets, optionally confines it | proven, `fn_71007643c0`, `CCameraBoundaryCtrl_Update_l7643c0.cpp` |
| CMetroidCameraCtrl, CBossCameraCtrl | track a player point or frame a group | proven, `fn_71009349bc`, `CMetroidCameraCtrl_Update_l9349bc.cpp`, `fn_710075012c`, `CBossCameraCtrl_Update_l75012c.cpp` |
| CFixedCameraCtrl | Writes position and direction in both views. Uses settings if the tuning link and its object exist, otherwise node position and definition direction. | proven, `fn_71007e5e18`, `CFixedCameraCtrl_b40.cpp` |
| CChasingCameraCtrl | Take the linked object position, else the owner node, else retain +68. With a player, masks 0x1 and 0x2 substitute player x and y respectively. Copy to +38 and set current direction +44 to −z. | proven, `fn_7100797860`, `CChasingCameraCtrl_Target_A5_b70.cpp` |
| CPureFollowCameraCtrl | snap copies +244 to +238 and writes 1200 to +254 and +258 | proven, `fn_71010f08b0`, `CPureFollowCameraCtrl_Snap_ovb0001.cpp` |
| CLogicCamera | named settings read from a bag | proven, `CreateLogicCamera`, `UnkTU2666_lua_ovb0162.cpp`, `fn_7101051784`, `CLogicCamera_ReadBag_l051784.cpp` |
| CRailCameraCtrl, CCameraRailComponent, SCameraRailNode | Component field oCameraRail holds an SCameraRail. The update uses ordered nodes with positions and references for logic camera lookup. | proven, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp`, `fn_7100c03dd0`, `SCameraRailNode_ClosestSegment_lc03dd0.cpp`, `CCameraRailComponent::refl_AddFields`, `src/reflection/CCameraRailComponent.cpp` |
| CCameraFX | The component passes copies of current position, direction, FOV and roll to the effects. Up and target distance stay separate. | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |

## Which view wins

Ids below come from the string table. Priorities are initial values, independent of whether a controller is live.

| Entry | Id or use | Mark and source |
| --- | --- | --- |
| +17e0, +17e8, +1d30 | METROID, FIXED, RAIL | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp`, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| +7c8, +868, +998, +ee8, +1780 | ANIMATED, AUTOFOCUS AIM CAMERA, BOSS, EMMYFLOORSLIDE, MELEE | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp` |
| +17f0, +17f8, +1800, +1cf0 | CHASING, CHASINGH, CHASINGV, PUREFOLLOW | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp` |
| +22a8, +c10, +d78 | SYNCRONIZEDBLOCK, COMMANDERDROP, death | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp` |
| +1080 | FREECAMERA, looked up on the free-camera path | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp`, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| +1380, +1c08 | HYDROGIGAGRAB, PHOTOMODECAMERA | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp` |

Creation and id links use `fn_71010e2278`, `fn_71010e2278.cpp`. L093 means `src/lifted/lifted_093.cpp`, and so on.

| Priority | Controllers | Mark and source |
| --- | --- | --- |
| 0 | FIXED, CHASING and PUREFOLLOW inherit the base value | proven, `fn_71010ed044`, `CCameraCtrl_Ctor_l0ed044.cpp`, `fn_71007e5dc0` L07e, `fn_71007977dc` L079, `fn_71010f06bc` L10f, `fn_7100763ed4`, `fn_7100763ed4.cpp` |
| 1 | METROID | proven, `fn_7100934724`, `CMetroidCameraCtrl_Ctor_b52.cpp` |
| 2 | BOSS and RAIL | proven, `CBossCameraCtrl_Construct`, `CBossCameraCtrl_Ctor_b54.cpp`, `CRailCameraCtrl_Construct`, `CRailCameraCtrl_Ctor_A5_b73.cpp` |
| 3 | Autofocus, block, melee, E.M.M.I. floor slide, commander drop and HYDROGIGAGRAB | proven, `fn_7100722124` L072, `fn_7100a20b10`, `CSynchronizedBlockCameraCtrl_Start_ovb0129.cpp`, `fn_71009278cc` L092, `CEmmyFloorSlideCameraCtrl_Construct`, `CEmmyFloorSlideCameraCtrl_b44.cpp`, `fn_7100797cac` L079, `fn_710086e7c8`, `CHydrogigaGrabCameraCtrl_Ctor_b51.cpp` |
| 5, 6, 100 | ANIMATED has 5, FREECAMERA and PHOTOMODECAMERA have 6, death has 100 | proven, `fn_71010e81e8`, `CAnimatedCameraCtrl_Ctor_l0e81e8.cpp`, `fn_71007af56c` L07a, `CFreeCameraCtrl_Construct`, `CFreeCameraCtrl_Ctor_ovb0058.cpp`, `CPhotoModeCameraCtrl_Construct`, `CPhotoModeCameraCtrl_Ctor_A4_b76.cpp` |

| Step | What changes | Mark and source |
| --- | --- | --- |
| Activate | The immediate flag or either global test selects a cut. A deferred request for the existing head refreshes its current view from the bound scene if available. For insertion remove its old entry and set +98 for deferred. The base activation then saves the scene as the starting view and steps the destination at zero dt on this path. | proven, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp`, `fn_71010ee048`, `src/lifted/lifted_10e.cpp`, `fn_71010ed98c`, `CCameraCtrl_Activate_l0ed98c.cpp` |
| Insert | Highest priority goes first. The newcomer wins ties. A displaced head gets +38 and stays underneath unless flagged for removal (+78). A new head tries to bind to the scene, which can fail. | proven, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp`, `fn_71010ed948`, `src/lifted/lifted_10e.cpp` |
| Immediate | With the active scene on the front path, copy the pose, FOV, roll and target distance to the scene. | proven, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp` |
| Finish | Erase null heads. Remove finished heads (+60 test, +78 on removal) until a survivor can try to bind. Update transfers a bound outgoing pose, roll and distance (at least 1) when scene +27e is clear. It omits FOV. DropFinished calls +38 on the first finished entry, Update on each bound one. If the last entry finishes, the local pointer can still refer to it. | proven, `fn_71010e3940`, `CCameraComponent_DropFinished_l0e3940.cpp`, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| Step | With the enable test passing, no disable timer expiring, a scene and a local controller, step the controller via +58(dt). Ignoring slow motion divides dt by time scale. A changed head must be valid for the repeat step. | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| Speed | Choose the first applicable speed in order. Positive controller target, timed override still live after dt, positive +b8 result, component default. For nonnegative change speed, ease the speed itself using dt × change speed. | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| Base settings | Both FOVs 45°, mode 1, period 0.15. METROID sets priority 1, mode 1, period 0. | proven constructor writes, `fn_71010ed044`, `CCameraCtrl_Ctor_l0ed044.cpp`, `fn_7100934724`, `CMetroidCameraCtrl_Ctor_b52.cpp` |
| Base blend | Negative fraction copies, otherwise cap at 1. Position snaps for differences under 0.0001 on all axes. Blend direction and up with length + 0.0001 divisor, interpolate scalar fields. | proven, `fn_71010ee5d8`, `CCameraCtrl_BlendView_l0ee5d8.cpp` |
| Elapsed time | The base step writes weight speed × dt in mode 1, separate progress in mode 0 and full weight in mode 2. It calls +d0 without a declared argument. If the base blend receives that weight, negative snaps and a stationary scalar at constant positive speed s closes about 95% in 3/s seconds for small s dt. Do not time rail, animated, floor slide or autofocus by this estimate. | proven weight, inferred passage, `fn_71010edeb4`, `fn_71010edeb4.cpp`, `fn_71010ee5d8`, `CCameraCtrl_BlendView_l0ee5d8.cpp` |
| Output | Apply FX (+30), remove expired entries (+38, +48). Scene parameter +27e can suppress the write. Target distance sent here is at least 1. | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |

## Ordinary follow

M is `fn_71009349bc`, `CMetroidCameraCtrl_Update_l9349bc.cpp`. It needs the +b0 → +10 link and reads frame dt.
E is `fn_7100935688`, `CMetroidCameraCtrl_Ease_l935688.cpp`. It takes dt as an argument.
Track names omit CCharClass. Samus movement is actor +208, its state +2d08. M also reads movement at +1f0.
See also `fn_7100df4610`, `UnkTU2553_Relocate_ldf4610.cpp` for the +208 → +2d08 path.
A is SpinJumpTrack. D is HangTrack off the magnet. See `fn_71009e75e8` and `fn_71009e12d0` in `src/clones/clones_03.cpp`
and class getters `7100d272e8`, `7100d029c8` in `data/functions/main_0d.csv`.
B repeats the spin track test and needs Air (state 1) with +19c positive. Magnet means [state 13](spider-magnet.md).
See `fn_71009e8524`, `fn_71009e6434` in L09e. Ledge below means D with animation outside an action containing
`hangclimb` (id +12f0 in the string table). H is +2e0.
Read animation +530 using `include/reflected/EAimDirection.h` (None 0, Up 1, FrontUp 2, Front 3, FrontDown 4, Down 5).
M uses 0 without a matching Samus animation. Follow aim +358 to animation +530 via `fn_710034e490`,
`UnkTU437_AimMode_l34e490.cpp`, `fn_710034a7b4`, `UnkTU437_TurnAim_l34a7b4.cpp`, `fn_710034f544` L034 and
`fn_7100c9a818`, `CSamusAimAction_ChooseAnimation_lc9a818.cpp`.
Both keys below match reflected CRC64 (ECMA polynomial 0xc96c5795d7870f42, all ones initially, no final XOR).
See `StrIdHash` in `CAccessPointCommanderComponent/UnkStrIdHashedInit.h`. The table in `fn_7100001570`
(`src/base/global/fn_7100001570.cpp`) is external. Its entries remain **unresolved** in this source.
E's weights are clamped to [0,1]. Error means absolute difference before that interpolation.

| Input | What it changes | Mark and source |
| --- | --- | --- |
| Reset | H = 280, horizontal rates 3, vertical shift rates 20, y smoothing 1 | proven, `fn_7100935a98`, `CMetroidCameraCtrl_Reset_l935a98.cpp` |
| Outside ball | Try model point `DC_Cam` (0xd280200dfa7467a3) with Samus movement. Without it or on lookup failure use the player point below. Subtract 28 from y. | proven, M |
| Fallback player point | Cached at player +3b4. When +3b0 is set, refresh from the object at +238 (its +40…48) or player +44/+54/+64, then clear +3b0. | proven, `fn_7100d7c9f4`, `src/lifted/lifted_0d7.cpp` |
| Ball movement | Actor translation unless MetroidCameraFollowMorphBallDCCamTrack and a successful lookup of that key. | proven, M |
| `floorslidefallinit` (0x5732a6bc3abead) and TweakGravityTrack | Hold prior y and store the difference at +3c4. Otherwise add the residue. Follow z is set to 0. Residue approaches zero at 100 units/s. | proven, M, `fn_7100935d94`, `CMetroidCameraCtrl_Update_ovb0020.cpp` |
| Nonempty list at +310 or IgnoreMetroidCameraOffsetsTrack | Zero the three offset targets +2c4, +2c8, +2cc. The rows below for setting them are on the other path. | proven, M, `fn_710002fb70` L002 |
| Movement | u, v = actor +1f0 movement speeds at +10c, +110 times 0.0010373297, zero if absent. Push = 450 × clamp(u, −1, 1). GhostDashTrack uses 450 × clamp(abs(u), 0, 1) × sign(matrix m[2]). | proven, M |
| Aim mode 2 or 3 and AnalogAimTrack | Requires aim, mode object and animation with the track. Angle at aim +2b8 in radians. Horizontal target ±150 cos(angle), negative sign for negative yaw. Aim scroll target H sin(angle). | proven, M |
| Other aim, off ledge and magnet | Look ahead 150 × sign(yaw) for diagonal aim or sideways facing (absolute yaw within 0.1 rad of π/2, excluding Up and Down). Otherwise side = 0. Without aim skip the side and scroll writes. Ball can override. | proven, M, `AheadOffset_l9349bc` |
| Other aim, ledge or magnet | With aim, the magnet gives 150 × sign(yaw) if its state field is 1 or 2 (+208 during MagnetSurfaceTransitionTrack, +1c0 otherwise). Fallback for either ledge or magnet gives that lead for FrontUp, Front or HangShotTrack, else 0. Both other-aim rows combine side with push by max for positive side, min otherwise. | proven, M, `fn_71009a60fc`, `fn_71009ae85c`, `fn_71009ae888`, `fn_71009ae798` L09a, `fn_7100c3c448`, `data/functions/main_0c.csv` |
| Other aim scroll | With Samus movement and neither D nor A, Up, FrontUp, FrontDown, Down request H × (1, 0.6, −0.6, −1) respectively. Multiply by 0.8 if +f9. With aim, other cases here request 0.00001. This scroll needs confinement and a collision object. | proven, M, `fn_7100764a50`, `CCameraBoundaryCtrl_Confine_l764a50.cpp` (assuming +180 reads +2bc) |
| Outside ball | Shift vertically by up to 180 before B. Target +2cc = clamp(v if positive else 0.7v, −1.9, 1.9) × 180/1.9. Target rates for x and shift are 3 and 20 without B. Grounded (movement present, +f9 clear) zeros the shift target even after B. | proven, M |
| B outside ball | t = clamp(0.5 × Air state field +19c, 0, 1). Multiply shift by 1 + 0.6t and another 1.2 for rising. Multiply shift rate by 1 − 0.6t. | proven, M, `fn_71009e8590` L09e |
| Ball +2288 = 3 | Overrides aim. Horizontal and vertical shift targets from u and v respectively, clamped to ±4.1493 then scaled by 270.5/4.1493. If +2fc is clear, copy both to current offsets too. Both target rates 50. Set +2fc. Aim scroll target +2c8 is 0.00001. | proven, M |
| Other ball modes | Half push, vertical shift 90 × clamp(v, −1.9, 0)/1.9, zero shift if +f9 clear. If +2fc was set, zero horizontal and shift targets and current offsets instead. Clear +2fc. Target rates 3 and 20. Ball aim scroll target 0.00001. | proven, M |
| Change form | +2f4 set to 0.1 entering ball, 0.05 leaving it on this path. | proven, M |
| Rate easing | First call the base helper, which requests an interpolation step if timed interpolation has time left. Reset then takes +148 and returns. Otherwise x and shift rates ease to their targets with weight 5dt, +2f4 toward +2f8 with 0.5dt. | proven, E, `fn_710076438c`, `CCameraBoundaryCtrl_b34.cpp` |
| Player present | Current x, aim scroll and vertical shift +2b8, +2bc, +2c0 ease with rate × dt × (1 − w + w × error/range). (rate,w,range) = (x rate,0.6,900), (3,0.3,2H), (vertical shift rate,0.8,360). | proven, E |
| Player present | +238 toward +244 per axis with weight dt × error, y weight also times +2f4. +254 interpolates from +250 toward +258 with weight dt × absolute difference between +254 and +258. | proven, E |
| Player animation | The TweakCameraDesiredInterpolationTrack getter returns fDesiredInterpolation, else −1. If bound to METROID +b8 this selects a positive track speed after the first two overrides. Exact slot binding unresolved. | proven query, `fn_71009359dc`, `CMetroidCameraCtrl_b45.cpp` |
| Slide and water | In M, E and the residue update, look to speeds, ground and track tests including the named fall hold. No separate liquid or general slide test identified there. Which actions carry those tracks remains unresolved. | unresolved, M, E, `fn_7100935d94`, `CMetroidCameraCtrl_Update_ovb0020.cpp` |

## Distance and visible box

| Quantity | Where it comes from | Mark and source |
| --- | --- | --- |
| [Sub-area request](rooms.md#camera-bounds) | Store at +3c0. Positive request goes to target +258 and destination z +70. Nonpositive uses logic +40 if available, else 1665.8074. | proven, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp` |
| Immediate setter and activation | With the immediate flag the setter writes the positive request or 2250 to +254 and the resolved distance to current z (+40). Without the flag it leaves both alone. Separately, activation starts +254 at the positive request or 2250. After base activation it sets +254 and +250 to current z. If the scene camera passed to activation has node z below 3000, that z replaces both, even with a positive request. The node is at argument +20. The component passes the scene camera via +128 when dispatched. Its binding is unresolved. E eases from +250 toward +258. | proven, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp`, `fn_710093484c`, `CMetroidCameraCtrl_Update_ovb0020.cpp`, E, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp`, `fn_71010ed948` L10e, `fn_71010ed98c`, `CCameraCtrl_Activate_l0ed98c.cpp`, `fn_7100206154`, `src/game_s1/fn_7100206294.cpp` |
| Logic range | Save +254 in +250. Outside the logic limits, replace +258 with a positive room request as is, otherwise clamp. Refresh destination FOV from logic +3c outside 0.001 tolerance. E.M.M.I. zoom can then replace +258 again. | proven, M |
| Boundary update | With +265 clear, add +150/+158/+160 results to +238 for the target and +168/+170/+178 results to +238 for the eye. Form destination direction from target minus eye before adding +268/+26c to eye x,y. Confinement and per-axis holds can then change position. | proven, `fn_71007643c0`, `CCameraBoundaryCtrl_Update_l7643c0.cpp` |
| METROID depth | M sets the follow target to z 0. With +160 returning 0 and +178 returning +254, the settled plane is z 0 and eye z is +254. | proven values, slot assignments unresolved, M, `fn_710076546c`, `fn_7100765484` L076 |
| Vertical shift | With +158 and +170 reading +2c0, both points rise together without tilting. Creation sets +26c to 85. With the −28 outside ball the flat centre is 57 above the chosen point before shifts, easing and confinement. | proven values, slot assignments unresolved, M, `fn_7100935bc4`, `fn_7100935bec`, scroll getter `fn_7100935bf4` L093, `fn_71010e2278`, `fn_71010e2278.cpp` |
| Flat box | d = eye.z − plane.z, centred at eye x,y. For whole horizontal FOV F degrees set h = Fπ/360 radians. Half-width = d tan(h). Confinement computes its own flat box even for a tilt. | proven, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp`, `fn_7100764a50`, `CCameraBoundaryCtrl_Confine_l764a50.cpp` |
| Boundary half-height | d tan(2 atan(tan(h/2)/a)). The vertical helper receives the horizontal **half** angle converted to degrees and halves its input again. a is a global scale initialized from a ratio and returned by `fn_7100132fa0`. | proven, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp`, `fn_7100217ee0`, `src/lifted/lifted_021.cpp`, `fn_7100132fa0` and `fn_7100132990`, `src/lifted/lifted_013.cpp`, `fn_7100132b80`, `malloc_init_ovb0042.cpp` |
| Inset | Confinement subtracts 40 from half-width and 24 from half-height. Boss update also requests flat inset corners from ViewCorners. | proven, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp`, `fn_7100764a50`, `CCameraBoundaryCtrl_Confine_l764a50.cpp`, `fn_710075012c`, `CBossCameraCtrl_Update_l75012c.cpp` |
| Scene perspective | Pass whole F to the vertical helper. Halve its result in radians for half-height d tan(h)/a under the assumptions below. | proven calculation, `fn_71001ba374`, `UnkTU244_UpdateProjection_l1ba374.cpp`, `fn_7100217ee0` L021, `fn_7100169604`, `src/base/UnkUnit199/UnkUnit199.cpp`, `MakePerspectiveFovMatrix`, `src/game_s1/fn_7100079a04.cpp` |

Assume flat perspective at 45°, plane z 0, scale and scene +94 both 16/9, +98 = 1 and +27e clear.
Rounded units. The projection extends 40 past each horizontal probe edge. The last column gives the
corresponding excess above and below. Actual aspect and screen visibility remain **unresolved**.

| Eye z | Scene projection | Boundary before inset | Inset probes | Extra at top and bottom each |
| ---: | ---: | ---: | ---: | ---: |
| 1000 | 828.43 × 465.99 | 828.43 × 453.23 | 748.43 × 405.23 | 30.38 |
| 1665.8074 | 1380.00 × 776.25 | 1380.00 × 754.99 | 1300.00 × 706.99 | 34.63 |
| 2250 | 1863.96 × 1048.48 | 1863.96 × 1019.76 | 1783.96 × 971.76 | 38.36 |
| 2630 | 2178.76 × 1225.55 | 2178.76 × 1191.99 | 2098.76 × 1143.99 | 40.78 |

[Check](camera_view.cpp) uses 16/9 and `tanf`/`atanf` stand-ins for flat corners and angles. It models opposing hits
arithmetically. It skips raycasts, tilt, runtime aspect, scene matrices and rendering.

```sh
g++ -std=c++17 -w -Iinclude -ffunction-sections -fdata-sections -Wl,--gc-sections \
  docs/systems/camera_view.cpp src/game/CCameraBoundaryCtrl/CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp \
  src/lifted/lifted_021.cpp -o /tmp/camera_view && /tmp/camera_view
```

## Zoom

T is CTunableMetroidCameraCtrl::refl_AddFields in `src/reflection/CMetroidCameraCtrl.cpp`. Its defaults are metadata.
Pairs map actor separation to camera z. M writes the walk result to +258.
E eases from +250 toward +258 and stores the result at +254.

| Input | Result | Mark and source |
| --- | --- | --- |
| Player +200, registry nonempty | With player +200 present, check the first registry entry. It must be non-null and resolve to a CEmmyAIComponent with an enabled owner (bEnabled at +1b4). Separation s uses all three translation axes. | proven, M, `CActor_InvokeGetter_bEnabled` (`710023e998`), `src/clones/clones_00.cpp`, `src/reflection/CActor.cpp` |
| `fn_7100df5740` true ([cloaked](emmi.md#optic-camouflage), CAbilityOpticCamouflage state 6 or state 7 with linked state 6) | After these checks, if cloaked, mix T +70 to +74 with clamp((s − T[68])/(T[6c] − T[68]), 0, 1). Otherwise, at any separation use the positive room request or T +64 (default 2630). This write follows the range check and can exceed the logic maximum. | proven, M, `fn_7100df5740`, `src/game_aca57c/fn_7100df5308.cpp` |
| DistanceZoomWalk | 1000–3000 → 2000–2630, fallback 2630. At s = 2000 the true path gives 2315 with those values. | default, T +64…74 and M |
| Phase1NoChase and Phase2 | 1000–3000 → 1600–2630 | default, T +34…40 and +54…60 |
| Phase1Chase | 1000–3000 → 2630–2630 | default, T +44…50 |
| Proximity | fZoomMinDistCamZ 1000, fZoomMaxDistCamZ 2630, fZoomMinCamDistToApplyOffsetX 700 | default, T +28…30 |
| Selectors | Searching src including lifted code for T’s global, 7172738c28 and the field names found M reading +64…74. No phase, chase or proximity selector found in that search. Treat the other pairs as metadata. | unresolved, M, T |
| Boss player box | Raise the player point by 84.65595 in ball. Add player +394 to height before halving. Extend half-size by 250 above and 200 below. Each side starts at 250, replaced on a mask 4 hit by absolute x separation from that side. Include targets with y offsets or boss +268 bounds, optional +7e0/+7e8 extensions and final boss +7d0 adjustment. | proven, `fn_710074fa64`, `CBossCameraCtrl_TargetsBox_l74fd08.cpp`, `fn_710074fd08`, `CBossCameraCtrl_TargetsBox_l74fd08.cpp` |
| Boss fit | With settings, player and targets, take max(half-width + x margin, (half-height + y margin) × 5/3), divide by tan(default FOV × π/360), clamp to settings +40…44. | proven, `fn_710074f2f0`, `CBossCameraCtrl_FramingDistance_l74f2f0.cpp` |
| Boss update | Both fits use the same margin pair `g_unk_710164aa70`. Logic settings supply the limits. Follow the box centre at player z. If max(clamped target, current distance) < raw fit + 0.001, adjust for player margins against the flat inset at destination FOV. Left wins over right and bottom over top. Margin values and guaranteed inclusion unresolved. | proven calculation, `fn_710075012c`, `CBossCameraCtrl_Update_l75012c.cpp`, `fn_710074f2f0`, `CBossCameraCtrl_FramingDistance_l74f2f0.cpp`, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp` |

## Authored cameras

L is `fn_7101051784`, `CLogicCamera_ReadBag_l051784.cpp`. P is `fn_71010e5da4`,
`CCameraComponent_ApplyController_l0e5da4.cpp`.
L supplies the fallbacks. Member names follow `data/reflection_fields.csv`.
Bag keys in order are `Controller`, `Static`, `Position`, `Dir`, `FovX`, `MinExtraZDist`, `MaxExtraZDist`,
`DefaultInterp` (**proven**, L and `CLogicCamera_InitStatics`, `CLogicCamera_StaticInit_l0532e0.cpp`).

| Field or request | Effect | Mark and source |
| --- | --- | --- |
| Controller and bStatic | Fallbacks METROID and false. With static and a match P sends v3Position and v3Dir via +a0 and +a8 (fallbacks origin and −z). This does not freeze METROID. Its boundary step rebuilds the destination. FIXED copies linked settings even with static false. | proven, L, P, `fn_71007643c0`, `CCameraBoundaryCtrl_Update_l7643c0.cpp`, `fn_71007e5ee0` L07e |
| fFovX | 45°. P writes the component default FOV. M also reads this as destination FOV. | proven, L, P, M |
| fMinExtraZDist, fMaxExtraZDist | Both fall back to 0. They limit the whole METROID distance. The setter can take the minimum directly. See the request and zoom exceptions above. | proven uses, L, M, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp` |
| fDefaultInterp | −1. P can pass it into the component on its settings path when argument `a` is true. | proven, L, P |
| Apply | P sends the settings via +100 on a match. With b true it requests an enabled controller unless already current and enabled, except ANIMATED. These settings have no expiry in P. Later applications can replace them. The controller can leave the list independently. | proven, P, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp` |
| Lua CreateLogicCamera, DeleteLogicCamera | Both use the manager’s +2290 registry. Delete and replacement call +10 on an existing non-null value before erasing the entry. Create calls +18 on the new object, assigns the id, inserts it and reads the bag on success. These bodies show registry changes. Switching through indirect calls remains unresolved. | proven requests, `CreateLogicCamera`, `UnkTU2666_lua_ovb0162.cpp`, `DeleteLogicCamera`, `UnkTU2666_lua_ovb0158.cpp`, `fn_7100df1ff4`, `UnkTU2553_Create_ldf1ff4.cpp`, `fn_7100df21e8`, `src/lifted/lifted_0df.cpp` |
| Reflected SetLogicCameraParams(name, immediate) | On successful name lookup call P with the supplied flag and both settings and activation enabled. By-id requests instead need a registered enabled controller. | proven, `fn_71010e64a4`, `CCameraComponent_Target_ovb0005.cpp`, `fn_71010e4168`, `CCameraComponent_Target_ovb0005.cpp`, `src/reflection/CCameraComponent.cpp`, `fn_71010e7828` L10e, `fn_71010e76f0`, `CCameraComponent_Target_ovb0005.cpp` |
| Start point | Nonempty sOnTeleportLogicCamera goes through name lookup to P with bOnTeleportLogicCameraRaw as immediate. Scenario load separately treats a dotted name as script and requests a resolved plain name immediately. | proven, `fn_710116c644`, `CCharClassStartPointComponent_Start_ovb0265.cpp`, `data/reflection_fields.csv`, `fn_7100df249c` L0df, `fn_7100df0544`, `UnkTU2553_LoadScenario_ldf0544.cpp` |
| Boss | With valid BOSS, active, no IgnoreBossCameraTrack, boss AI virtual +828() returning false, lock or `fn_71003ad694` true, linked camera and closed doors, apply through P deferred, then request by id with the caller’s flag. | proven, `fn_71003ae428`, `CBossAIComponent_UpdateCamera_l3ae428.cpp`, `fn_7100d06688`, `data/functions/main_0d.csv` |
| CCameraToRailLogicAction | With a camera holder, enable requests RAIL even if lookup fails. A matching controller and component set +2a0. Without the component an old rail can remain. The possessed update with player dereferences the link unchecked, unsafe if null. Disable drops RAIL and requests METROID. | proven, `CCameraToRailLogicAction_SwitchCameraToOrFromRail`, `CCameraToRailLogicAction_Step_b53.cpp`, `fn_7100a4dffc`, `CCameraToRailLogicAction_DropCameras_la4dffc.cpp`, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| Closest segment helper | Skips segments with all deltas below float epsilon in magnitude. Strictly closer wins. Fraction is distance along from first endpoint divided by length. Starts at index −1, fraction 0. | proven, `fn_7100c03dd0`, `SCameraRailNode_ClosestSegment_lc03dd0.cpp` |
| Player to rail | While possessed with player, Update passes player xyz to the closest helper. With >3 nodes, crossing between segments 0 and count − 2 copies the result to stored segment and fraction. Update then calls the draft `fn_71009d6d2c`, `drafts/game/CRailCameraCtrl/CRailCameraCtrl_StepAlongRail_l9d6d2c.cpp`. Final selection of index and stored fraction is unresolved. | unresolved, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| Endpoints | +28 count, +30 nodes at index and index + 1. Node +18 links to an object searched for the logic camera component. Controller lookup dereferences the resulting components without a null check. With both nodes and controllers resolved, METROID gets +48(0,true) and +d0(−1) on reset, otherwise +58 for positive dt. Other controllers get position, FIXED also direction, then +58(0). | proven, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| Pose | With valid endpoints, same logic component or fraction ≤ 0 takes A, else ≥ 1 takes B. One controller can take both settings. The interior pose contains position and direction only. Blend those fields, dividing direction by length + 0.0001. Missing node or controller can fall through to blending stored poses. Reset copies destination to current. | proven, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp`, `fn_71009d77cc`, `CRailCameraCtrl_BlendPose_l9d77cc.cpp` |

## Other cameras

These are individual entry, step or exit paths. A gate can permit entry without requesting it.
The standard boundary update tests +1a8. [Camera bounds](rooms.md#camera-bounds) establishes that
CCameraBoundaryCtrl and METROID return +264 there. The room table below cites both getters.
In `data/vtable_classes.csv`, 38 slots exclude +1a8. A count of 56 alone cannot identify its target.
Other +1a8 bindings and the candidate +60 finish bindings below remain **unresolved**. Animated confines separately.

| Controller | Start or step | End | Bounds | Mark and source |
| --- | --- | --- | --- | --- |
| Autofocus aim | Needs an owner handle with a target and a change of enable flag. Enabling requests +868 unless current id matches, then calls `fn_7100723408`. Possession calls CurrentScenario.OnAimCameraPossess. | Disabling current autofocus starts blend-out (+240, elapsed 0). After elapsed/duration > 1 the blend step drops autofocus and requests METROID. Otherwise disabling calls class removal directly. | No +1a8 | proven, `fn_7100dae000`, `CTunableAIManager_SetAimCamera_ldae000.cpp`, `CAutofocusAimCameraCtrl_OnPossess`, `CAutofocusAimCameraCtrl_Possess_ovb0116.cpp`, `fn_7100723120`, `CAutofocusAimCameraCtrl_DropCameras_l723120.cpp`, `fn_7100723464` L072, `fn_7100722ab8`, `CAutofocusAimCameraCtrl_BlendView_l722ab8.cpp` |
| Melee | The helper requires an actor with +1b8, valid target handle, target +240 melee, true flag and configuration. State 0, not busy, with holder and matching camera requests MELEE. State 2 sends FX and slow motion instead. | Block test below first. Otherwise needs player and one of missing aim, aim state 2, state 3 with +330 and gun present with +181 and +188 clear, or animation present without MeleeCameraAllowedTrack. | Conditional +1a8 | proven, `fn_7100352b14`, `UnkTU437_MeleeCamera_l352b14.cpp`, `fn_71003530d4`, `UnkTU437_DropCameras_l3530d4.cpp`, `fn_7100927954`, `CMeleeCameraCtrl_Allowed_ovb0088.cpp`, `fn_7100d18d48`, `data/functions/main_0d.csv` |
| Death | With player and argument, destination position starts at player minus direction times capped node distance (fallback cap 1665.8074), with METROID or BOSS offset path | No player or player life state (+1b8 → +70) other than 2. | No +1a8 | proven step, `fn_71007af5cc`, `fn_71007af5cc.cpp`, `fn_71007af8e4` L07a |
| Animated | Requires a bag and an ANIMATED class match. If +34 is set, replacement must be allowed (fallback true). A file registry miss clears the shot, sets state 2 and returns from play. The component still requests activation with a separate flag (fallback false). | Lua StopCameraAnimation checks the class. In states 0 or 1 the stop helper clears +599 and +59a, then calls the transition to state 2. Actual list removal remains unresolved without the +60 binding. | conditional, below | proven calls, `fn_71010e560c`, `CCameraComponent_PlayAnimated_l0e560c.cpp`, `fn_71010ea7cc`, `CAnimatedCameraCtrl_Play_l0ea7cc.cpp`, `fn_7100087850`, `src/base/UnkRegistry.cpp`, `fn_7101087620` L108, `fn_71010e51e4`, `CCameraComponent_Target_ovb0005.cpp`, `fn_71010ea4fc` L10e, `fn_71010e8ff8`, `CAnimatedCameraCtrl_Lifecycle_ovb0101.cpp` |
| Synchronized block | Start requests a nonempty FX preset, saves player x and angle if available and calls base activation. Frame takes the larger axis fit, raised to a larger nonnegative minimum if supplied. | +10 clear or +2e8 set. Also when direction > 0 and player left of line facing negative yaw, or direction < 0 and player right of line facing positive yaw. Cleanup requests FX removal. | Conditional +1a8 | proven, `fn_7100a20e00`, `CSynchronizedBlockCameraCtrl_Start_ovb0129.cpp`, `fn_7100a21140`, `CSynchronizedBlockCameraCtrl_Frame_la21140.cpp`, `fn_7100a20f64`, `CSynchronizedBlockCameraCtrl_Start_ovb0129.cpp`, `fn_7100a214fc`, `fn_7100a214fc.cpp` |
| E.M.M.I. floor slide | On a change to slide on, Proto requests +ee8 before the movement and input checks. Blend calls +48(false) then tests elapsed ≤ duration. | Off sets +1d8 on a matching controller and requests CAM_Default. The candidate finish test returns true on +10 clear or +1d8 set. If bound to +60, this ends the slide camera when checked at the front. | No +1a8 | proven tests, unresolved binding, `fn_71004fb4ec`, `CEmmyProtoAIComponent_SetFloorSlide_l4fb4ec.cpp`, `fn_71007d3504`, `CEmmyFloorSlideCameraCtrl_Blend_l7d3504.cpp`, `fn_71007d3698` L07d, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |

Animated confinement (`fn_71010ea3e4`, `CAnimatedCameraCtrl_Lifecycle_ovb0101.cpp`, **proven**) returns early on +265.
With +264 set it confines unless the target animation has CCharClassIgnoreCameraUseBoundariesTrack.
Play sets +264 from a bag flag (fallback true) AND a source being present
(`fn_71010ea7cc`, `CAnimatedCameraCtrl_Play_l0ea7cc.cpp`).

### Requests from gameplay

| Caller | When it requests a change | Mark and source |
| --- | --- | --- |
| Autofocus | Send the focus test to the enable helper. Both paths need a player and aim state 2 (+2b0 → +50 → +10). With bForceActivation require Samus movement (+208), +f9 clear, movement virtual +3b8() returning false and no HangTrack. | proven, `fn_7100dad7d4`, `CTunableAIManager_UpdateAimFocus_ldad7d4.cpp`, `fn_71009e12d0`, `src/clones/clones_03.cpp` |
| Autofocus without force | Require CAbilityEnergyWave mode 6 (also via non-null substate of mode 7), nonempty list and first entry data +30 set. For current autofocus blending out, require elapsed +1d8 / fInterpolationSpeed ≥ fInterpolationInterruptFactor. Finally require the forced movement checks and no action containing `fallend`. | proven, `fn_7100dad7d4`, `CTunableAIManager_UpdateAimFocus_ldad7d4.cpp`, `fn_7100dadf20` in that file, `fn_7100df5460`, `UnkTU2553_Manager_ovb0205.cpp`, `fn_7100303134`, `data/functions/main_03.csv`, `fn_7100722ab8`, `CAutofocusAimCameraCtrl_BlendView_l722ab8.cpp` |
| Melee against a boss | With boss AI, component +288 → +58 set and no CCharClassIgnoreAutoLockOnMeleeTrack on the hit actor’s animation (+220), require owner movement (+1f0) absent or its +f9 clear, or owner +208 present and passing `fn_71009e6434`. With owner +2b0, call the melee helper with true. | proven, `fn_710092a3ac`, `CMeleeComponent_Perform_l92a3ac.cpp`, `fn_7100352b14`, `UnkTU437_MeleeCamera_l352b14.cpp` |
| Relative camera animation event | With a target pointer and camera component, build a bag and call the animated path. Set the activation flag to `!bInitialInterp` OR `bRawChange`, and replacement permission to `bReplaceCurrentCameraAnimation`. | proven, `fn_7100bda920`, `CCharClassSetRelativeCameraAnimationBaseEvent/fn_7100bda920.cpp`, `fn_71010e560c`, `CCameraComponent_PlayAnimated_l0e560c.cpp` |
| Proto tutorial | In the tutorial branch, look up movement state 3 (floor slide) in Samus’s state list. Finding it does not require it to be current. If found, slow-motion flag clear and x separation < 220 in magnitude, request slide on and set the flag. | proven, `fn_71004fbd00`, `CEmmyProtoAIComponent_TutorialStep_l4fbd00.cpp`, `FindState`, `include/base/UnkCountedArray.h` |
| Proto tutorial exit | In that branch, with the state’s +1f8 list empty, require owner x greater than target x with target matrix m[2] negative, or owner x less than target x with m[2] positive. If absolute x separation exceeds tunable +228, request slide off and clear the tutorial flag. | proven, `fn_71004fbd00`, `CEmmyProtoAIComponent_TutorialStep_l4fbd00.cpp`, `fn_710002fb70` L002 |
| Branch defaults | bForceActivation false selects the nonforced tests. The elapsed clock adds dt. At duration 0.5 s and interrupt factor 0.7, reentry requires at least 0.35 s of blend-out. Proto tunable +228 (`fGrabTutoCameraDistance`) defaults to 120. | default, `CTunableAutofocusAimCameraCtrl::refl_AddFields`, `src/reflection/CAutofocusAimCameraCtrl.cpp`, `CTunableEmmyProtoAIComponent::refl_AddFields`, `src/reflection/CCharClassEmmyProtoAIComponent.cpp`, `data/reflection_fields.csv` |
| Autofocus clearance | From the converted point cast toward absolute (−100000, 0), then (+100000, 0). Both need mask 1. Width = right hit x − left hit x. Positive facing puts the right side ahead, otherwise left. On success the blend uses the ahead distance to place its goal. Aim also calls this helper. | proven, `fn_71010e6680`, `CCameraComponent_Measure_l0e6680.cpp`, `fn_7100722ab8`, `CAutofocusAimCameraCtrl_BlendView_l722ab8.cpp`, `fn_7100345464`, `UnkTU437_ClearanceAhead_l345464.cpp` |

## Shake

| Kind or caller | Change or request | Mark and source |
| --- | --- | --- |
| CrossShake | Position along side and up | proven, `fn_71010f1544`, `CCameraFX_CrossShake_Step_l0f1544.cpp` |
| MotionShake | Position along side, up and forward. A zero input vector gives zero displacement here. Use the directional Lua request for motion. | proven, `fn_71010f1e24`, `fn_71010f1e24.cpp` |
| OscillationShake | Position offsets reverse at randomized limits | proven, `fn_7100767ba0`, `CCameraFX_OscillationShake_Update_l767ba0.cpp` |
| RandShake | Position and roll | proven, `fn_71010f2918`, `fn_71010f2918.cpp` |
| RotationShake | Uses the same input vector (x,y,z) as MotionShake. For positive `fAmplitude` the angle offsets in degrees scale (−y,−x,z) by the shake amount × amplitude / (vector length + 0.0001). The ordinary Lua call adds no turn with its zero vector. With `bCentered` (default false) and a player present, this branch sets position to −length(old position) × new direction, relative to world origin. | proven, reflected default, `fn_71010f323c`, `CCameraFX_RotationShake_Apply_l0f323c.cpp`, `data/reflection_fields.csv`, `CCameraFX_RotationShake::refl_AddFields`, `src/reflection/CCameraFX_RotationShake.cpp`, `fn_71010f1e24`, `fn_71010f1e24.cpp`, Lua row below and `include/game/UnkZeroVec_b0012.h` |
| SteadyCamera | Its candidate finish test returns false. Tries sway and drift in turn. Each perturbs and normalizes direction with a length + 0.0001 divisor if its x and y ranges are both positive. | proven, `fn_7100769408`, `CCameraFX_SteadyCamera_Sway_l769408.cpp`, `fn_71007696f4` L076 |
| Lua PlayCameraFXPreset and PlayDirectionalCameraFXPreset | Ordinary parses `s` and supplies a zero vector. Directional parses `sv` for name and vector. Both call `fn_7100e038b0` with fourth argument zero. Lookup success stores the vector at +18…20 before requesting the effect. | proven, `PlayCameraFXPreset`, `UnkTU2666_lua_ovb0159.cpp`, `PlayDirectionalCameraFXPreset`, `UnkTU2666_lua_ovb0159.cpp`, `fn_7100e038b0` L0e0 |
| Cross, motion, oscillation, random and rotation | Advance by the lesser of dt and the timer step at +44. Set finished when elapsed exceeds nonnegative fTime. A negative duration bypasses this expiry. | proven, `fn_71010f3eb0` L10f, `fn_7100080e30` L008, `data/reflection_fields.csv` |
| Lua StopCameraFXPreset | On a successful lookup with a non-null effect, immediately unlink and free the first matching list node if present. Call the effect’s +48 even if no node matched. | proven, `StopCameraFXPreset`, `UnkTU2666_lua_ovb0158.cpp`, `fn_7100e03a78` L0e0, `fn_71010e48d0`, `CCameraComponent_RemoveListener_l0e48d0.cpp` |
| CCharClassCameraFXPresetEvent | Same request with parameters and optional target position. Requires nonempty id, player and player +1b8. Mode 2 rejects any target other than the player, including null. | proven, `CCharClassCameraFXPresetEvent_SendPresetWithDirection`, `CCharClassCameraFXPresetEvent_Send_ovb0094.cpp` |
| Demolition block damage | Hit path sends nonempty event id with hit +78 to that same function. Which shake a named preset produces is unresolved. | proven request, `fn_71008c6bcc`, `CDemolitionBlockLifeComponent_TakeHit_l8c6bcc.cpp` |

## What a new room needs

See [Camera bounds](rooms.md#camera-bounds) for records, rays, area transitions and easing.

| Setting | Why | Without it or outside range | Mark and source |
| --- | --- | --- | --- |
| Camera distance | Choose d for the subject plane before sizing bounds | Nonpositive request can take the logic minimum, even when it is zero | proven, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp`, L |
| Logic range and FOV | Both change the box M aims for | A zero range can clamp a target to zero without a positive request. FOV falls back to 45°. | proven, M, L |
| Boundary checks | With +265 clear, the standard update calls confinement if +1a8 allows it. For the boundary base and METROID this returns +264, initially true. See [Camera bounds](rooms.md#camera-bounds) for the bindings. The +1a8 targets for BOSS, MELEE, SYNCRONIZEDBLOCK and PUREFOLLOW remain unresolved. COMMANDERDROP uses the standard update below progress 0.85. At 0.85 or above it calls confinement directly if +264 is set. | RAIL sets +265 and skips this confinement. FIXED and CHASING lack +1a8. See Other cameras for the rest. | proven tests and documented base and METROID bindings, `fn_71007643c0`, `CCameraBoundaryCtrl_Update_l7643c0.cpp`, `fn_7100935680`, `src/lifted/lifted_093.cpp`, `fn_7100763ed4`, `fn_7100763ed4.cpp`, `fn_71009d799c`, `CRailCameraCtrl_Ctor_ovb0049.cpp`, `fn_7100750b4c` L075, `data/vtable_classes.csv`, `fn_71007986ac`, `CChozoCommanderDropCameraCtrl_Update_ovb0109.cpp` |
| Controller priority | Choose a controller that can take the front. RAIL steps FIXED endpoints directly. | At initial priorities a direct FIXED request stays behind a listed METROID. Static cannot fix this. | proven, priority table, P, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp`, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| Small rectangular area | Size the area for the inset probes. In the flat 2250 example above, the picture can extend about 40 units past each side and 38 above and below when the probes just fit. No translation can fit a positive probe box inside a smaller rectangle. | For one axis with inward walls, hits on both sides and equal offsets within each pair, the ordinary sum reflects x to left + right − wanted x. The same reflection in y is undone if both still hit after the one-unit inset on the vertical recheck. For example on [0,100], centre 43 with half-size 63 goes to 57, then back to 43 on y with half-size 62. Assume no scroll, history mixing, axis holds or other clipping. | proven geometry and probe, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp`, `fn_7100764a50`, `CCameraBoundaryCtrl_Confine_l764a50.cpp`, `fn_71007659f8`, `CCameraBoundaryCtrl_Probe_l7659f8.cpp` |
| Forced minimum | Confinement corrects x and y. Neither its push nor M’s distance calculation fits z to the width or height available. | Do not count on a small room bringing the view nearer. Test coverage at the largest intended d. | proven for these paths, `fn_7100764a50`, `CCameraBoundaryCtrl_Confine_l764a50.cpp`, M |
