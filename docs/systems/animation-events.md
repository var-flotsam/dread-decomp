# Animation events and tracks

In 2.1.0 an event asks for a call. A track answers a question about a frame. To reproduce a shot or a step,
keep the event cursor as well as the pose and clock. See the [marks and file kinds](README.md#where-data-takes-over).
Times are seconds unless marked in animation frames. Distances are game units. Flags and offsets are hexadecimal.
In citations supply `fn_710` before an address (or look up its symbol in `data/functions/`) and `.cpp` after a file.
`Lxxx` means `src/lifted/lifted_xxx.cpp`. Event and track names below omit `CCharClass` unless qualified.

## In short

- **Crossing a key can fire an event even if the update skips over its frame.** A short track can go unseen.
- **Two timelines can fire on the same step.** Read the selected named set as well as the action.
- **Stopping early can send future events.** Finishing, replacing, seeking and looping have different rules below.
- **Keep the authored frame map.** A fraction refers to frames. Converting by a single frame rate can move a hit.

## Types

Mark | Part | What to keep | Where
---|---|---|---
proven | Action set | A lookup by key and action name hash. The component searches sets and has an all-ones fallback. | 0b8c420 CActionSet_AddAction_lb8c420 1176d34 game/CAnimationComponent/CAnimationComponent 0b8c61c CActionSet
proven | Action | A definition with timing keys, named sets of clips, tracks, events and curves. | 0b89854 CAction_Read_lb89854 0c95230 UnkTU2205_Read_lc95230
proven | Event | A constructed object with flags and typed fields. A timed one has a separate frame key. Dispatch calls its slot +18 with token and context. | 0067848 CEvent_ReadNew 006790c CEvent_Read_l06790c 0068f5c UnkTimelineEvents 00686e0 reflection_VisitUpTo_l0686e0 and `include/game/UnkWalkVisit.h`
proven | Track | A class ID and interval plus class fields. The query can return the covering object. | 006afd4 CTrack_ReadFields_l06afd4 006bb80 time_Timeline_ovb0044
proven | Layer | Layer_0 through Layer_7. At begin take the intersection of channel and request layers. An event needs **all** its low eight flag bits in that mask. This is separate from blending bones. | 070dffc CanAnimationTrackAcceptRequest_Start_l70dffc 0c97324 CActionInstance_Begin_lc97324 006ab40 fn_710006ab40 006a428 clones_00 UnkWalkVisit.h
proven | Timeline | One sequence assumed sorted for timed dispatch and four untimed lists per event set. A walk stores the next object, filter, mask and enable bit. | 0068f5c UnkTimelineEvents 00684e4 UnkTU42_IterCtor_ovb0274 0068950 UnkTU42_Iter_ovb0274
proven | Action instance | Holds time, frame and two walks, one on the action and one on the selected set. | 0c97324 CActionInstance_Begin_lc97324 0c96870 CActionInstance_Advance_lc96870
proven | Channel player | Holds the current instance at +28. An animated node sets dispatch activity and steps the player. | 070d500 L070 02d2aa0 fn_71002d2aa0 070d778 UnkUnit1134_SetBool_b64a4 070d970 UnkUnit1134_Update_b68a4
proven | Timeline component | Outside the node path, sets a boolean (+90) while stepping players to defer table changes. Clears it and processes queued removals before additions. A separate positive timer crossing to zero or below calls the random event picker. | 0a2b110 CTimelineComponent_Update_la2b110 0a2b7b8 fn_7100a2b7b8 0a2cb7c fn_7100a2cb7c 0a2b9a8 CTimelineComponent_Random_ovb0089

## What to read

Follow the reader order below. Offsets are in memory. A word here is 32 bits.

Mark | Part | Order | Where
---|---|---|---
proven | Action set | Seek to 8, length-prefixed ID, word at +60, signed count. Per action read a 64-bit key and length-prefixed name, then its definition. | 0b8c1a0 CActionSet_Load_ovb0104 0b8c420 CActionSet_AddAction_lb8c420
proven | Definition | 64-bit class ID (all ones selects the fallback), 32-bit flags, four bytes into +10,+14,+18,+1c, then words into +20,+2c,+30,+24 (frames),+28 (length). Bit mask 20 adds a 64-bit value and 40 adds an asset path. | 0b89854 CAction_Read_lb89854 0b8aff0 UnkTimelineMotion
proven | Body | Word count of 12-byte timing keys, word count of named sets each preceded by its length-prefixed name, then action tracks, action events and counted curves. | 0b8948c UnkKeyArrayRead 0b89854 CAction_Read_lb89854 0c7ab58 UnkTU2181_ReadRecord_lc7ab58
proven | Named set | Word count of clips. Each has start and end in tenths of a frame, four further words and a resource path. Then its own tracks and events. | 0c95230 UnkTU2205_Read_lc95230
proven | Tracks | Word count. Per entry resolve a 64-bit class ID, require a constructible track class, read start and end as unsigned words × 0.1 frames, signed field count and 64-bit field keys with typed values. | 006b6e4 UnkTimelineTracks 006afd4 CTrack_ReadFields_l06afd4 006bacc time_Timeline_ovb0044 0c97930 L0c9
proven | Events | Five 16-bit counts first. Timed entries have an unsigned word × 0.1 frames before each object. Four untimed groups follow in order (+28,+50,+78,+a0). Preserve input order for ties. | 0068f5c UnkTimelineEvents 00686e0 reflection_VisitUpTo_l0686e0
proven | Event object | Resolve a 64-bit class ID, construct, read flags, then counted field hashes and values by reflected type. | 0067848 CEvent_ReadNew 006790c CEvent_Read_l06790c
unresolved | Actual content | The readers and registration tables alone don’t establish a particular action’s keys, clip choices or bone poses. Those need the action set, action and animation resources. | 0b89854 CAction_Read_lb89854 0c95230 UnkTU2205_Read_lc95230

## From a request to the next frame

Mark | Step | Result | Where
---|---|---|---
proven | Initial request | With the track set, request the start action, falling back to the default if empty. Use the class's initial frame and all layers. | 1176214 fn_7101176214
proven | Admission | The component route rejects +4ba set, adds 2000 if the component test fails and requires a channel accepting the request before replacement. | 1177044 CAnimationComponent_Tracks_ovb0009
proven | Replacement | The channel rejects a null definition and a repeat of the current definition without request bit mask 2. A nonabsolute start with equal group IDs counts as same group. | 070dffc CanAnimationTrackAcceptRequest_Start_l70dffc
proven | Blend | A negative requested blend uses the incoming definition's value and unit, with value zero if the old definition has bit 4. On a clip change the transformer can receive blend time and bone mask at +40. | 070dffc CanAnimationTrackAcceptRequest_Start_l70dffc 0c9619c CActionInstance_Start_lc965a0
proven | Old before new | The outgoing instance runs its exit passes and releases the channel before the new begin. A changed name key after exit processing aborts this start. The new instance starts fresh walks, even for a blend. | 070dffc CanAnimationTrackAcceptRequest_Start_l70dffc 0c976e4 CActionInstance_Restart_lc976e4 070da74 CanAnimationTrackAcceptRequest_Finish_l70da74 0c97324 CActionInstance_Begin_lc97324
proven | Which set | Begin asks +38, falling back to the requested index (−1 selects index 0) if sets exist. Switching sets resets the named cursor to the first entry but selects the clip at the current frame if there are clips. The next nonzero step can visit earlier named events. | 0c97324 CActionInstance_Begin_lc97324 0c97038 CActionInstance_SwitchSegments_lc97038 0068678 L006 0c96870 CActionInstance_Advance_lc96870
proven | Starting point | Convert an absolute request with the incoming map. For a relative request take the previous position in the requested unit and convert with the new map. The from-end variant subtracts that time from the new length. No previous player gives zero for these relative starts. | 0b8dff0 UnkAnimTime 0b8deec UnkAnimTime
proven | Units | Fraction = frame / frame count. Zero and the far endpoint map to zero and length. Take the last key at or before the query. Inside a span with key (frame F, seconds S, rate R), use S + (frame − F)/R or F + (seconds − S)×R. The one-key path uses origin zero. Conversion to interior frames rounds to hundredths. | 0b8deec UnkAnimTime 0b8af0c UnkTimelineMotion 0b8aff0 UnkTimelineMotion
proven | Tree | The component calls a traversal after +168. The traversal calls +70 on a target and then children. In the animated node the two event walks are enabled by +7d true **and** +64 ≥ +78. Failure still leaves a player step. | 1178f24 fn_7101178f24 02d58e4 fn_71002d58e4 02d2aa0 fn_71002d2aa0 070d778 UnkUnit1134_SetBool_b64a4
unresolved | Mix | The traversal's virtual call and node test don't establish the whole pose mix, a universal weight cutoff or a second continuing event clock for an outgoing pose. | 02d58e4 fn_71002d58e4 02d2aa0 fn_71002d2aa0 070dffc CanAnimationTrackAcceptRequest_Start_l70dffc
proven | Advance | Skip a missing or finished instance. With entries at +b0 the timer update below takes over. Otherwise compute a step, hold a reference and advance. Finished here means definition +10 zero, +14 ≠ 1, time ≥ length and repeat field +a8 zero. | 070d970 UnkUnit1134_Update_b68a4 002fb70 L002 0c95ed8 L0c9
proven | Paused channel | When a live instance reaches the nonempty +b0 list, tick nonnegative timers and erase expired entries. Negative timers remain. Even clearing the last entry returns before the ordinary step. | 070d970 UnkUnit1134_Update_b68a4 002fb80 UnkTU39_UpdateTimers_l02fb80 `include/game/UnkTimedIdList_710002fb80.h`
proven | Rate | Definition +10 = 1 gives a zero base step. Otherwise use dt, adjusted through the owner's animation if present. Multiply by player +164 and the factors below. The play-rate and attack-rate tracks are read from the action's own tracks at the pre-step frame. | 070ddf8 L070 0b8aff0 UnkTimelineMotion
proven | IgnoreSlomoInLowWaterTrack | In the player branch with a water object of kind other than 2, this marker **or** manager +c8 or +10c lets the adjustment through. With +c4 set and +c6 clear it multiplies by the returned scale. | 117a994 CAnimationComponent_Tracks_ovb0009 10d6858 L10d
default | TweakPlayRateTrack | sTunableId empty. Without the track use 1. With it look up the named factor, falling back to the tunable's fPlayRateFactor (default 0.5). | 070ddf8 L070 0c61474 CCharClassTweakPlayRateTrack_Value_ovb0106 0c61d80 L0c6 0c61738 CCharClassTweakPlayRateTrack_CTunableCharClassTweakPlayRateTrack 0c5ec78 CCharClassTweakPlayRateTrack_CTunableCharClassTweakPlayRateTrack
default | Buffer adjustment | fCantFireBufferedInput defaults to 1. On the grab path reaching the buffer decision, the gun writes 3 for buffering and 1 otherwise. This changes a named factor for tracks that select it. | 0c5ec78 CCharClassTweakPlayRateTrack_CTunableCharClassTweakPlayRateTrack 083d27c CGunComponent_Fire_l83d27c
default | TweakAttackPlayRateTrack | AI selection 0/1/2 picks fPresetA/B/C, each 1. Fallback 1. | R 0c5625c 070ddf8 L070 0c56614 L0c5 10ff5d4 L10f
default | MeleeHitStopTrack | fTime 0.4. With owner +2f8, animation and a positive track test, the multiplier comes from that object's +280. Don't use 0.4 as the multiplier. | R 0c3ebe0 070ddf8 L070

## When events fire

Masks below apply to event walks. A send needs an enabled walk, its pass bit and the layer test above.
The walk starts with filter 3f and all layers (**proven**, 00684e4 UnkTU42_IterCtor_ovb0274,
`UnkWalkVisit.h`, 0068a40 UnkEventDispatch_Lists_A1_b76).
List numbers are the four untimed lists in file order. L(k) is the first key ≥ k, U(k) the first > k.

Mark | Occasion | Dispatch | Where
---|---|---|---
proven | Begin | List 1, pass 4, named before action. Skip event bit 200 for the same group unless request bit 400. Request 2000 defers this pass to the start of advance if the instance isn't already over. | 0c97324 CActionInstance_Begin_lc97324 0068a40 UnkEventDispatch_Lists_A1_b76 0c96870 CActionInstance_Advance_lc96870
proven | Starting mid-action | Request 4000 visits earlier timed keys except event bit 100. Both cursors then start at L(start). Listener +0 runs if present. Request bit 100 with nonnegative saved time calls the ordinary update. With an instance and its definition, zero stays zero and positive time is capped at action length − 0.016666668 s. A missing or finished instance or a nonempty pause list can prevent advance. | 0c97324 CActionInstance_Begin_lc97324 0068950 UnkTU42_Iter_ovb0274 006868c L006 070d8a8 UnkUnit1134_b50 070d970 UnkUnit1134_Update_b68a4 0c95ed8 L0c9
proven | Rounding and pause | Unless +14 = 1 snap the proposed time to length within 0.001 s. Snap remaining time within 0.001 s of zero to zero. With zero remaining, no ordinary timed walk. Deferred begin can still run. Round the event endpoint up if within 0.01 frame of the ceiling. | 0c96870 CActionInstance_Advance_lc96870
proven | Forward | From the cursor up to but excluding U(endpoint), including ties and any still-pending first frame. Event bit 100 selects pass 2 instead of 1. Rejected entries are consumed. A completed walk without reset has no new entry on another advance to the same key. | 00686e0 reflection_VisitUpTo_l0686e0 00699a0 reflection_UpperBound_l0699a0 UnkWalkVisit.h
proven | Two lists | Visit the named set before the action, without sorting the two together. If a call changes the token, advance past it and stop that walk. An interruption in the named walk caps the action walk at that key. An earlier action interruption doesn't undo named calls. | 0c96870 CActionInstance_Advance_lc96870 00686b8 UnkUnit42_KeyValue UnkWalkVisit.h
proven | Interruption | An interrupted timed walk skips loop resets and the normal after-step/end path. The stored time can differ from the key that cut the walk short. The definition entries below still run subject to their own mask. | 0c96870 CActionInstance_Advance_lc96870
proven | End and loop | With +a8 zero split at a clip boundary. At the final end, walk through the last key. Definition +14 = 1 or owner loop flag returns to 0 and resets both cursors if uninterrupted. Leftover time continues there. Landing exactly on the wrap leaves frame 0 pending. | 0c96870 CActionInstance_Advance_lc96870 0068678 L006
proven | Repeat | On a clip change +a8 takes clip +10. Nonzero +a8 instead returns to the segment start, decrements if the result is nonnegative and, without interruption, resets both cursors to L(segment start). Start keys can fire again. | 0c9619c CActionInstance_Start_lc965a0 0c96870 CActionInstance_Advance_lc96870 006868c L006
proven | Finished | List 4, pass 10, named before action, on the normal over path. Begin already over can also reach this pass. | 0c96870 CActionInstance_Advance_lc96870 0c97324 CActionInstance_Begin_lc97324 0c965a0 CActionInstance_Start_lc965a0 0068e08 UnkEventDispatch_Lists_A1_b76
proven | Replaced before finish | First list 2, pass 20, for both walks. A finished instance skips this pair. | 0c976e4 CActionInstance_Restart_lc976e4 0068b40 UnkEventDispatch_Lists_A1_b76
proven | Replaced, finished or not | For each walk send remaining timed entries except bit 100 (pass 1), then list 3 (pass 8). Skip bit 200 in both for exit argument masked with 6 equal to 2. This is why a future event can arrive early. | 070dffc CanAnimationTrackAcceptRequest_Start_l70dffc 0c976e4 CActionInstance_Restart_lc976e4 0068bec UnkEventDispatch 0069a04 UnkUnit42_Search_b66a1
proven | Negative step | The ordinary walk still compares cursor < U(endpoint). Moving behind the cursor neither plays in reverse nor backs it up. A seek can reposition it. | 0c96870 CActionInstance_Advance_lc96870 00686e0 reflection_VisitUpTo_l0686e0 UnkWalkVisit.h
proven | Separate definition entries | For each entry at +198 whose bit is in the mask, dispatch by ID. Advance supplies the resulting frame even after interruption, before the guarded after-step and end test. Seek supplies the frame before the timed walks. Restart supplies frame count + 2 after the exit walks. | 0c96870 CActionInstance_Advance_lc96870 0c95f74 CActionInstance_SetTime_lc95f74 0c976e4 CActionInstance_Restart_lc976e4 0c79950 L0c7

### Seeking

Mark | Two flags | Effect at snapped frame k | Where
---|---|---|---
proven | false, false | Move to L(k), no timed calls. | 0068950 UnkTU42_Iter_ovb0274 006993c reflection_LowerBound_l06993c
proven | false, true | Visit [L(k), U(k)), even if already sent. | 0068950 UnkTU42_Iter_ovb0274 00687d8 reflection_VisitRange_l0687d8
proven | true, false | Cursor to L(k), excluding k. | 0068950 UnkTU42_Iter_ovb0274 00687d8 reflection_VisitRange_l0687d8
proven | true, true | Cursor to U(k), including k. For both cursor forms, if the start is past the limit, visit to list end instead. | 0068950 UnkTU42_Iter_ovb0274 00687d8 reflection_VisitRange_l0687d8
proven | Order | Set time through +30, reselect clip if applicable and dispatch definition entries. Try the named walk first. Its interruption skips the action walk but still reaches the end test. An interruption in the action walk returns before that test. | 0c95f74 CActionInstance_SetTime_lc95f74
proven | Frame request | The keyed component route converts the requested frame and passes its flag and true to the seek. | 1178010 fn_7101178010 070d884 L070 0c96794 L0c9

## When a track is on

Mark | Query | Result | Where
---|---|---|---
proven | Coverage | Exact ID and start ≤ frame < end. Also include end when frame = end = action frame count. A point interval there can therefore match. | 006bacc time_Timeline_ovb0044 006bb80 time_Timeline_ovb0044 0c97930 L0c9
proven | Entry and exit | The test samples the current interval. Crossing it between two samples gives no hit. The lookup itself sends no enter or leave call. A separate enumeration returns the first contiguous run by ID irrespective of time. | 006bacc time_Timeline_ovb0044 006bb80 time_Timeline_ovb0044 006b990 time_Timeline_ovb0044
proven | One instance | Check the selected set first, then the action. Boolean and first-object forms use the same priority and action frame count. | 0c97930 L0c9 0c979a8 L0c9
proven | Explicit frame | Walk component entries, take each channel's current instance if present and test at the supplied frame. No weight comparison in this scan. | 117aaac L117 070d500 L070 0c97930 L0c9
proven | First object with frame | Walk entries until the first match, returning the object and the queried channel frame. | 117b08c L117 070d89c L070 0c979a8 L0c9
proven | Current boolean and pointer | Both scan current instances and call the frame getter before the interval query. The script test supplies the frame explicitly. | 117b348 L117 117b130 L117 117b1c8 CAnimationComponent_Tracks_ovb0009
unresolved | Argument | In the first two lifted calls the float argument is implicit. Using that getter's result there is inferred from the explicit path and the callee signatures. | 117b348 L117 117b130 L117 117b08c L117 0c97930 L0c9
proven | One channel | Look up by key in +c8. Obtain the definition or null and the channel's current frame or zero. The instance queries above use the playing array +f0 instead. | 1177d2c game_hi/CAnimationComponent 070d4e8 L070 1177f58 game_hi/CAnimationComponent 117b08c L117
proven | Loop test | Keyed and any-channel forms reach the same test, definition +14 = 1 or player +175. | 117adc0 fn_710117ab64 117ad58 fn_710117ab64 070d820 L070 0c95eac L0c9
proven | Action by name | Across entries the flag can exclude finished players via the end test. With it clear a name match suffices. Substring search also has this option. Supply an existing key to the keyed end test, which goes to the same predicate without a missing-key guard. | 117ae38 L117 117af10 fn_710117af10 11782ec fn_710117af10 070d830 L070 0c95ed8 L0c9
unresolved | Blending out | Including finished names doesn't establish that a replaced action still contributes tracks. The current-instance searches and the replacement path don't give an outgoing-weight rule. | 117ae38 L117 117b348 L117 070dffc CanAnimationTrackAcceptRequest_Start_l70dffc

## What the gameplay code asks

Each class row cites a particular use. A marker has no extra reflected fields. Values give reflection defaults.
R means `refl_AddFields` in `src/reflection/<full class>.cpp` unless another file is given.
For the class behind a getter see the getter column of `data/reflection_types.csv`.
The rate tracks are above. In all, 72 of the 719 names ending in Event or Track at or below the two timeline
bases are named here. 647 are omitted (follow the parent column, including each base in the denominator).

### Hits, damage and counters

Mark | Class | Effect in the cited path | Where
---|---|---|---
unresolved | AIAttackEvent | sAction empty, fProbability 0.5, bPlayerOnViewDir and bCheckPlayerNotInvulnerable true, bCheckPlayerInvulnerable and bCheckInCombat false, six distance limits 0, iFrame and preset limits −1. Candidate passes the record to actor +240. Empty action stops it. Otherwise the helper checks preset bounds and roll < probability before target gates and a possible +168 call with iFrame. | R 0cabbcc 0cac844 L0ca 1105750 UnkTU2702_Path_ovo0317 1105304 UnkTU2702_CanFire_l105304
proven | AttackTrack | Marker. With the target actor matched, return before the facing-based action selection, as for the preceding turn test. | 0621adc fn_7100621adc
default | DamageSourcesTrack | sDamageSourcesMask empty. Where the damage filter reaches the track, it converts this string to a mask. No incoming flag in common gives result 2 before the feedback test. | R 0c1369c 1105e44 fn_7101105e44 0414070 UnkStrIdKindSetters_b43
default | ModifyDamageTrack | sDamageID and sColliders empty, eDamageStrength DEFAULT. After the frozen shortcut, use the record for no hit, no collider list or a matching collider name on a valid hit. Copy strength and a nonempty source. A later lookup can replace the source. | R 0d218cc 11368a0 CAttackComponent_PickSource_l1368a0
proven | IgnoreDamageWithFeedbackTrack | Marker. Set damage to zero and +20 true unless the exception below applies. A later shield test can still return 2. | 1105e44 fn_7101105e44
proven | AffectsScrewAttackDamageTrack | Marker. With incoming bits intersecting 800040, bypass that zeroing. The earlier mask rejection still applies. | 1105e44 fn_7101105e44
proven | IgnoreDamageTrack | Marker. Like positive invulnerability time, bypasses the generic life subtraction. Result starts at 6, but later tests can change it. | 116046c CLifeComponent_ApplyDamage_l16046c
proven | IgnoreDeathTrack | Marker. In the no-decrease branch this supplies true to the death-ignore test before consulting AI. It doesn't guard the subtraction above. | 116046c CLifeComponent_ApplyDamage_l16046c
default | IgnoreMeleeTrack | bBufferInput false. Veto the ordinary melee readiness check. On the rejection path a found record supplies +a4 from this flag. | R 0d0ecec 09299bc CMeleeComponent_CanMelee_l9299bc
proven | MeleeTrack | Marker. For message kind ≤ 1 require an active message with source and victim and either this or MeleeDamageTrack on the owner. After the spatial test, this plus CrazyTrack on an animated victim accepts early. | 0931804 CMeleeComponent_Checks_ovb0041
default | MeleeDamageTrack | bCheckCollider true. The separate overlap pass requires that flag and an available melee collider, then queries mask 40001080. The message test above checks presence. | R 0d1934c 092b0f0 CMeleeComponent_Hits_l92b0f0 0931804 CMeleeComponent_Checks_ovb0041
proven | MeleeDamageProgressiveArcTrack | Marker. Overlap reach uses 1 without a match, otherwise clamped (frame − start)/(end − start) for a positive span. A point can match at the final frame with no zero-divisor guard. Samples the definition on channel f4061ff25a2163d6 directly. Skips previously listed victims. | 092b0f0 CMeleeComponent_Hits_l92b0f0 1177d2c game_hi/CAnimationComponent 1177ea0 game_hi/CAnimationComponent 006bb80 time_Timeline_ovb0044 092e0a8 CMeleeComponent_Reach_l92e0a8
proven | DashMeleeDamageTrack | Marker on the attacker skips the position test in that message path. The victim tests still follow. | 0931804 CMeleeComponent_Checks_ovb0041
proven | CantBeBlockedWithMeleeTrack | Marker on an animated victim rejects after the early success above. Reaching this final check also requires the damage track or the component's all-block flag. Without victim animation a weapon test applies instead. | 0931804 CMeleeComponent_Checks_ovb0041
default | TryToLaunchBlockableAttackWarningTrack | sFXName empty. With FX and animation, choose the named warning if set, else the built-in warning. This is a cue, separate from hit acceptance. | R 0c54f4c 1100544 UnkTU2702_WarnBlockable_l100544
default | OverrideSamusMeleeActionTrack | sMeleeAction empty, bMaintainFrame false, iFrame 0. Corpius's spike-ball update enables the target override and copies the action while present, clears the override on absence. See [Counters](corpius.md#counters). | R 0c4477c 0687170 CScorpiusDefensiveSpikeBallPrickAttack_Update_ovb0116
proven | CanBeGrabbedTrack | Marker. After the other actor and owner checks, the owner's animation, if present, must have this marker to pass. | 113d120 CGrabComponent_Grab_ovb0057
default | GrabberTrackTrack | sGrabberNode, sGrabbedAnimation and sWorksWith empty, bMarksPosition and bMarksRotation true. Unless +1d8, an animated owner missing this track or finished on channel f4061ff25a2163d6 takes the release path before advancing. | R 0cff23c 113def8 CGrabComponent_Update_l13def8 113b8cc CGrabComponent_End_l13b8cc
default | GrabbedTrackTrack | sGrabbedNode empty, bMarksPosition and bMarksRotation false. Carry state 2 checks the partner's animation for this marker and the owner's for GrabberTrackTrack where present. The reciprocal holder path with +1d8 clear checks its own animation for GrabbedTrackTrack and the channel end. | R 0cfe95c 113def8 CGrabComponent_Update_l13def8 113e82c CGrabComponent_Update_l13e82c
proven | IgnoreMeleeHitTrack | Marker. In the grab update with +6b1 set, its absence on the actor from manager +2998 requests state 7. This branch returns before subtracting dt from +6bc. | 050ca38 UnkStateMachineSetA3_b61 0defcd4 L0de

### Gun and muzzle

Mark | Class or step | Effect | Where
---|---|---|---
unresolved | InfesterLaunchBallEvent | bFulmiteMine false. Candidate checks the Infester AI class and +146dd before passing this byte. The receiver requests an infester ball by default or a mine for true, replacing owner position with a bone translation on successful lookup. Exact +18 binding open. | R 0bb8a2c 0bb8ca4 L0bb 05cb7e4 CInfesterAIComponent_Spit_l5cb7e4
proven | ScheduleFireTrack | Marker. A pending request stays pending on this branch. Without the marker, a ready request, missile gun or kind 1 takes the send path and the pending pointer is cleared even if none qualify. | 0831c64 CFireComponent_UpdateRequest_l831c64 0831aa0 CFireComponent_Send_b57
default | CantFireTrack | bBufferInput false, sBufferInputAction empty, bBufferInputActionSynchronized false. The SPB gate refuses. On the gun's grab-buffer path the grab supplies the buffer decision. The track supplies action and start (beginning by default, playing frames if synchronized). | R 0cf0e2c 085e6d4 CSPBGun_CanFire_ovb0058 083d27c CGunComponent_Fire_l83d27c
proven | AllowSPBShotTrack | Marker. After the veto above, the SPB check requires this for an action name starting with `spr_`. | 085e6d4 CSPBGun_CanFire_ovb0058
default | FireActionBaseTrack | sActionForward, sActionForwardShort, sActionBackward and sActionBackwardShort empty, bWantsRecoil false. With alternatives and movement, two hits both < 128 suppress substitution. Else take the first hit < 64 (left then right), far if present and distance ≥ 48, else near. For nonzero distance and a resolved action, request motion from 0 to frame count. If `abs(xform.m[2][3])` < 64 − distance, set movement +5258 to (64 − distance) / that magnitude, with no zero guard. The recoil flag permits the +12c write also made for a missing track. | R 0cf62b8 083dd48 CGunComponent_PlayGunAction_l83dd48 083d27c CGunComponent_Fire_l83d27c 1176d34 game/CAnimationComponent/CAnimationComponent 0b8b3bc UnkTimelineMotion
default | TweakActionBaseTrack | Inherited sAction empty, bMaintainFrame and bMaintainFrameUsePercentage false, fToFrame 0, fBlendTime −1, oAditionalActionInsertFlags 0. The gun needs a nonempty main action to ask slot +18 to fill a request. | R 0d2b960 083dd48 CGunComponent_PlayGunAction_l83dd48
proven | FireActionTrack | Inherits both rows. With a cached track and no CantFireTrack the gun can requery it when movement +3a8 differs from saved +320. Hyper Beam recoil with no saved ID can request an action starting at frame 2. These are animation requests. | 083d27c CGunComponent_Fire_l83d27c 0846ec0 CHyperBeamGun_Recoil_l846ec0
proven | Sampling a clip | Map segment progress into the clip's value range, clamp and cap at 1. Mode 1 asks the pose directly through +30. Otherwise accumulate from bone to parent with stored matrices on misses, prepending the model transform for mode 0. | 1179878 CAnimationComponent_SamplePose_l179878 0c959bc UnkTU2205_FindSegment_lc959bc
proven | Bone | Lookup mode 0 uses the bone owner's transform × bone matrix. Take elements 3,7,11 for position. The translation helper leaves its output alone on failure. | 11735e8 L117 01c1694 fn_71001c1b70 117364c fn_7101174944
default | UseDC_ShotOrientationTrack | bProjectOnXY true. After the fixed-direction shortcut use the matrix for ID table +d58, column (0,4,8). If z < 1 and the flag is set, zero z and divide by (XY length + 0.0001). A failed lookup here returns without setting direction. Outside this track the aim and ledge branches flip x for negative actor angle y. | R 0d3500c 034f54c UnkTU437_ShotDirection_l34f54c
proven | SPB origin | After owner and +48() checks, a live shot starts at the owner position, replaced on a successful +d58 lookup. Start direction at +x, then ask aim when animation exists. Side is (−dy, dx, dz). | 085db1c CSPBGun_Fire_l85db1c 117364c fn_7101174944 034f54c UnkTU437_ShotDirection_l34f54c
proven | Projectile | For enabled spread entries add direction × strength (possibly randomized). With count ≥ 2 and positive range also add side × (2×range×index/(count−1) − range). A missing projectile from +40() breaks the loop. Otherwise set position, direction and side before submitting it. | 08372ac fn_71008372ac 085db1c CSPBGun_Fire_l85db1c 085ddb4 CSPBGun_Shoot_l85ddb4
proven | Hyper Beam | With model present, read the same key into an identity matrix. Use translation and normalized (m[0],m[4],0). The thin firing branch traces 4000 in that direction. The wide firing branch builds a band with side offsets ±80. | 084523c CHyperBeamGun_Fire_l84523c

### Input, motion and collision

Mark | Class | Effect | Where
---|---|---|---
proven | IgnoreInputTrack | Marker makes the input veto true. Samus zeros stick, length and event count here, then a forced direction can replace the stick. | 087238c L087 09e1714 UnkTU1501_ReadInput_l9e1714
proven | IgnoreMovementTrack | Marker. This update can already have applied a position change. It clears +10c and returns before the later turning logic. | 096b9e4 UnkTU1442_Update_l96b9e4
default | IgnoreAirMovementTrack | bResetPhysicsVelocityX false. When movement +3b0() is true, return without normal steering. A found track with the flag set first zeros x velocity. | R 0d04c6c 098eb0c CParams_Steer_l98eb0c
default | IgnoreJumpTrack | bBufferInput false. Presence vetoes the ground jump eligibility helper before contact tests, regardless of this field. | R 0d0dcdc 09e9bb8 UnkTU1501_CanStand_l9e9bb8 09ed058 UnkTU1501_JumpRequest_l9ed058
default | TweakJumpImpulseTrack | fImpulseMultiplierX/Y 1, bKeepExistingVelocityX/Y false. Each axis takes scaled impulse unless its flag selects current velocity. | R 0c5c79c 09ed058 UnkTU1501_JumpRequest_l9ed058
default | TweakGravityTrack | fGravity and fMinTimeOnAirToApply 0. The initial raw magnitude is 3700 without the track or below its air-time threshold, otherwise fGravity. The grapple track overrides either with its tunable factor × 3700. A conditional multiplier follows. With +3a8 set and +6f4 clear, subtract (g·t)t from the downward vector g, where t is the supplied contact tangent or fallback x axis. | R 0d30d1c 09e29ec UnkTU1501_Gravity_l9e29ec 09e13b4 UnkTU1501_Update_l9e13b4 10d252c CMovementComponent_Motion_ovb0048 10d18e4 CMovementComponent_Update_l0d18e4
proven | Motion sample | For different frames with requested motion present, a played asset and starting clip value ≠ 1, advance calls the motion helper. Player +78 supplies a matrix or the helper uses identity. Duration comes from converting both mapped frames to seconds. | 0c96870 CActionInstance_Advance_lc96870 0c9714c CActionInstance_ApplyMotion_lc9714c 0b8af0c UnkTimelineMotion
default | TweakDisplacementTrack | fFactor 1. With a successful sample, request bit 2 and timeline bit 1, scale matrix translations by this common factor queried at the mapped starting frame on the definition. | R 0d2f4bc 0c9714c CActionInstance_ApplyMotion_lc9714c 006bb80 time_Timeline_ovb0044
default | TweakComputeDeltaTrack | fMultiplierX/Y/Z 1. Under the same conditions multiply each translation also by its own axis factor. The separate multi-span sampler queries both tracks at the current span sample when request bit 2 is set. | R 0d2da4c 0c9714c CActionInstance_ApplyMotion_lc9714c 0b8b3bc UnkTimelineMotion
proven | AllowRootMotionInStoppedTrack | Marker. In the done or +13d clear branch selecting action 6, spare the motion that this branch otherwise clears. | 096c038 UnkTU1442_Move_l96c038
default | GrabAddRootMotionTrack | fX/Y/Z 0. After the push branch, take the vector with possible AI +600 correction. For nonzero authored span in frames multiply by g_unk_7101647568 × dt / span and sign x by actor m[2]. Add to both displacements before probing. No zero-span guard. Scale value unresolved. | R 0c2135c 113e080 CGrabComponent_MoveGrabbed_l13e080
proven | IgnoreGrabSlavePositionInterpolationTrack | Marker. During carry phase 1 on an animated target, holds the interpolation timer instead of adding dt. | 113e31c CGrabComponent_Carry_l13e31c
proven | ApplyGrabPositionOffsetTrack | Marker. With a non-negligible offset and animation the carry path uses the first entry of the first run. For a positive span, apply zero before start, ramp linearly and keep the full offset from end onward. | 113e31c CGrabComponent_Carry_l13e31c 006b990 time_Timeline_ovb0044
proven | IgnoreMotionSpeedTrack | Marker. The speed helper returns zero instead of taking the provider's +b0 result. | 10d0c64 L10d
default | TweakMotionSpeedTrack | fFactor 1 multiplies a positive result from that provider if not vetoed. | R 0d31f9c 10d0c64 L10d
default | ChangeCharacterColliderTrack | sCollider empty. Clear the previous override at update. With a record, call collision +178 on the original with false if available. Look up a replacement if the names differ. | R 0cf1f4c 0976468 fn_7100976468
default | ModifyColliderStateTrack | From ModifyColliderStateBaseTrack, sCollidersEnabled/Disabled and sLayersEnabled/Disabled, each unsuffixed and with 2 and 3, all empty. First entry and replacement use different helpers. On exit replay saved states through +60 and clear the saved track pointer. | R 0d1bc58 (base) 08615b4 CCollisionComponent_Records_ovb0107 0861e38 L086 0861bb4 CCollisionComponent_ApplyTrack_l861bb4
proven | DisableCollidersTrack | Marker. On entry remember registration and reset. Registration during the interval is saved and reset again. On exit reconcile with the saved state. | 08615b4 CCollisionComponent_Records_ovb0107 08618cc fn_71008618cc
unresolved | DisableCollidersEvent and EnableCollidersEvent | No extra fields. Candidate bodies call removal and registration respectively on actor +2a0 when present. Registration neighbours and the +18 walk don't prove the two slot bindings. | 0ba62c4 L0ba 0861148 fn_7100861148 0baa874 L0ba 08618cc fn_71008618cc 00686e0 reflection_VisitUpTo_l0686e0

### Feet on a slope

Mark | Class or step | Effect | Where
---|---|---|---
proven | SamusActivateLegsNodesOverrideTrack | Marker. With the leg feature enabled, adds a separate key alongside the movement-mode key. Removing one while the list stays nonempty skips the control switch. | 09e0160 CSamusMovement 09eee34 UnkTU1501_Movement_ovb0152
proven | IgnoreSlopeIKBlendingTrack | Marker. Use 0 instead of 0.1 for the control change. After fitting, this or the caller flag sends 1 to both controls. | 09eee34 UnkTU1501_Movement_ovb0152 02d6074 CAnimTreeControl_SetValue_b66a2 09e0160 CSamusMovement
proven | SamusDeactivateLegsNodesOverrideTrack | Marker. Vetoes the two-foot fit and the separate leg angle recomputation even with active keys. | 09e0160 CSamusMovement 09f00f4 UnkTU1501_PlaceLeg_l9f00f4
proven | Starting points | For each leg key take model bone translation x and z. Set y to actor y minus the movement height (negative collider bounds minimum y, zero without a shape). Subtract previous offsets and hold each x within 0.2 of its saved value. | 09e0160 CSamusMovement 0977bec CCharacterMovement_b42 09ef110 UnkTU1501_FitLegs_l9ef110
proven | Floor | Skip paired probes for a target surface of kind 2. Otherwise cast vertically from y+80 to y−80 with the configured mask, possibly probing again from 80 above the hit. Return hit y minus input y, zero on initial miss. | 09ef110 UnkTU1501_FitLegs_l9ef110 09ee384 UnkTU1501_FloorProbe_l9ee384
proven | UseDCFeetForSlopeModelOffsetTrack | Marker. Cache initial slope and model offset on entry. TurnTrack can reverse the initial slope. Probe a second pair of bone keys. For a positive span blend by clamped (frame − start)/(end − start) on channel f4061ff25a2163d6. No zero-span guard for a point at the final frame. The offset blends from the cache after the slope tweak below. | 09ef110 UnkTU1501_FitLegs_l9ef110 1177f58 game_hi/CAnimationComponent
default | TweakSlopeModelOffsetTrack | fSlopeUpOffset, fSlopeDownOffset, fFadeInFrames and fFadeOutFrames 0. For a negative lower offset with both hit owners and slope magnitude > 0.01 add the selected offset × magnitude × fade. Nonzero fade spans multiply in clamped frame ramps. After any blend, RunTrack with a live floor target and abs(dot(+154, facing)) > 0.1 can replace +5328 with one of six stored values (+5508 through +551c). | R 0c62e4c 0d25f9c 09ef110 UnkTU1501_FitLegs_l9ef110
proven | Facing | Slope returns 0 if facing x or point separation x is within ±0.001. Project normalized XY facing f onto the line through the points. For nonzero projection normalize it to p. Use acos(clamp(f·p, −1, 1)) × f.x / 0.4636476, negated when f.y p.x − f.x p.y ≥ 0. Rotate each nonzero foot adjustment by the signed floor-normal angle, negate for negative facing x and add to that foot’s height adjustment. | 09eef24 fn_71009eef24 09ef110 UnkTU1501_FitLegs_l9ef110
proven | Leg solve | With active keys, none of SamusDeactivateLegsNodesOverrideTrack, RunTrack and FallTrack present, and a live floor target, compose model, hip, knee and foot. Clamp offset y minus model height to ±longest offset. For non-negligible height solve toward world foot translation plus that offset vector. Clamp normal tilt separately. Apply stored angles times control weight even when skipping recomputation. | 09f00f4 UnkTU1501_PlaceLeg_l9f00f4 02d60dc L02d

### Sound, feedback and scripts

These rows describe what the bodies do when called. For named and unnamed handlers alike, the binding
to event slot +18 remains **unresolved**. Class records, names and compatible fields do not prove a slot target.

Mark | Class | Defaults and use | Where
---|---|---|---
proven | MakingNoiseTrack | Marker. With movement and its +35d0 query returning 2, an available animation supplies this test instead of the energy comparison. See [hearing](emmi.md#hearing-and-range). | 0a1f84c CSpecialEnergyComponent_b36 09e1390 L09e
default | SoundEvent | sSoundID, seven alternatives and sNode empty. Volume and pitch 1, pitch max −1, attenuation 500–3000, fades 0, stop time −1. Stop on change or death and rumble sync false, gain override −1, group DEFAULT, type N, eSoundType SFX. After the GUI veto pass an empty ID in place of sNode. Require a target entity with +1b5 clear and primary path length > 1. Count paths of length > 1 and scan fixed slots from rand() % count for the first such path, falling back to primary. Gaps can bias selection. Vary pitch if max exceeds pitch. Skip playback for the ID-table +5f8 key. A stop/fade request needs a live handle and stop time ≥ 0. | R 0cdcfa0 0cdebcc CCharClassSoundEvent_Play_ovb0080 0cdc2f0 CCharClassSoundBaseEvent_PlayPicked_lcdc2f0 0d7c510 L0d7 0719894 CAudioComponent_StopSound_l719894
default | LoopSoundEvent | sSoundID one space, sNode empty. Volume and pitch 1, attenuation 500–3000, both stop flags true, fades 0, stop time −1, type N, rumble sync false, gain override −1. After GUI and manager checks the wrapper passes an empty context ID in place of sNode. Request stop/fade with a valid handle, live sound object and stop time ≥ 0. | R 0cc6b9c 0cc7a78 CCharClassLoopSoundEvent_Fire_ovb0066 0cdc910 CCharClassSoundBaseEvent_PlaySound_lcdc910 0d7c510 L0d7 0719894 CAudioComponent_StopSound_l719894
default | PlayVibrationEvent | sPath and sNode empty, eType Invalid. Attenuation 500–2000, gain, pitch and speed 1, pan 0.5, fades 0, 3D and loop false, stop on change and death true. Need owner and nonempty path to submit. | R 0ccbbec 0ccc95c CCharClassPlayVibrationEvent_Play_ovb0137
unresolved | StopVibrationEvent | sPath empty. Candidate forwards nonempty path with owner. Matching rumble entries get the stop flag. | R 0ce4c6c 0ce50c0 L0ce 0d7c604 L0d7 09da834 CRumbleComponent_Entries_ovb0083
default | CameraFXPresetEvent | sPreset empty, fDirX/Y/Z 0. Requires nonempty preset, player and player state. Mode 2 rejects a different target including null. Include position when a target exists. | R 0cadf7c 0cae608 CCharClassCameraFXPresetEvent_Send_ovb0094
default | StopCameraFXPresetEvent | sPreset empty. Nonempty ID goes to the manager's removal helper. | R 0ce1e6c 0ce2228 CCharClassStopCameraFXPresetEvent 0e03a78 L0e0 10e48d0 CCameraComponent_RemoveListener_l0e48d0
unresolved | FXCreateTrailEvent | Name, material and bone empty, RGBA 1 each, length 500, step 50, width 100, UV cycling false, cycling distance 0, lifetime −1, position and rotation offsets 0, link FXLINK_ATTACH_ENTITY. Candidate passes the record to actor +280. The receiver checks blocking and path before creation. | R 0bb05ac 0bb1704 L0bb 115439c fn_7101152988
unresolved | LuaCallbackEvent | sCallbackName one space. Candidate requires an owner, nonempty ID and +1e0. The helper looks up prefix.name and caches misses. | R 0cc820c 0cc85b0 L0cc 0305088 fn_7100305088
unresolved | LuaCommandEvent | sLUAFunction empty. Candidate forwards the text to a Lua helper that tests for result zero. | R 0cc8b0c 0cc8ec8 L0cc 109cba0 UnkTU2668_Lua_ovb0211
unresolved | StaticLUACallbackEvent | sLUAFunction empty. Candidate uses the unprefixed name with empty argument format. | R 0ce100c 0ce13c8 L0ce 0000790 HostArguments

## Unresolved

Mark | Question | Limit | Where
---|---|---|---
unresolved | Event bindings | Checked registrations, class tables and handler bodies against the +18 call. Need concrete slot targets even for named handlers. Also open are +30 for setting time and +38 for choosing a set. | 00687d8 reflection_VisitRange_l0687d8 0c97324 CActionInstance_Begin_lc97324
unresolved | Poses and timing | Neither the interval tests nor the pose sampler give the authored motion, actual shot frame or counter duration. See [Spider Magnet](spider-magnet.md#move) for the split between an action and movement code. | 006bb80 time_Timeline_ovb0044 1179878 CAnimationComponent_SamplePose_l179878 0931804 CMeleeComponent_Checks_ovb0041

## Check

From this directory build [animation_events.cpp](./animation_events.cpp) and run it with
`c++ -std=c++17 animation_events.cpp -o animation_events && ./animation_events`.
One synthetic sorted list has A, B, C and D at frames 0, 1, 1 and 3. Length is 3 frames. Wrap is an explicit input.
Unless fresh, assume the previous key was consumed. All visits pass except on an inactive walk. Track ends are
tested separately. This checks snapped keys, omitting real time, filters, layers, interruptions, named versus action
order, segment repeats and virtual calls.

Mark | From → to in frames | Expected calls | Where
---|---|---|---
proven | Fresh 0 → 0, then 0 → 1 | None, then ABC. An inactive walk consumes the same entries silently. | 0c96870 CActionInstance_Advance_lc96870 00686e0 reflection_VisitUpTo_l0686e0
proven | 1 → 3, wrap exactly | D. A is pending. With another frame left in this step the sequence is DABC. | 0c96870 CActionInstance_Advance_lc96870 0068678 L006
proven | 1 → 0 backwards, then forward to 1 | None both ways. Seeking to 1 with false,true can replay BC. | 00686e0 reflection_VisitUpTo_l0686e0 0068950 UnkTU42_Iter_ovb0274
