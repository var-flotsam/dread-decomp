# Camera

Where the view goes in 2.1.0. Marks as in [README](README.md). Lengths are engine units, y points up. M reads the frame timer’s dt, E takes dt as an argument (see Ordinary follow).
Offsets are hexadecimal bytes. Sources give function and file (under `src/game/` search by basename, lifted and table paths given separately).
The rail placement draft `fn_71009d6d2c` is **unresolved**.

## In short

- At 45° with **2250 units between the eye and subject plane** along z, the flat helper gives about **1864 × 1020** assuming 16:9. With plane z = 50 this needs eye z = 2300. This estimates boundary geometry, not rendered visibility.
- Follow point, destination view, current view and shaken scene view are distinct. Moving one need not move the others that step.
- The priority list can retain a camera underneath another. Two rail endpoints can use different settings on the same controller.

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

The id table (`fn_7100031894`, `src/tables/strid_table_7100031894.cpp`) gives these strings. A name in that table doesn't establish a live instance.

| Entry | Id or use | Mark and source |
| --- | --- | --- |
| +17e0, +17e8, +1d30 | METROID, FIXED, RAIL | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp`, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| +7c8, +868, +998, +ee8, +1780 | ANIMATED, AUTOFOCUS AIM CAMERA, BOSS, EMMYFLOORSLIDE, MELEE | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp` |
| +1080 | FREECAMERA, looked up on the free-camera path | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp`, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| +1c08 | PHOTOMODECAMERA | proven, `fn_7100031894`, `src/tables/strid_table_7100031894.cpp` |

| Step | What changes | Mark and source |
| --- | --- | --- |
| Activate | Immediate if requested or either global test passes. First set +98 on registered controllers. Already first and deferred reads the bound scene into the current view if present, then returns. For insertion set +98 to the inverse of immediate and remove any prior occurrence. | proven, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp`, `fn_71010ee048`, `src/lifted/lifted_10e.cpp` |
| Insert | Higher priority first, new wins ties. +30 on empty or insert-before, +70 also on tail append. A displaced head gets +38 and, if flagged, +78 and removal. A new head calls the binding helper, which can clear +ac and skip +128. | proven, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp`, `fn_71010ed948`, `src/lifted/lifted_10e.cpp` |
| Immediate | With the active scene on the front path, copy the pose, FOV, roll and target distance to the scene. | proven, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp` |
| Finish | Erase null heads without counting them as finished. Finished (+60) heads get +78 on removal. DropFinished calls +38 on the first finished one. Update calls +38 for each bound finished head, first copying pose, roll and distance (minimum 1) if scene +27e is clear, omitting FOV. After finished removals a survivor gets the binding helper with true in DropFinished, false in Update. Removing the last finished head can leave Update’s local controller pointing at the removed entry. | proven, `fn_71010e3940`, `CCameraComponent_DropFinished_l0e3940.cpp`, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| Step | Update requires the `fn_710024fbc8` test, no disable timer expiring this step, a scene camera and a non-null local controller. Ignoring slow motion divides dt by time scale. Call +58(dt). If the head changed, the loop assumes a valid new head to step. | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| Speed | Positive controller target, then override if its remaining time is positive after subtracting dt, then positive controller +b8 result, then component default. Nonnegative change speed gives a blend weight based on dt × change speed. | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |
| Base settings | Both FOVs 45°, mode 1, period 0.15. METROID sets priority 1, mode 1, period 0. | proven constructor writes, `fn_71010ed044`, `CCameraCtrl_Ctor_l0ed044.cpp`, `fn_7100934724`, `CMetroidCameraCtrl_Ctor_b52.cpp` |
| Base blend | Negative fraction copies, otherwise cap at 1. Position snaps for differences under 0.0001 on all axes. Blend direction and up with length + 0.0001 divisor, interpolate scalar fields. | proven, `fn_71010ee5d8`, `CCameraCtrl_BlendView_l0ee5d8.cpp` |
| Elapsed time | A common switch duration from the period or speed alone is unresolved. The component dispatches through +58 and rail even steps some endpoints with zero dt. | unresolved, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp`, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| Output | Apply FX (+30), remove expired entries (+38, +48). Scene parameter +27e can suppress the write. Target distance sent here is at least 1. | proven, `fn_71010e3af0`, `CCameraComponent_Update_l0e3af0.cpp` |

## Ordinary follow

M is `fn_71009349bc`, `CMetroidCameraCtrl_Update_l9349bc.cpp`. E is `fn_7100935688`, `CMetroidCameraCtrl_Ease_l935688.cpp`. M calls `fn_7100764388` before requiring the +b0 then +10 link for the rest of its body.
In M, A, B and hanging below mean the results of `fn_71009e75e8`, `fn_71009e8524`, `fn_71009e6434` on the grab component.
D means `fn_71009e12d0` there and not hanging. Track names omit CCharClass. H is +2e0. In other aim, state is from CSamusAnimationComponent, else 0. Leaving means animation and grab present, D true and the action-name test against id table +12f0 false.
E's weights are clamped to [0,1]. Error means absolute difference before that interpolation.

| Input | What it changes | Mark and source |
| --- | --- | --- |
| Reset | H = 280, horizontal rates 3, pitch rates 20, y smoothing 1 | proven, `fn_7100935a98`, `CMetroidCameraCtrl_Reset_l935a98.cpp` |
| Outside ball | For +244, try model key `0xd280200dfa7467a3` if grab exists. Without grab or on failure take the point returned by `fn_7100d7c9f4`. Subtract 28 from y. | proven, M |
| Fallback player point | Cached at player +3b4. When +3b0 is set, refresh from the object at +238 (its +40…48) or player +44/+54/+64, then clear +3b0. | proven, `fn_7100d7c9f4`, `src/lifted/lifted_0d7.cpp` |
| Ball movement | Actor translation unless MetroidCameraFollowMorphBallDCCamTrack and a successful lookup of that key. | proven, M |
| Action test `0x5732a6bc3abead` and TweakGravityTrack | Hold prior y and store the difference at +3c4. Otherwise add the residue. Follow z is set to 0. Residue approaches zero at 100 units/s. | proven, M, `fn_7100935d94`, `CMetroidCameraCtrl_Update_ovb0020.cpp` |
| Timer test or IgnoreMetroidCameraOffsetsTrack | Zero the three offset targets +2c4, +2c8, +2cc. The rows below for setting them are on the other path. | proven, M |
| Movement | u, v = movement +10c, +110 times 0.0010373297, both zero without movement. Push = 450 × clamp(u, −1, 1). GhostDashTrack instead uses 450 × clamp(abs(u), 0, 1) × sign(matrix m[2]). | proven, M |
| Aim mode 2 or 3 and AnalogAimTrack | Requires aim, mode object and animation with the track. Angle at aim +2b8 in radians. Horizontal target ±150 cos(angle), negative sign for negative yaw. Vertical target H sin(angle). | proven, M |
| Other aim, neither leaving nor hanging | With aim, side = 150 × sign(yaw) for states 2,4 or sideways (absolute yaw within 0.1 rad of π/2 excluding 1,5), else zero. Without aim this block skips +2c4 and +2c8 writes. Ball can still override. | proven, M, `AheadOffset_l9349bc` |
| Leaving or hanging | Other aim present. Hanging without leaving takes side first if `fn_71009ae85c(mode) ? fn_71009ae888(mode) : fn_71009ae798(mode)` passes. Fallback takes side for states 2,3 or HangShotTrack, else zero. Both other-aim paths use max(side,push) if side > 0, otherwise min(side,push). | proven, M |
| Other aim, grab present, neither D nor A | States 1,2,4,5 give H times 1, 0.6, −0.6, −1 respectively, another factor 0.8 if grab +f9. Other states and a failed grab gate here use 0.00001. | proven, M |
| Outside ball | Pitch target = clamp(v if positive else 0.7v, −1.9, 1.9) × 180/1.9. Target rates +2e8 and +2f0 are 3 and 20 without B. Movement present with +f9 clear zeros the pitch target after that adjustment. | proven, M |
| B outside ball | t = clamp(0.5 × `fn_71009e8590` result, 0, 1). Multiply pitch by 1 + 0.6t and another 1.2 for positive input. Multiply pitch rate by 1 − 0.6t. | proven, M |
| Ball +2288 = 3 | Overrides aim. Horizontal and pitch targets from u and v respectively, clamped to ±4.1493 then scaled by 270.5/4.1493. If +2fc is clear, copy both to current offsets too. Both target rates 50. Set +2fc. Vertical target +2c8 is 0.00001. | proven, M |
| Other ball modes | Half push, pitch 90 × clamp(v, −1.9, 0)/1.9, zero pitch if +f9 clear. If +2fc was set, zero horizontal and pitch targets and current offsets instead. Clear +2fc. Target rates 3 and 20. Ball vertical target 0.00001. | proven, M |
| Change form | +2f4 set to 0.1 entering ball, 0.05 leaving it on this path. | proven, M |
| Rate easing | First call the base helper, which requests an interpolation step if timed interpolation has time left. Reset then takes +148 and returns. Otherwise x and pitch rates ease to their targets with weight 5dt, +2f4 toward +2f8 with 0.5dt. | proven, E, `fn_710076438c`, `CCameraBoundaryCtrl_b34.cpp` |
| Player present | Current offsets +2b8, +2bc, +2c0 ease with rate × dt × (1 − w + w × error/range). (rate,w,range) = (x rate,0.6,900), (3,0.3,2H), (pitch rate,0.8,360). | proven, E |
| Player present | +238 toward +244 per axis with weight dt × error, y weight also times +2f4. +254 interpolates from +250 toward +258 with weight dt × absolute difference between +254 and +258. | proven, E |
| Player animation | TweakCameraDesiredInterpolationTrack query returns fDesiredInterpolation on success, else −1. Its binding to +b8 is unresolved from this getter and the component step. | proven query, `fn_71009359dc`, `CMetroidCameraCtrl_b45.cpp` |
| Slide and water | Which combinations of movement fields and tracks a slide or immersion selects is unresolved from the movement and track branches in M and the easing in E. | unresolved, M, E |

## Distance and visible box

| Quantity | Where it comes from | Mark and source |
| --- | --- | --- |
| [Sub-area request](rooms.md#camera-bounds) | Store at +3c0. Positive request goes to target +258 and destination z +70. Nonpositive uses logic +40 if available, else 1665.8074. | proven, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp` |
| Immediate flag there | Also set current z +40 to that result. Smoothed +254 instead gets the positive request or 2250, before fallback. | proven, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp` |
| Logic range | M copies +254 to +250. If +258 lies outside [+40,+44] of the logic camera, substitute a positive request or clamp. Refresh destination FOV from logic +3c outside 0.001 tolerance. Later zoom can overwrite +258. | proven, M |
| Boundary update | With +265 clear, add +150/+158/+160 results to +238 for the target and +168/+170/+178 results to +238 for the eye. Form destination direction from target minus eye before adding +268/+26c to eye x,y. Confinement and per-axis holds can then change position. | proven, `fn_71007643c0`, `CCameraBoundaryCtrl_Update_l7643c0.cpp` |
| Flat box | d = eye.z − plane.z, centred at eye x,y on plane.z. Whole horizontal FOV F in degrees gives half-angle h = Fπ/360 radians. Half-width = d tan(h). | proven, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp` |
| Half-height | d tan(2 atan(tan(h/2)/a)). The vertical helper receives the horizontal **half** angle converted to degrees and halves its input again. a is a global scale initialized from a ratio and returned by `fn_7100132fa0`. | proven, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp`, `fn_7100217ee0`, `src/lifted/lifted_021.cpp`, `fn_7100132fa0` and `fn_7100132990`, `src/lifted/lifted_013.cpp`, `fn_7100132b80`, `malloc_init_ovb0042.cpp` |
| Inset | Subtract 40 from each horizontal half-extent and 24 from each vertical one. Tilted views use a separate plane intersection and projection path. | proven, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp` |

Computed from that flat branch with F = 45°, scale a **assumed** to be 16/9, plane z = 50. Width × height in units, rounded. **Proven** for these inputs by `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp` and `fn_7100217ee0`, `src/lifted/lifted_021.cpp`.

| d | Full | Inset used for probing |
| ---: | ---: | ---: |
| 1000 | 828.43 × 453.23 | 748.43 × 405.23 |
| 1665.8074 | 1380.00 × 754.99 | 1300.00 × 706.99 |
| 2250 | 1863.96 × 1019.76 | 1783.96 × 971.76 |
| 2630 | 2178.76 × 1191.99 | 2098.76 × 1143.99 |

[Check](camera_view.cpp) from the repository root. It substitutes the scale and math imports and traps on the unused plane calls.

```sh
g++ -std=c++17 -w -Iinclude -ffunction-sections -fdata-sections -Wl,--gc-sections \
  docs/systems/camera_view.cpp src/game/CCameraBoundaryCtrl/CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp \
  src/lifted/lifted_021.cpp -o /tmp/camera_view && /tmp/camera_view
```

## Zoom

T is CTunableMetroidCameraCtrl::refl_AddFields in `src/reflection/CMetroidCameraCtrl.cpp`. Its defaults are metadata.
For each pair the first range is actor separation and the second gives camera z targets. M writes the walk result to +258. E eases from +250 toward +258 and stores the result at +254.

| Input | Result | Mark and source |
| --- | --- | --- |
| Player +200, registry nonempty | M requires a non-null first entry, a CEmmyAIComponent type match, an owner and owner +1b4. Separation s uses all three translation axes. | proven, M |
| `fn_7100df5740` true ([cloaked](emmi.md#optic-camouflage), CAbilityOpticCamouflage state 6 or state 7 with linked state 6) | Set +258 by mixing T +70 to +74 with clamp((s − T[68])/(T[6c] − T[68]), 0, 1). False takes positive +3c0 else T +64. | proven, M, `fn_7100df5740`, `src/game_aca57c/fn_7100df5308.cpp` |
| DistanceZoomWalk | 1000–3000 → 2000–2630, fallback 2630. At s = 2000 the true path gives 2315 with those values. | default, T +64…74 and M |
| Phase1NoChase and Phase2 | 1000–3000 → 1600–2630 | default, T +34…40 and +54…60 |
| Phase1Chase | 1000–3000 → 2630–2630 | default, T +44…50 |
| Proximity | fZoomMinDistCamZ 1000, fZoomMaxDistCamZ 2630, fZoomMinCamDistToApplyOffsetX 700 | default, T +28…30 |
| Selectors | Searching for T's global and field names in game and lifted code leaves phase, chase and proximity selection unresolved. The cloak test selects the walk calculation above. | unresolved, M, T |
| Boss player box | Raise the player point by 84.65595 in ball. Add player +394 to height before halving. Extend half-size by 250 above and 200 below. Each side starts at 250, replaced on a mask 4 hit by absolute x separation from that side. Include targets with y offsets or boss +268 bounds, optional +7e0/+7e8 extensions and final boss +7d0 adjustment. | proven, `fn_710074fa64`, `CBossCameraCtrl_TargetsBox_l74fd08.cpp`, `fn_710074fd08`, `CBossCameraCtrl_TargetsBox_l74fd08.cpp` |
| Boss fit | With settings, player and targets, take max(half-width + x margin, (half-height + y margin) × 5/3), divide by tan(default FOV × π/360), clamp to settings +40…44. | proven, `fn_710074f2f0`, `CBossCameraCtrl_FramingDistance_l74f2f0.cpp` |
| Boss update | The followed point +244 starts at box centre x,y and player z. If max(clamped target, current distance) < raw fit + 0.001, test player margins against the flat inset box at destination FOV +8c. A left correction skips right, a bottom correction skips top. Full inclusion and per-fight margin and limits remain unresolved. | proven calculation, `fn_710075012c`, `CBossCameraCtrl_Update_l75012c.cpp`, `fn_710074f2f0`, `CBossCameraCtrl_FramingDistance_l74f2f0.cpp`, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp` |

## Authored cameras

L is `fn_7101051784`, `CLogicCamera_ReadBag_l051784.cpp`. P is `fn_71010e5da4`, `CCameraComponent_ApplyController_l0e5da4.cpp`. L supplies the fallbacks. The table uses CLogicCamera members from `data/reflection_fields.csv`.
The bag keys in read order are `Controller`, `Static`, `Position`, `Dir`, `FovX`, `MinExtraZDist`, `MaxExtraZDist`, `DefaultInterp` (**proven**, L and `CLogicCamera_InitStatics`, `CLogicCamera_StaticInit_l0532e0.cpp`).

| Field or request | Effect | Mark and source |
| --- | --- | --- |
| Controller and bStatic | Fallbacks METROID and false. If static and the matching controller is found, P sends the supplied v3Position and v3Dir through +a0 and +a8. Their fallbacks are (0,0,0) and (0,0,−1). | proven, L, P |
| fFovX | 45°. P writes the component default FOV. M also reads this as destination FOV. | proven, L, P, M |
| fMinExtraZDist, fMaxExtraZDist | Both 0. M uses these as limits and the distance setter can read the minimum directly. A general additive rule is unresolved. | proven uses, L, M, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp` |
| fDefaultInterp | −1. P can pass it into the component on its settings path when argument `a` is true. | proven, L, P |
| Apply | With argument `b` true a registered enabled controller can be promoted. Same enabled current controller can skip this except ANIMATED. Removal follows the list rules above. | proven, P, `fn_71010e41e0`, `CCameraComponent_Activate_l0e41e0.cpp` |
| Lua CreateLogicCamera, DeleteLogicCamera | Both use the manager’s +2290 registry. Delete and replacement call +10 on an existing non-null value before erasing the entry. Create calls +18 on the new object, assigns the id, inserts it and reads the bag on success. These bodies show registry changes. Switching through indirect calls remains unresolved. | proven requests, `CreateLogicCamera`, `UnkTU2666_lua_ovb0162.cpp`, `DeleteLogicCamera`, `UnkTU2666_lua_ovb0158.cpp`, `fn_7100df1ff4`, `UnkTU2553_Create_ldf1ff4.cpp`, `fn_7100df21e8`, `src/lifted/lifted_0df.cpp` |
| Named switch | Look up by string, then call P with both settings and activation enabled on success. By-id requests instead need a registered, enabled controller. | proven, `fn_71010e64a4`, `CCameraComponent_Target_ovb0005.cpp`, `fn_71010e4168`, `CCameraComponent_Target_ovb0005.cpp` |
| CCameraToRailLogicAction | With holder, enabling requests RAIL even if controller lookup fails. On a valid type and component it sets +2a0. Disabling drops the rail and requests METROID. | proven, `CCameraToRailLogicAction_SwitchCameraToOrFromRail`, `CCameraToRailLogicAction_Step_b53.cpp`, `fn_7100a4dffc`, `CCameraToRailLogicAction_DropCameras_la4dffc.cpp` |
| Closest segment helper | Skips segments with all deltas below float epsilon in magnitude. Strictly closer wins. Fraction is distance along from first endpoint divided by length. Starts at index −1, fraction 0. | proven, `fn_7100c03dd0`, `SCameraRailNode_ClosestSegment_lc03dd0.cpp` |
| Player to rail | While possessed with player, Update passes player xyz to the closest helper. With >3 nodes, crossing between segments 0 and count − 2 copies the result to stored segment and fraction. Update then calls the draft `fn_71009d6d2c`, `drafts/game/CRailCameraCtrl/CRailCameraCtrl_StepAlongRail_l9d6d2c.cpp`. Final selection of index and stored fraction, is unresolved. | unresolved, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| Endpoints | +28 count, +30 nodes at index and index + 1. Node +18 links to an object searched for the logic camera component. Controller lookup dereferences the resulting components without a null check. With both nodes and controllers resolved, METROID gets +48(0,true) and +d0(−1) on reset, otherwise +58 for positive dt. Other controllers get position, FIXED also direction, then +58(0). | proven, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp` |
| Pose | With valid endpoints, same logic component or fraction ≤ 0 takes A, else ≥ 1 takes B. One controller can take both settings. The interior pose contains position and direction only. Blend those fields, dividing direction by length + 0.0001. Missing node or controller can fall through to blending stored poses. Reset copies destination to current. | proven, `fn_71009d6638`, `CRailCameraCtrl_Update_l9d6638.cpp`, `fn_71009d77cc`, `CRailCameraCtrl_BlendPose_l9d77cc.cpp` |

## Other cameras

These are individual entry, step or exit paths. A gate can permit entry without requesting it.
For these examples the binding to boundary slot +1a8 remains **unresolved** from the listed bodies and
the boundary update (`fn_71007643c0`, `CCameraBoundaryCtrl_Update_l7643c0.cpp`). Animated has a separate confinement path.

| Controller | Start or step | End | Bounds | Mark and source |
| --- | --- | --- | --- | --- |
| Autofocus aim | Needs an owner handle with a target and a change of enable flag. Enabling requests +868 unless current id matches, then calls `fn_7100723408`. Possession calls CurrentScenario.OnAimCameraPossess. | Disable with current autofocus calls `fn_7100723464`, otherwise calls the class removal helper, passing null if the holder is absent. | unresolved | proven, `fn_7100dae000`, `CTunableAIManager_SetAimCamera_ldae000.cpp`, `CAutofocusAimCameraCtrl_OnPossess`, `CAutofocusAimCameraCtrl_Possess_ovb0116.cpp`, `fn_7100723120`, `CAutofocusAimCameraCtrl_DropCameras_l723120.cpp` |
| Melee | The helper requires an actor with +1b8, valid target handle, target +240 melee, true flag and configuration. State 0, not busy, with holder and matching camera requests MELEE. State 2 sends FX and slow motion instead. | Can remove existing melee entries before replacement | unresolved | proven, `fn_7100352b14`, `UnkTU437_MeleeCamera_l352b14.cpp`, `fn_71003530d4`, `UnkTU437_DropCameras_l3530d4.cpp` |
| Death | With player and argument, destination position starts at player minus direction times capped node distance (fallback cap 1665.8074), with METROID or BOSS offset path | unresolved | unresolved | proven step, `fn_71007af5cc`, `fn_71007af5cc.cpp` |
| Animated | Requires a bag and ANIMATED class match. If +34 is set, check replacement permission (fallback true). Call `fn_71010ea7cc`, then request activation with a separate flag (fallback false). | Lua StopCameraAnimation requests stop via class-checked lookup. Immediate removal unresolved. | conditional, below | proven, `fn_71010e560c`, `CCameraComponent_PlayAnimated_l0e560c.cpp`, `fn_7101087620`, `src/lifted/lifted_108.cpp`, `fn_71010e51e4`, `CCameraComponent_Target_ovb0005.cpp` |
| Synchronized block | Start requests a nonempty FX preset, saves player x and angle if available and calls base activation. Frame takes the larger axis fit, raised to a larger nonnegative minimum if supplied. | Cleanup requests preset removal and clears its id if nonempty. A positive timer resets. | unresolved | proven, `fn_7100a20e00`, `CSynchronizedBlockCameraCtrl_Start_ovb0129.cpp`, `fn_7100a21140`, `CSynchronizedBlockCameraCtrl_Frame_la21140.cpp`, `fn_7100a20f64`, `CSynchronizedBlockCameraCtrl_Start_ovb0129.cpp` |
| E.M.M.I. floor slide | On a change to slide on, Proto requests +ee8 before the movement and input checks. Blend calls +48(false) then tests elapsed ≤ duration. | Off sets +1d8 on a matching controller and requests CAM_Default | unresolved | proven, `fn_71004fb4ec`, `CEmmyProtoAIComponent_SetFloorSlide_l4fb4ec.cpp`, `fn_71007d3504`, `CEmmyFloorSlideCameraCtrl_Blend_l7d3504.cpp` |

Animated confinement (`fn_71010ea3e4`, `CAnimatedCameraCtrl_Lifecycle_ovb0101.cpp`, **proven**) returns early on +265. With +264 set it calls confinement unless the target animation has
CCharClassIgnoreCameraUseBoundariesTrack. Play sets +264 from a bag flag (fallback true) AND a source being present (`fn_71010ea7cc`, `CAnimatedCameraCtrl_Play_l0ea7cc.cpp`).

### Requests from gameplay

| Caller | When it requests a change | Mark and source |
| --- | --- | --- |
| Autofocus | Pass the result of `ShouldFocus` to the enable helper. Both paths need a player and aim state 2 at player +2b0 → +50 → +10. With bForceActivation, also require player +208, its +f9 clear, its +3b8 call false and `fn_71009e12d0` false. | proven, `fn_7100dad7d4`, `CTunableAIManager_UpdateAimFocus_ldad7d4.cpp` |
| Autofocus without force | Require a `fn_7100df5460` context in mode 6, or in mode 7 with a non-null linked object in mode 6. Require a nonempty list and first entry’s data +30 set. For current autofocus with +240 set, require distance (+1d8) / fInterpolationSpeed ≥ fInterpolationInterruptFactor. Finally `fn_7100dadf20` requires the same +208 checks as the forced path and a false action-name test with the string `fallend`. | proven, `fn_7100dad7d4`, `CTunableAIManager_UpdateAimFocus_ldad7d4.cpp` |
| Melee against a boss | With boss AI, component +288 → +58 set and no CCharClassIgnoreAutoLockOnMeleeTrack on the hit actor’s animation (+220), require owner movement (+1f0) absent or its +f9 clear, or owner +208 present and passing `fn_71009e6434`. With owner +2b0, call the melee helper with true. | proven, `fn_710092a3ac`, `CMeleeComponent_Perform_l92a3ac.cpp`, `fn_7100352b14`, `UnkTU437_MeleeCamera_l352b14.cpp` |
| Relative camera animation event | With a target pointer and camera component, build a bag and call the animated path. Set the activation flag to `!bInitialInterp` OR `bRawChange`, and replacement permission to `bReplaceCurrentCameraAnimation`. | proven, `fn_7100bda920`, `CCharClassSetRelativeCameraAnimationBaseEvent/fn_7100bda920.cpp`, `fn_71010e560c`, `CCameraComponent_PlayAnimated_l0e560c.cpp` |
| Proto tutorial | In the tutorial branch with target part 3, request slide on when the slow-motion flag is clear and absolute x separation < 220. Set the flag. | proven, `fn_71004fbd00`, `CEmmyProtoAIComponent_TutorialStep_l4fbd00.cpp` |
| Proto tutorial exit | In that branch, when `fn_710002fb70` on the part timer is false, require owner x greater than target x with target matrix m[2] negative, or owner x less than target x with m[2] positive. If absolute x separation exceeds tunable +228, request slide off and clear the tutorial flag. | proven, `fn_71004fbd00`, `CEmmyProtoAIComponent_TutorialStep_l4fbd00.cpp` |
| Branch defaults | bForceActivation false selects the nonforced tests. Proto tunable +228 (`fGrabTutoCameraDistance`) defaults to 120. | default, `CTunableAutofocusAimCameraCtrl::refl_AddFields`, `src/reflection/CAutofocusAimCameraCtrl.cpp`, `CTunableEmmyProtoAIComponent::refl_AddFields`, `src/reflection/CCharClassEmmyProtoAIComponent.cpp`, `data/reflection_fields.csv` |

## Shake

| Kind or caller | Change or request | Mark and source |
| --- | --- | --- |
| CrossShake | Position along side and up | proven, `fn_71010f1544`, `CCameraFX_CrossShake_Step_l0f1544.cpp` |
| MotionShake | Position along side, up and forward | proven, `fn_71010f1e24`, `fn_71010f1e24.cpp` |
| OscillationShake | Position offsets reverse at randomized limits | proven, `fn_7100767ba0`, `CCameraFX_OscillationShake_Update_l767ba0.cpp` |
| RandShake | Position and roll | proven, `fn_71010f2918`, `fn_71010f2918.cpp` |
| RotationShake | Direction, and conditionally position from negative position length times new direction | proven, `fn_71010f323c`, `CCameraFX_RotationShake_Apply_l0f323c.cpp` |
| SteadyCamera | Tries sway and drift in turn. Each perturbs and normalizes direction with a length + 0.0001 divisor if its x and y ranges are both positive. | proven, `fn_7100769408`, `CCameraFX_SteadyCamera_Sway_l769408.cpp` |
| Lua PlayCameraFXPreset and PlayDirectionalCameraFXPreset | Ordinary parses `s` and supplies a zero vector. Directional parses `sv` for name and vector. Both call `fn_7100e038b0` with fourth argument zero. | proven, `PlayCameraFXPreset`, `UnkTU2666_lua_ovb0159.cpp`, `PlayDirectionalCameraFXPreset`, `UnkTU2666_lua_ovb0159.cpp` |
| CCharClassCameraFXPresetEvent | Same request with parameters and optional target position. Requires nonempty id, player and player +1b8. Mode 2 rejects any target other than the player, including null. | proven, `CCharClassCameraFXPresetEvent_SendPresetWithDirection`, `CCharClassCameraFXPresetEvent_Send_ovb0094.cpp` |
| Demolition block damage | Hit path sends nonempty event id with hit +78 to that same function. Which shake a named preset produces is unresolved. | proven request, `fn_71008c6bcc`, `CDemolitionBlockLifeComponent_TakeHit_l8c6bcc.cpp` |

## What a new room needs

See [Camera bounds](rooms.md#camera-bounds) for records, rays, area transitions and easing.

| Setting | Why | Without it or outside range | Mark and source |
| --- | --- | --- | --- |
| Camera distance | Choose d for the subject plane before sizing bounds | Nonpositive request can take the logic minimum, even when it is zero | proven, `CMetroidCameraCtrl_SetRequestedDistance`, `CMetroidCameraCtrl_b42.cpp`, L |
| Logic range and FOV | Both change the box M aims for | A zero range can clamp a target to zero without a positive request. FOV falls back to 45°. | proven, M, L |
| Boundary checks | +265 returns before confinement. Otherwise +1a8 gates it. The boundary constructor sets +264 true and +265 false. Rail construction sets +265 true before default application. | `fn_7100935680` reads +264. Its binding to METROID +1a8 remains unresolved from these bodies. | proven tests, `fn_71007643c0`, `CCameraBoundaryCtrl_Update_l7643c0.cpp`, `fn_7100935680`, `src/lifted/lifted_093.cpp`, `fn_7100763ed4`, `fn_7100763ed4.cpp`, `fn_71009d799c`, `CRailCameraCtrl_Ctor_ovb0049.cpp` |
| Width measurement | From the converted point cast toward absolute (−100000, 0), then (+100000, 0), direction = endpoint minus start. Both results need mask 1. Width = right hit x − left hit x. Positive facing puts the right side ahead, otherwise the left. | Failure on the first cast skips the second. Either miss returns false. | proven, `fn_71010e6680`, `CCameraComponent_Measure_l0e6680.cpp` |
| Small rectangular area | For a flat axis-aligned W × H box with positive inset extents, fitting the inset needs W − 80 by H − 48. Confinement uses flat extents even for tilt. | A smaller rectangle cannot contain that inset by translation. Opposing corrections can cancel in the default mask branch. After shifts and one-unit corner edits a second probe contributes y. This does not guarantee screen coverage. | proven geometry and probe, `fn_71007654b0`, `CCameraBoundaryCtrl_ViewCorners_l7654b0.cpp`, `fn_7100764a50`, `CCameraBoundaryCtrl_Confine_l764a50.cpp`, `fn_71007659f8`, `CCameraBoundaryCtrl_Probe_l7659f8.cpp` |
| Forced minimum | An engine minimum or guaranteed zoom-out in a too-small area is unresolved from confinement, measurement and M. | Test both edges at the largest intended d. | unresolved, `fn_7100764a50`, `CCameraBoundaryCtrl_Confine_l764a50.cpp`, `fn_71010e6680`, `CCameraComponent_Measure_l0e6680.cpp`, M |
