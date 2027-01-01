# E.M.M.I. grab, counter and Omega Cannon

What a catch can do in 2.1.0. See [senses and states](emmi.md) for detection, phase and the protector.
[Marks](README.md) apply to each row. Times in seconds unless marked, distances in game units.
A request names the next state sought, without assuming the frame in which it starts.

Function addresses omit `fn_710`. Files under `src/game/` omit `.cpp`. A, G and M stand for `CEmmyGrabSamusAttack`,
`CGrabComponent` and `CMeleeComponent` respectively, both directory and file prefix. B is
`behaviortree/CEmmyChaseAction/CEmmyChaseAction_`, S is `UnkStateMachineSetA3_b61`, 811 is `UnkTU811/UnkTU811_`.
812 is `UnkTU812/UnkTU812_`. L055 means `src/lifted/lifted_055.cpp` and similarly elsewhere.
R names files in `src/reflection/`.
A filename without a directory uses its class directory if any. A bare address in prose is a call in the cited file.
Track names omit `CCharClass`. Offsets and slots in hex. Defaults are reflection metadata.

## Types

| Mark | Type | Role | Where |
|---|---|---|---|
| proven | CEmmyGrabSamusAttack | Attack with its own 13 states, constructed inside the AI at +29708. | 053e5c0 811 ConstructEmmyAI_l53e5c0, 0505190 A Ctor_l505190, 0505b60 A InitStates_l505b60 |
| proven | CCharClassEmmyGrabSamusAttack | Derives from CCharClassAttack. Both grab classes have empty field registration bodies. Look elsewhere for the timings. | 0504a38, 0504e54 R CCharClassEmmyGrabSamusAttack, CEmmyGrabSamusAttack |
| proven | CGrabComponent | On the player, takes a description from the E.M.M.I. and a reference to it. | 05068c8 A Place_l5068c8, 113d940 G Grab_ovb0057 |
| proven | CGrabComponent | On the partner, receives the reciprocal setup once the reference resolves and its class passes. | 113c304 G Start_l13c304 |
| proven | CSamusGrabMovementState | Start submits the parameter table used by this state's CParams constructor to the owner's movement if present and the partner's typed USABLE lookup fails. | 113c304 G Start_l13c304, 09979d4 L099, 07cfd8c src/reflection_statics/statics_00, data/vtable_classes.csv |
| proven | CMeleeComponent | Reserves 20 events of 0x1c bytes in `MELEE_INPUT`. Registration offers the listener at +40 to the owner's input component when present, skipping duplicates. The melee scan reads count +7c and array +80. | 0928c0c M Ctor_l928c0c, 092922c L092, 0872860 CInputComponent/fn_7100871d7c, 0929404 M Checks_ovb0041 |
| proven | Actor components | The component cache checks kind and dynamic class. +1b8 holds CLifeComponent, +1c0 CPlayerLifeComponent, +1d8 CInputComponent and +2f8 CMeleeComponent when populated. | 0d78a30 src/game_s7/fn_7100d78a30, 115ddb8, 1161bb4, 0870440, 09288b0 R respective classes |
| proven | CAbilityEnergyWave | Ability selecting guns on the central energy path. | 0304c84 CAbilityEnergyWave_Start_l304c84 |
| proven | CSPBGun | Sends a spread of projectiles. | 085db1c CSPBGun_Fire_l85db1c |
| proven | CMissileBaseGun | Launches the special kind of missile. | 084ec4c CMissileBaseGun_Fire_l84ec4c |
| proven | CHyperBeamGun | Separate charge and beam hits. The gun and its stop routine both pass `HYPER_BEAM_COMMANDERX` to the manager. The first-charge field's description mentions CommanderX. | 08435f0 CHyperBeamGun_Update_l8435f0, 084523c CHyperBeamGun_Fire_l84523c, 08449ec CHyperBeamGun, 08458f8 CHyperBeamGun_Stop_l8458f8, 0842838 R CHyperBeamGun |
| proven | CSpecialEnergyComponent | Manages a separate energy amount. | 0a1fa98 CSpecialEnergyComponent_SetEnergy_la1fa98 |
| proven | CCentralUnitAIComponent | Armor and defeat. | 040484c CCentralUnitAIComponent_TakeHit_l40484c, 0404c24 CCentralUnitAIComponent_Defeat_l404c24 |
| proven | CCentralUnitComponent | Mode parameter used in the energy grant. | 076d04c R CCentralUnitComponent, 07727f0 UnkTU1176_Central_ovb0230 |
| proven | Other grabs | Kraid also passes a description and owner to the player's component. | 05fcc40 CKraidAIComponent/CKraidAIComponent_Send_b57, 113d940 G Grab_ovb0057 |

## Two ways to ask for a grab

| Mark | Test | Result | Where |
|---|---|---|---|
| proven | Contact | A live grab link on the attacker returns 6. If the manager's four-handle test fails, set hit state 2 and delegate. For a recognized target, reject target +200 byte +7b9, active target life list +468 or attacker +1b8 state 2. | 056a8d0 UnkTU812/UnkTU812_Hit_l56a8d0, 113d83c L113, 0df5c38 CGameManager, 1167340 L116 |
| proven | AI and door | Require current AI mode 2 or 6. Overlap of the AI target shape with a registered door FX owner's `door` collider vetoes it (owner +1b4 set, collision component present). | 056a8d0 812 Hit_l56a8d0, 054782c 811 Emmy_ovb0193, 07b55e4 R CCharClassDoorEmmyFXComponent |
| proven | Last contact gates | Reject subarea +110 nonzero together with the manager +1040 predicate, or subarea +148 equal to the target. Then issue kind 2 for that target before the attack check. Even the request path returns 6. | 056a8d0 812 Hit_l56a8d0, 0eef674 L0ee, 1053a98 L105 |
| proven | [Chase](emmi.md#chase) | Distance route needs E.M.M.I. AI and class, phase 2, destroyed protector and no active EmmyIgnoreChaseModeReachableTrack. AI slot +7f0 can pass directly, otherwise test reachability. | 051270c B Chase_l51270c, 0c164e8 R CCharClassEmmyIgnoreChaseModeReachableTrack |
| proven | Reachability fallback | Needs a target and false AI +868. Ordinary path needs movement mode 1, up.y ≥ .99 and a valid segment. Mode 4 with EmmyAllowCheckTargetReachableInSmartLinkTrack can use a valid link end with a 90-unit sweep and hit normal.y ≥ .99. | 054c504 811 CanWalkToTarget_l54c504, 0c15438 R CCharClassEmmyAllowCheckTargetReachableInSmartLinkTrack |
| proven | Floor | Both fallback paths check target height with tolerance 10, valid cell and enough connected side length to cover the x gap. Next edge needs direction dot > .99 and a clear cell predicate. A wall or ceiling fails the ordinary up test. | 054c504 811 CanWalkToTarget_l54c504 |
| proven | Chase mode | Leaving 0 unforced needs ≥ .75 s in 0 among other gates. After the gates pass the action sets its state even if it can't report `iEmmyChaseMode` (needs section and board +e8 clear). The box test needs a positive decision, action state 1, protector destroyed and target +1f8. | 051270c B Chase_l51270c, 0511f04 B SetState_l511f04, 05140b0 L051 |
| proven | Which side | Form an axis-aligned box from the E.M.M.I. position and two points at the forward tip, y +210 and −90. Tip = position + projected forward × reach. Use target bounds, touching counts. Active first entry kind 5 via owner +298 adds 50 to reach. | 051270c B Chase_l51270c |
| default | Reach | `fPhase2GrabDistance` at +dc is 160, hence 210 with that extension. | 056b2fc R CEmmyConfiguration, 051270c B Chase_l51270c |
| proven | Miss | Outside the box, return. Inside, still need animation, false 1179c3c on key `f4061ff25a2163d6` (K below) and no IgnoreLaunchEmmyGrabByDistanceTrack. | 051270c B Chase_l51270c, 0c317d8 R CCharClassIgnoreLaunchEmmyGrabByDistanceTrack |
| proven | Both routes | Look up `EMMY_GRAB_SAMUS_ATTACK`, query attack +58 with mode 0. On approval, request start through the attack component if available. Start can still reject movement mode 2, a failed +170 test or a failed start operation. | 0504c90 L050, 051270c B Chase_l51270c, 056a8d0 812 Hit_l56a8d0, 1134420 CAIAttackComponent_StartAttack_l134420 |
| proven | Attack's own gate | Require attack state 1. Missing target or non-E.M.M.I./missing AI then passes. Otherwise reject +1b8 kind 2 on either actor and apply the slide exception below. | 05061d4 A CanGrab_A3_b64 |
| proven | Slide exception | Target movement state 3 fails if EmmyFloorSlideAllowedTrack plays on the attacker, or if its +29418 list or +29f26 is active and 1179c3c(K) succeeds. | 05061d4 A CanGrab_A3_b64, 0cf4e68 R CCharClassEmmyFloorSlideAllowedTrack |
| unresolved | Scope | The two callers and gate don't settle the +58 binding, a general freeze or cloak veto or all surface cases. See [camouflage](emmi.md#optic-camouflage) for perception. | 056a8d0 812 Hit_l56a8d0, 051270c B Chase_l51270c, 05061d4 A CanGrab_A3_b64 |

## Attack states

```
Q > 0      1 → 2 → 4 → 5 → 9 → 10 → 12   or shortcut 1 → 3 → 9
Q ≤ 0      3 or 4 → 8 → 10
Early fail 4 → 6 → 10                     6, 8 or 9 → 11
Win        first → 7                      second → 13
K message kind 1 can take 3 → 9 or 4 → 5 independently of Q
```

P and R2 here are preparation delays, Q and Q2 the two counter timers. T is the tutorial flag from AI slot +818.
A lock below means the current player's `CLifeComponent.bCurrentLifeLocked` (+5c). See the next table for presses
and animation messages that can interrupt this diagram. Action stems below omit `grabemmysamus` after state 2.

| Mark | State or rule | Entry and next request | Where |
|---|---|---|---|
| proven | Numbering | The constructor assigns 1–13. Initialization pairs each with entry and where present update callbacks and requests 1. The action table is indexed by this number. | 0505190 A Ctor_l505190, 0505b60 A InitStates_l505b60, 050a8f8 A fn_71005077f8 |
| proven | Clock | Apply pending state and step (can repeat within the tick) with dt divided by the positive owner rate, else dt. The rate helper substitutes 1 for a negative or absent factor. | 0509960 A Tick_l509960, 0d7ce40 CEntity |
| proven | 1, reset | Clear timers, empty base action. Start calls `CurrentScenario.OnEmmyGrabStart` with owner if available, samples T and both grace rolls, then requests 2 or 3. | 050a8f8 A fn_71005077f8, 0510fd8 A Grab_ovb0014, 0506370 A Start_l506370 |
| proven | Shortcut to 3 | Requires false manager +498 slot +68, no EmmyGrabOnlyImpactTrack, phase 2, destroyed protector, AI board chase mode 1 (fallback 0), and movement kind 1 or Proto. Otherwise 2. | 0506370 A Start_l506370, 05140b0 L051, 04fa488 R CEmmyProtoAIComponent |
| proven | 2, impactemmy | Send to player life +188. EmmyGrabOnlyImpactTrack sends +c8 zero and resets to 1. Ordinary request carries +c8 one and forced mode 2. Life +70 equal to 2 resets, otherwise request (.6, .1) from 0df6c78 (target, duration). | 050b928 A Hit_l50b928, 0507d24 A fn_7100507d24, 0df6c78 CGameManager_FadeTo |
| proven | 2 → 4 | Elapsed > .18 or AI +2a6c0 set clears that flag and requests (1, 0). Subarea +110 equal to 2 skips both input key removal and the request for 4. Otherwise remove the key added at impact if player and input exist, then request 4. | 050b928 A Hit_l50b928, 050be58 S, 0872460 CInputComponent, 086f870 UnkTU1325/fn_710086f870, 0870150 L087, 086f718 UnkTU1325_Remove_l86f718 |
| proven | 3, nobarrierfar2 | If current player differs from Samus and 0df34c8 fails, request ForceDead(false,false) unless locked, then reset. Else place with (50,350,242,false,true). Positive Q starts P and sets effects scale +6c8 to (2 / Q) × P + 2, else delay zero. At expiry read Q again, requesting 9 if positive, else 8. | 050c06c A Grab_ovb0014, 050c258 S, 0552ee4 L055, 0552d94 src/game_s2/fn_7100552d94 |
| proven | 4, prep1 | Place with (50,350,250,true,true). Same delay and scale rules as 3. Missing +700 invokes release handling. At expiry read Q again, requesting 5 if positive, else 8. | 050c5b4 A Setup_A3_b67, 050c698 A Update_l50c698, 0552ee4 L055, 0552d94 src/game_s2/fn_7100552d94 |
| proven | 5, qte1 | Clear press latch and start Q. Without latch, expiry requests 9 unless bAlwaysWinQTE1 selects 7. | 050c914 A Grab_ovb0014, 050ca38 S |
| proven | 6, qte1earlyfail | First try spent. Start R2 and on expiry request 10. | 050ccc8 A fn_710050ccc8, 050ce60 S |
| proven | 7, qte1win | Send win action and set success (+6b0). Tick advances elapsed time. See release below. | 050d07c A Reset_A3_b68, 05110d4 A Tick_b54 |
| proven | 8, qte1notime | Start R2 and on expiry request 10. | 050d510 A Grab_ovb0014, 050d67c S |
| proven | 9, prep2 | Start R2, replaced by .4 with T. Then crossing from > .2 to ≤ .2 with T calls the tutorial helper. T and owner 1179c3c(K) defer the expiry test after decrement. Expiry requests 10. | 050d7cc A Enter_l50d7cc, 050d964 A Release_l50d964, 050dbec A ShowGrabTutorial_l50dbec |
| proven | Preparation scale | In 6, 8 and 9 with valid AI and class, +6c8 gets (2 / Q2) × initial delay + 2. With positive delay the effects helper uses this scale and the remaining fraction. The press compares the remaining seconds at +6bc. | 050ccc8 A fn_710050ccc8, 050d510 and 050c490 A Grab_ovb0014, 050d7cc A Enter_l50d7cc, 050b19c A Step_l50b19c |
| proven | 10, qte2 | Clear latch. Valid AI and class supply Q2. Without latch subtract the step. At ≤ 0 with T clear, request 13 if locked, 12 otherwise. T suppresses this timeout. | 050e384 A Grab_ovb0014, 050e9e4 S |
| proven | 11, qte2earlyfail | Send action. Unless locked, seed +6c0 with the player's action entry +28 minus .3. Tick decrements a nonnegative value and parks it at −1 on expiry. | 050eca0 A Reset_A3_b68, 0511188 A TickCountdown_A3_b64 |
| proven | 12, qte2fail | Same entry and countdown as 11, also clear +6cc on update. Neither countdown itself requests another state. | 050eca0 A Reset_A3_b68, 0511258 and 0511188 A TickCountdown_A3_b64 |
| proven | 13, qte2win | Send second win and set success. Like 7, the tick updates time without deciding the release frame. | 050ef1c A Grab_ovb0014, 0511324 A Tick_b54 |

## What a press can change

| Mark | Test | Result | Where |
|---|---|---|---|
| proven | Mapping | For each button event, include Melee (0x80) if every input bit belongs to the binding and the queue has room. Look up the action in the selected slot (index ≥ count resets to 0). Missing key gives mask 0. | 0873208 CInputComponent_Update_l873208, 0872d00 CInputComponent_CollectActions_l872d00, 0f0cc48 CPlayerInfo_Lookup_b49 |
| proven | Delivery | Input update skips event delivery when disabled or blocked. It queues Melee with the incoming phase and forwards unblocked events to listeners with enabled owner components, an entity, input and queue space. Phase 1 starts, 2 holds, 3 releases, as seen also on stick transitions. | 0873208 CInputComponent_Update_l873208, 024fbc8 L024, 10db858 UnkTU2689_StickEvents_l0db858 |
| proven | Samus's event | In 0929384 scan only if melee passes 024fbc8, 1196fd8 is false and owner input exists with 087238c false. Phase 1 for EInputAction.Melee (0x80) or pending retry runs the melee check. On approval clear pending and call start. Clear event count after scanning. | 0929384 L092, 1196fd8 UnkUnit2730/fn_7101196fd8, 087238c L087, 0929404 M Checks_ovb0041, 08748b8 src/clones/clones_02, data/reflection_enum_values.csv |
| proven | Readiness | Reject scenario `s004_testvisual04`. With player movement +208 require bit 0 from current state slot +f8. Without it require +210, state +2288 outside 2 and 3 and successful 0df34c8. Then check walking permission or clear byte +7e4 on player +200. | 09299bc M CanMelee_l9299bc, 09ed4dc L09e |
| proven | Retry | Owner IgnoreMeleeTrack blocks approval. So can player movement +51b0 together with 09e69c4. The latter rejection sets retry. On either path a found IgnoreMeleeTrack replaces retry with bBufferInput. | 09299bc M CanMelee_l9299bc, 0d0ebf8 R CCharClassIgnoreMeleeTrack, 09e69c4 UnkTU1501_Movement_ovb0152 |
| proven | Interval | Otherwise reject while melee +9c plus ability tunable +30 exceeds manager time +2444, bypassing the retry write. The ordinary attack branch stamps +9c with that time. The live grab branch calls 113f200 without that write. | 09299bc M CanMelee_l9299bc, 0929bbc M StartAttack_l929bbc, 113f200 L113 |
| default | Input | bWalkingMeleeEnabled true, bBufferInput false, fMinTimeBetweenMeleeActions .83 s. This timestamp check does not establish .83 s between linked counters. | 10d4bb8 R CPlayerMovement_CTunablePlayerMovement, 0d0ecec R CCharClassIgnoreMeleeTrack, 02fadb8 R CAbilityComponent_CTunableAbilityComponent |
| proven | Live link | Start can defer if player movement remains absent. With movement and a live grab, take the grab path before ordinary melee. Call AI +358 where present on owner, then partner (+c8 preferred over +d0). | 0929bbc M StartAttack_l929bbc, 113d83c and 113f200 L113 |
| proven | Timestamp reset | During pairing, Start writes −FLT_MAX to the owner's cached melee component at +9c if present. That removes a recent attack's timestamp from the next interval test on that component. | 113c304 G Start_l13c304, 0d78a30 src/game_s7/fn_7100d78a30, 09288b0 R CMeleeComponent, 09299bc M CanMelee_l9299bc |
| proven | AI receiver | 0557934 looks at owner +278's current attack +1a0. If it's an E.M.M.I. grab attack it calls the state test below. | 0557934 L055, 0504d60 R CEmmyGrabSamusAttack |
| unresolved | Dispatch | AI +358 to that receiver is a candidate. The sender and receiver don't prove the slot. The selected mapping's actual button mask for Melee remains unknown. | 113f200 L113, 0557934 L055, 0872d00 CInputComponent_CollectActions_l872d00, 0f0cc48 CPlayerInfo_Lookup_b49 |
| proven | Veto | With T, finding the exact animated camera class at the +7c8 ID with a different ID from global 71726de5d8 suppresses the test. No current state also returns. | 050b19c A Step_l50b19c, 10e7f90 R CAnimatedCameraCtrl |
| proven | Early in 4 | Remaining +6bc ≤ first grace AND first roll passed → 7, otherwise 6. No corresponding case for 3. | 050b19c A Step_l50b19c |
| proven | Early in 6, 8 or 9 | Run the tutorial cleanup then request 13 for T, life lock, or remaining ≤ second grace with second roll passed. Else 11. Missing class gives a grace threshold of −1 for either check. | 050b19c A Step_l50b19c, 050b7bc L050 |
| proven | In 5 or 10 | Latch the press. Request 7 or 13 respectively unless Samus has IgnoreMeleeHitTrack. While latched the ticks wait for that track to clear instead of counting down, except that T lets the tick in 10 go straight to 13. Further calls in 11/12 have no switch case. | 050b19c A Step_l50b19c, 050ca38 and 050e9e4 S, 0d0e6e8 R CCharClassIgnoreMeleeHitTrack |
| proven | Paused preparation | Samus's IgnoreMeleeTrack pauses the countdown in 3, 4, 6, 8 and 9. Elapsed time still advances. | 050c258, 050ce60, 050d67c S, 050c698 A Update_l50c698, 050d964 A Release_l50d964 |
| proven | Tutorial | With T (+790), holder and composition, add the tutorial key to the owner's animation and the target's if present. A camera request also needs a receiver. The exact animated controller, if found, gets the key too. | 050dbec A ShowGrabTutorial_l50dbec, 117ab64 CAnimationComponent/fn_710117ab64, 002fd10 UnkTU39_GuiKeys_ovb0250 |
| proven | Early second attempt | With T, request exit from the available composition (OnExit if shown). Remove the key from the exact animated controller if found, then from the owner and available target animations. | 050b19c A Step_l50b19c, 050b7bc L050, 0b8903c GUI/CTutorialComposition, 117ab64 CAnimationComponent/fn_710117ab64, 002ffb4 UnkTU39_RemoveKey_l02ffb4 |
| proven | Proto | One predicate returns the inverse of EMMY_PROTO_GRAB_TUTO_LAUNCHED (true without the section). On its successful facing and gap path, TryGrab with +818 true and target movement present adds that ID to the target's movement state 3 keys and AI +29418. | 04fc4a8 CEmmyProtoAIComponent_GrabTuto_A3_b66, 04fd8f0 CEmmyProtoAIComponent/fn_71004fd8f0, 04fb1d0 CEmmyProtoAIComponent_TryGrab_l4fb1d0, 002fd10 UnkTU39_GuiKeys_ovb0250 |
| proven | Shortcut timing | Entry to 9 with argument 3 asks to seek K and 7c5476647f60cdaa on owner and available target. Convert 23 frames through the action timing map for each existing track object. | 050d7cc A Enter_l50d7cc, 1178010 CAnimationComponent/fn_7101178010, 070d884 L070, 0c96794 L0c9, 0b8af0c UnkTimelineMotion, 0c95f74 CActionInstance_SetTime_lc95f74 |
| proven | Animation route | Placement can connect a player animation listener. Message kind 1 on K also requests 3→9, 4→5, 5→9, 6/8/9→10, 10→13 if locked else 12. This last route doesn't test T. | 05068c8 A Place_l5068c8, 0510fc0 L051, 050aae4 A fn_710050aae4, 050add4 S |
| proven | Random delay | AI +29ee0 slot +d8 supplies P from +f4/f8/fc and R2 from +108/10c/110. Each pick indexes by the low 15 random bits modulo 3. Q comes from +11c there. | 0552d94 and 0552e3c src/game_s2/fn_710…, 0552ee4 L055 |
| proven | Grace | AI class +10 slot +d8 supplies percentages +100/+114, grace +104/+118 and Q2 +120. Start initializes both passes false. Given a valid class, draw separately for each, testing 100 × normalized low 15 bits ≤ percentage. Even zero accepts a zero draw. | 0506370 A Start_l506370, 050b19c A Step_l50b19c, 050e384 A Grab_ovb0014 |
| default | CEmmyConfiguration | fGrabPreparationTime1–3 = .2/.5/.8, fGrabSecondPreparationTime1–3 = .5/.7/.9. GraceTimeProbability 100 for both, GraceTime .1 and .05. fGrabQTETime and fGrabSecondQTETime both .1. | 056b2fc R CEmmyConfiguration |
| default | First timeout | bAlwaysWinQTE1 false, so unlatched expiry goes to 9. | 0537ce8 R CEmmyAIComponent_CTunableEmmyAIComponent, 050ca38 S |
| unresolved | Effective openings | Start, step and delay pickers don't settle difficulty or grab-count adjustments elsewhere, whether the Proto predicate occupies +818, or per-variant +d8 overrides. Need class settings and action timelines for the two Ignore tracks' start/end frames, K messages and their order against input. | 0506370 A Start_l506370, 050b19c A Step_l50b19c, 0552d94 and 0552e3c src/game_s2, 050aae4 A fn_710050aae4 |
| unresolved | Ordinary hits (draft) | The draft considers prior victims and an IgnoreMeleeHitTrack exception for frozen targets. That isn't evidence for the linked press or a catch veto. | 092b970 drafts/game/CMeleeComponent/CMeleeComponent_HitActor_l92b970, 0929bbc M StartAttack_l929bbc |

## Placing the pair and letting go

| Mark | Step | Result | Where |
|---|---|---|---|
| proven | Search | Except for kind 10, try the target side first, allowing a listed spot to intervene. On failure or kind 10 try the owner's position, exchanging sides and changing (a,b,c) to (a+c,b−c,−c). Both pass 3000. | 050747c A FindGrabSpot_l50747c |
| unresolved | Placement (draft) | The search draft compares clearance ahead and behind and shifts both x coordinates. Exact floor, wall and ceiling placement and final separation need this solver and authored motion. | 05084dc drafts/game/CEmmyGrabSamusAttack/CEmmyGrabSamusAttack_SearchSpot_l5084dc, 050747c A FindGrabSpot_l50747c |
| proven | Snap | Placement clears success. With an active spot, set the owner's angle, applying the full transform only with snap (+701), forced in 3 and 4. Send actions to owner and available player animation and queue the grab if the player has that component. | 05068c8 A Place_l5068c8, 050c06c A Grab_ovb0014, 050c5b4 A Setup_A3_b67 |
| proven | Alternative | Active, unsnapped placement with GrabInterpolateActorPositionsTrack on the owner moves both by the same velocity × original dt and applies the residual when interpolation stops. | 0509960 A Tick_l509960 |
| proven | Pairing | The player component takes pending state 1. With no active links and a live pending partner, owner +3ac ≥ 0, a positive 119dc88 test, state kind 2 or a new link cancels. Else start, which still needs a valid other component and class. | 113d940 G Grab_ovb0057, 113e82c G Update_l13e82c, 113c304 G Start_l13c304 |
| unresolved | Movement | The parameter table matches. Nearby code writes state ID 11 and two helpers call player life routines. Neither proximity nor the CParams table establishes these as the grab state's entry and exit slots. | 0997878, 09978d8, 099793c, 09979d4 L099, 113c304 G Start_l13c304 |
| proven | Scripts | With the link intact, the initiating component's script can get OnStartGrab(partner name), the partner OnGrabbedBy(). End calls AI +360 where present, follows the reverse link if necessary, clears references, restores movement and can send OnEndGrab(partner name) and OnEndGrabbedBy(). | 113c304 G Start_l13c304, 113b8cc G End_l13b8cc |
| proven | Tracks | For a live link with +1d8 clear and own animation, end on 11782ec(K) or missing own track (GrabberTrackTrack for link +d0, GrabbedTrackTrack for +c8). The +d0 side in component state 2 also requires a live partner and both tracks where animated to carry, else ends. +f8 chooses carry roles. | 113def8 G Update_l13def8, 113e82c G Update_l13e82c, 0cff148 and 0cfe868 R corresponding tracks |
| proven | Carry | The +d0 update multiplies dt by 10d6858() with manager slow motion (+c8 or +10c, +c4 set, +c6 clear) and owner AllowSlowDownDutingGrabTrack, separately from the attack clock. With target movement and animation, interpolate translation. IgnoreGrabSlavePositionInterpolationTrack pauses that clock. ApplyGrabPositionOffsetTrack can ramp offset by frame before probing. | 113e82c G Update_l13e82c, 0509960 A Tick_l509960, 10d6858 L10d, 0bfd9c8 R CCharClassAllowSlowDownDutingGrabTrack, 113e31c G Carry_l13e31c, 0c2e5d8 and 0bfded8 R corresponding tracks |
| proven | Win action | For 7/13 cap distances +788/+78c at 400. Choose `_samus` for 13 with first ≥ second, else `_emmy`. Append that side and first fitting band (400/300/200/100 → 4m/3m/2m/1m) if one fits. +702 and +703 add `_tunnel` and `_mb` respectively. | 05077f8 A fn_71005077f8, 05096b4 A fn_71005096b4, 05113b0 A fn_71005113b0 |
| proven | Extra displacement | Subtract chosen band from that side. Scale vector +758 by the first distance left, limited to 100 and to 400 minus band (zero band if none), into the player grab's +180 offset. | 05096b4 A fn_71005096b4, 113e31c G Carry_l13e31c |
| proven | Release caller | After 0540810(false), the AI helper calls release if the owner's current attack is an E.M.M.I. grab. See the dispatch gap below. | 0558794 L055, 0504d60 R CEmmyGrabSamusAttack |
| proven | Release handler | Reset to 1, clear `EmmyGrab`, reset the animation pair and restore (1,0) via 0df6c78. With success and valid AI and class, request stagger 3 or 4 (+702), call AI +820(T) and report kind 1 for the player. | 0507a28 A Send_b58, 0507d24 A fn_7100507d24, 050802c A Release_l50802c |
| proven | Cleanup | Where present remove the life +468 key added at attack start and the input key from impact. Remove EmmyGrabWater from the camera list and clear the indexed lists in the music manager. | 0506370 A Start_l506370, 0507d24 A fn_7100507d24, 116a150 and 116a158 L116, 002ffb4 UnkTU39_RemoveKey_l02ffb4, 0872460 CInputComponent, 10e4a80 L10e, 00312c4 UnkTU39_FloatKeys_ovb0250, 0fd8720 sound/CMusicManager/CTunableMusicManager/fn_7100fd8720 |
| default | Requested stun | fStaggerTimeGrab 3, fStaggerTimeGrabTuto 7 with T. bAfterGrabGotoSearch false skips the extra search call. | 0537ce8 R CEmmyAIComponent_CTunableEmmyAIComponent, 050802c A Release_l50802c |
| proven | Deferral | Movement kind other than 1, 10cab0c, missing grab component, live grab or a tracked cell passing 02b005c stores the duration and kind for later. Update can retry when clear. | 054efb0 811 Stagger_l54efb0, 054d16c 811 Update_l54d16c |
| proven | Stagger | Clear path still needs positive time and empty +29418 list. Register the duration. Kinds 3 and 4 can send `grabemmysamus-stagger_loop` and `grabemmysamustunnel-stagger_loop` respectively. | 054efb0 811 Stagger_l54efb0 |
| proven | Recovery | Update steps that list with dt / owner rate subject to gates including animation present and no EmmyIgnoreStaggerTimeTrack. The recovery helper with false and no live grab can select separate ordinary or tunnel recovery actions from those loops. | 054d16c 811 Update_l54d16c, 0c16f08 R CCharClassEmmyIgnoreStaggerTimeTrack, 0553154 811 Recover_l553154 |
| proven | Pause near Samus | With both tested colliders disabled, AI +3f set and target steering, pause within 800 horizontally when sign(heading) = sign(E.M.M.I. x − target x). Require motion beyond the .1 tolerance or a slide with slide count ≤ 5. Use facing matrix element 2 when still. | 054d16c 811 Update_l54d16c |
| unresolved | Free to hunt | Release and recovery don't identify the exact frame control returns or the next [hunt state](emmi.md#states). Need the +360 grab-end dispatch, AI callbacks and action lengths. | 050802c A Release_l50802c, 0553154 811 Recover_l553154, 113b8cc G End_l13b8cc |

## Failure and death

| Mark | Step | Result | Where |
|---|---|---|---|
| proven | No success | Release with +6b0 clear and the state 3 conversion failure both request ForceDead(false,false) on player life unless locked. Missing placement in 4 can reach release. The reflected ForceDead wrapper calls slot +180 with two booleans. | 0507a28 A Send_b58, 050c06c A Grab_ovb0014, 050c698 A Update_l50c698, 115deac R CLifeComponent, 1161700 CLifeComponent_ReadProps |
| proven | Attack end | A separate end routine requests 1, disconnects the listener, calls `CurrentScenario.OnEmmyGrabEnd` with owner if available and notifies the registry. | 050a30c A fn_710050a30c |
| unresolved | Death dispatch | Candidate 115be90 calls 11607ac, which outside state 2 calls +168(true,0) then +1d0(2,request). Generic 1160e30 changes state and calls +1c0 on entry to 2. Neither this nor the failure ticks prove the player override, release frame from 11/12 or outcomes by mode or difficulty. | 115be90 L115, 11607ac CLifeComponent_Life_ovb0000, 1160e30 CLifeComponent_SetState, 0511188 and 0511258 A TickCountdown_A3_b64, 0507a28 A Send_b58 |
| proven | If player death runs | Report counter 0 with value 1, copy manager +734 to +73c, end a linked grab. With manager +178 call CurrentScenario.OnPlayerDeadControl. Then call logiccallbacks.OnPlayerDead and CurrentScenario.OnPlayerDead with actor name. | 1167e58 CPlayerLifeComponent_Die_l167e58, 0dfd164 L0df |
| unresolved | Save | The death routine's final call with true supplies loading names if the screen isn't busy. It doesn't establish the restored checkpoint or a disk save. Trace the continuation after the death menu. | 1167e58 CPlayerLifeComponent_Die_l167e58, 0e19954 UnkTU2559_LoadingNames_ovb0262 |

## Central Unit energy

E, P, D, H, Z and U use the same filename convention as A. They stand for CAbilityEnergyWave, CSPBGun,
CMissileBaseGun, CHyperBeamGun, CHeatableShieldComponent and UnkTU1176. ID is `src/game_s7/fn_7100ae39e0.cpp`,
J is `src/tables/strid_table_7100031894.cpp`. The two grants use float amounts.

| Mark | Step | Result | Where |
|---|---|---|---|
| proven | Armor | After a zero base result and before explosion, accumulate damage or take the threshold directly on SHINE_SPARK (0x8000). Reaching the threshold sets the local flag and requests bHasExploded on the AI board. This armor branch zeroes damage and marks the hit handled. The armor lookup uses a named life tunable. | 040484c CCentralUnitAIComponent_TakeHit_l40484c, 0408770 CCharClassCentralUnitAIComponent/fn_7100408770, 08a40c0 CBasicLifeComponent_DamageFlag_l8a40c0 |
| proven | Defeat | Run base defeat, mark the scenario and owner, handle the optional death action, disable the collision component if present and call the linked Central Unit door life helper if found. | 0404c24 CCentralUnitAIComponent_Defeat_l404c24, 04056fc src/reflection_statics/statics_00, 08ca284 L08c, 024fa0c CActorComponent/fn_710024fa0c |
| proven | Grant | 0775358 calls the grant before the Caves name test. With current player inventory, give ITEM_CENTRAL_UNIT_ENERGY. Mode 1 also gives ITEM_CENTRAL_UNIT_DECAYED_ENERGY. Keep a positive amount, else request 1. | 0775358 and 07727f0 U Central_ovb0230, 077b740 L077, 11437bc L114, 0ae39e0 ID |
| proven | Caves | After the grant call, the PRP_CV_CentralUnitCaves branch looks up Door015 (CG-CG). With a matching door life component it runs the door helper, which disables eligible vignettes and calls CurrentScenario.OnDoorOpened if available. This is separate from the door FX loop below. | 0775358 U Central_ovb0230, 02af860 src/reflection_statics/statics_00, 08cdf84 UnkTU1376_Door_ovb0251 |
| default | Mode | eMode starts at 0, so the extra grant needs a different setting. | 076d04c R CCentralUnitComponent, 07727f0 U Central_ovb0230 |
| proven | Different meter | SetEnergy caps at maximum, cuts values below .5 to zero and handles reserve. Its current energy ID is ITEM_CURRENT_SPECIAL_ENERGY. | 0a1fa98 CSpecialEnergyComponent_SetEnergy_la1fa98, 0ae39e0 ID |
| proven | Removal | With current inventory and positive central energy, request zero for both IDs. With Samus available also call EnergyWave +a0(true) and, if present, the aim helper with 2. One caller requests state 5 then drains. Another checks the E.M.M.I. AI and its +29558 link. | 07738c8 U Drain_l7738c8, 11428bc and 11406b4 L114, 0df5460 UnkTU2553_Manager_ovb0205, 0773768 UnkStateMachineSetA5_b61, 0ba874c L0ba |
| unresolved | When | Neither defeat and grant nor the drain callers and reflected EmmyDeathRemoveCUEnergyEvent settle the transition from defeat to grant, the event slot or its frame. Need the state callbacks and action timeline. | 0404c24 CCentralUnitAIComponent_Defeat_l404c24, 0775358 U Central_ovb0230, 0ba874c L0ba, 0ba84a8 R CCharClassEmmyDeathRemoveCUEnergyEvent |

## Stream and charged shot

| Mark | Step | Result | Where |
|---|---|---|---|
| proven | Ability | The energy query needs effective ability state 4 and positive central energy. For outer state 7 use the substate. Start with a local gun saves a gun ID (active MultiLockon state 6 can replace it) and can send OnAbilityEWBegin when reason differs from 2. | 0304bd4 E HasCentralUnitEnergy_A2_b71, 0304c84 E Start_l304c84 |
| proven | Gun requests | On the gun path with central energy and no positive decayed amount, select SPBGun then SpecialRocket. With decayed energy the rocket selection needs the queried gun and its +30() test. | 0304c84 E Start_l304c84, 0031894 J, 0306800 L030, 083f32c CGunComponent_Select_l83f32c |
| proven | Tutorial | When the owner name contains `SPR`, initial door listener setup sends the mission log message `#MLOG_TUTO_OMEGA_CANNON`. At step −1, passing the input and camera class tests requests the prompt `#CAVE_CENTRALUNIT_TUTO_SHOOT_MANUAL`. With `SPR` in the name this also sends `#MLOG_TUTO_OMEGA_BLASTER` to the mission log. A monitored grab outside 1, 7 and 13 marks the tutorial closed and requests exit if newly closed. A closed tutorial can reset on 7 or 13. | 0a5377c CSPRTutoLogicAction_Update_la5377c, 050b910 L050, 0504d60 R CEmmyGrabSamusAttack, 0b8903c GUI/CTutorialComposition |
| proven | Stream | CantFireTrack blocks. K actions starting `spr_` need AllowSPBShotTrack. Start and update can begin a burst, update can retry the action and loss of eligibility can stop it. | 085e6d4 P CanFire_ovb0058, 085e504 P Start_A5_b63, 085eb68 P Update_l85eb68, 085e7e8 and 085e918 P Send_b54 and Send_b57 |
| proven | Spread | After owner and +48 approval a live shot walks the spread row, skips invalid offsets and breaks on shot failure. Even after a break it decrements nonzero cooldown, else reloads and cycles rows. A non-live call skips both loop and cooldown. | 085db1c P Fire_l85db1c, 08372ac UnkTU1303/fn_71008372ac, 085ddb4 P Shoot_l85ddb4 |
| proven | Rocket charge | Clear charge on reset (+3dc, then consumed), effective state other than 6, action 2376ca3f9e17e420 or gun +128 set without MaintainSPRTrack. The reset writer tests for CMissileBaseGun. | 03041c0 E Charge_l3041c0, 0305818 L030, 084de80 R CMissileBaseGun |
| proven | Hold or build | In state 6 with those action and gun gates clear, aim mode 2 and permission below are needed to grow charge below 1. Otherwise retain it. Add dt / fSpecialRocketTimeActivate. Crossing strictly above 1 caps it and sends the completion key if a timeline exists. | 03041c0 E Charge_l3041c0 |
| proven | Permission | Needs player movement, +f9 clear, +3b8() false, no active HangTrack and no action containing `fallend`. | 0dadf20 CTunableAIManager_UpdateAimFocus_ldad7d4, 09e12d0 src/clones/clones_03 |
| default | EnergyWave | fSpecialRocketTimeActivate 2 s, fSpecialRocketSpeed 10000 units/s, bSpecialRocketUseInitialAcceleration true, fSpecialBurstWidth 5. Weapon boost damage multipliers for emmy and emmycave are 1. | 0303484 R CAbilityEnergyWave |
| proven | Ammo test | In ability state 6 require full charge. Require owner. With inventory reject +1e0() ≤ 0. Then require elapsed time ≥ any positive +1b0() interval, nonempty name and positive cache count. | 084eb44 D Ammo_ovb0103, 0835a14 L083 |
| proven | Shot | Fire requires +48 approval and owner. For nonempty ammo ID request current amount minus one before loading the projectile. With missile movement, kind 2 sets +5f8 and adds flag 0x80. +4 can add 0x400. | 084ec4c D Fire_l84ec4c, 084f22c D Ammo_ovb0103 |
| proven | Weapon IDs | Kind 2 uses EWeaponType.SpecialEnergyMissile (0xb) for audio. Beside the candidate SPB getters, 085e178 returns 0x80 and 085e180 passes 4 to the shot manager. Weapon 4 is SpecialEnergyBeam, 5 HyperBeam. | 084ec4c D Fire_l84ec4c, 085e158, 085e168, 085e178 and 085e180 L085, 0ed6448 CShotManager/CTunableShotManager/fn_7100ed6448, 0ecfb5c src/clones/clones_05, data/reflection_enum_values.csv |
| proven | Projectile fields | P needs a projectile from +40(). It fills strength from +198/+180/+188 and writes +1a0/+1a8 results at +18/+1c. D's missile path gets flags from +198, damage from +180 and writes the last pair at +408/+40c. | 085ddb4 P Shoot_l85ddb4, 084ec4c D Fire_l84ec4c |
| proven | Flight | +5f8 replaces top speed, using initial/top if the original top speed is positive and zero ratio otherwise. With acceleration enabled use launch speed, then a sine ramp, then full speed past boost time. Otherwise start at full speed. Boundary tests can end flight. | 0aba8a4 CMissileMovement_Update_laba8a4 |
| default | Heat | SPB maximum/fraction .75/0, SPR .99/.4. D's getters read the pair in effective state 6, else 0. If passed through unchanged, neither maximum lets the capped increment raise heat from below 1 to 1. SPB adds zero at those defaults. Its damage and charge multiplier default to 0 too. | 085d244 R CSPBGun, 084e1d0 R CMissileBaseGun, 084f768 and 084f7c8 D Tunable_b49a4, 086bf60 Z Heat_l86bf60 |
| unresolved | Loadout | Selection, projectile writes and nearby getters don't bind P's damage flags or the heat slots. Shipped damage, heat, shot rate, ammo ID, controls and range need gun and ability settings, projectile lifetime and action bindings. | 0304c84 E Start_l304c84, 085ddb4 P Shoot_l85ddb4, 085e158, 085e168 and 085e178 L085, 084ec4c D Fire_l84ec4c |

## A separate Hyper Beam path

| Mark | Step | Result | Where |
|---|---|---|---|
| proven | Arm | Inactive with animation and no IgnoreHyperBeamTrack can arm. ForceHyperBeamFireTrack overrides checks including CantFireTrack, IgnoreHyperBeamTrack and movement +3b8(). | 0846aac H Track_b50, 08434b8 H Flags_ovb0127 |
| proven | Update | Unless forced, IgnoreInputTrack, owner life state 2 or a positive input list test releases and clears active and charge. A new block releases, continued block accumulates time. Clearing it rearms. Otherwise a positive delay spends the step, then later steps add dt up to the charge limit. | 08435f0 H Update_l8435f0, 0844408 H Release_l844408, 087238c and 087017c L087, 0d0d6d8 R CCharClassIgnoreInputTrack |
| proven | Retention | Release while active and charged (+1900) stops the beam, clears charge and +1902 and records interruption from block flags. Release itself leaves partial charge on the uncharged path. | 0844408 H Release_l844408, 08458f8 H Stop_l8458f8 |
| default | Timing | With the part found on rearm, use first charge 4 s without +1900, interrupted .07 s with +18a4, otherwise single .5 s if elapsed > .4, repeated .3 s if not. A timeline path adds about .067 s delay. | 0843a50 H Arm_l843a50, 0842838 R CHyperBeamGun |
| default | Values | fDamageAmount 0, fChargeDamageMult 0, fMaximumHeat .75, fFractionOfHeatAddedPerShot 0, fSlowDownFactor .1. | 0842838 R CHyperBeamGun |
| proven | Reach | Fire needs +1900 and +1902 set, +18a0 clear. The +18f8 line extends 4000 along aim. The shape spans ±80 across that reach. A linked hit path sends life +188 damage and heat with flags OR 0x10400. | 084523c and 08472d4 H Fire_l84523c |
| proven | Walls | A 0x401 overlap and nearest positive probe can start mesh following, with two 45-unit widths and a predecremented step budget starting at 100. Recoil can rewind HyperBeamRecoilTrack from past frame 3 to 1. | 0847740 H LinkHits_l847740, 0848390 H FollowMesh_l848390, 0848f74 H Walk_l848f74, 0846ec0 H Recoil_l846ec0 |
| unresolved | Omega or ending | Tutorial labels, CommanderX references and EnergyWave selections don't establish which displayed Blaster, Cannon or ending weapon uses H. Don't transfer its reach or times to the stream or rocket without the gun bindings. | 0a5377c CSPRTutoLogicAction_Update_la5377c, 08449ec CHyperBeamGun, 08458f8 H Stop_l8458f8, 0304c84 E Start_l304c84 |

## From a hit to a broken plate

| Mark | Step | Result | Where |
|---|---|---|---|
| proven | Order | A failed 0d7bea0(owner,1) returns 1. Otherwise apply shield heat where present **before** the base AI hit check. A nonzero base answer bypasses the phase and missile filters but still reaches the reaction tests below. | 05542c0 811 AnswerHit_l5542c0, 05012bc src/reflection_statics/statics_00, 086bf60 Z Heat_l86bf60 |
| proven | Per hit | Active shield, enabled unbroken entry, optional condition passing and matching hit ID required. Reset heat and cold clocks. Below the incoming maximum add maximum × fraction × factor, capped at that maximum. Named tunable and owner modifier can change factor. Stop with 12 at the first resulting heat < 1. | 086bf60 Z Heat_l86bf60 |
| proven | Cooling | Update an enabled entry passing its condition. Positive heat on an unbroken shield advances time. Below 1, once elapsed ≥ wait, subtract recovery × dt. Negative heat or maximum below 1 triggers clamping to [0, maximum]. | 086b378 Z Update_l86b378 |
| proven | Cold | After the main heat test, if the owner has a grab component with no live link and heat ≤ 0, zero heat, starting heat and maximum, add dt to cold time and notify +1e8. | 086b378 Z Update_l86b378, 086bf60 Z Heat_l86bf60, 113d83c L113 |
| default | Shield | Increment factor 1, wait .2 s, recovery .2 heat/s. Phase 2 protector life 1000 and recovery 200 life/s are separate fields. | 0869bd0 R CHeatableShieldComponent_CTunableHeatableShield, 056b2fc R CEmmyConfiguration |
| default | Head | Factor, wait, recovery in those units for Cave, Lab and Magma are 1, .2, .2. Forest .2 (.1 ground), .5, .15. Sanc .3 (.15 pursuit), .5, .15. | 04ef65c, 04f444c, 04f8674, 04f1ce0, 04fde6c R CCharClassEmmy{Cave,Lab,Magma,Forest,Sanc}AIComponent |
| proven | Heat ≥ 1 | Notify +e8 before asking +268 what to do. Answer 1 (also fallback) marks broken and notifies +68. Answer 2 subtracts recovery × dt. Answer 0 does neither. | 086b378 Z Update_l86b378, 0540430 811 Setup_l540430, 053e5c0 811 ConstructEmmyAI_l53e5c0, 0565d38 src/clones/clones_01 |
| proven | Head stagger | +e8 head handler needs protector ≠ 1, +29ef4 clear, no BumpedTrack and false 0979ef0. Movement kind 1 with a grab component and no link requests stagger 2, else set a pending flag. | 0565cf8 L056, 05519cc CEmmyAIComponent_OnMessage_A3_b64, 054efb0 811 Stagger_l54efb0, 0031894 J |
| default | Stagger request | fStaggerTimeHeadProtectorDestroyed .1 s. | 0537ce8 R CEmmyAIComponent_CTunableEmmyAIComponent, 05519cc CEmmyAIComponent_OnMessage_A3_b64 |
| proven | Arming the break | Stagger kind 2 sets +29ef4 (+294e0 plus +a14) on its blocked path and in its ordinary kind switch. Thus a listener can change the answer before the break decision in the same update. | 054efb0 811 Stagger_l54efb0, 086b378 Z Update_l86b378, 0551b18 811 fn_7100551b18 |
| proven | Break decision | For head, +29ef4 set with missing animation or no BumpedTrack gives 1. Otherwise a live grab clears the flag and gives 2, no link gives 0. The +68 head handler changes protector to 1 and calls +850 on change. | 0565eec and 0565ce0 L056, 0551b18 811 fn_7100551b18, 0551588 811 OnMessage_l551588 |
| proven | Hit filter | After zero base result, phase 1 selects 2. In phase 2 test mask 0xe (ice, ordinary or super missile). The head test below needs SPECIAL_ENERGY (0x80), `collision_head` and no owner action containing `grabemmysamusqte1win`. | 05542c0 811 AnswerHit_l5542c0, 0536550 CEmmyOverrideDeathPositionDef/fn_7100536550, 08a40c0 CBasicLifeComponent_DamageFlag_l8a40c0 |
| proven | No missile bit | With intact protector and passing head test reset +29ef8 and select 12. Otherwise use the nonzero shield answer or 2. | 05542c0 811 AnswerHit_l5542c0 |
| proven | Slowdown | That reset restarts the [impact speed factor](emmi.md#speeds). With protector 0 the timer advances by dt while ≤ the configured limit. The ordinary and Lab speed readers apply their factors strictly below it. | 05542c0 811 AnswerHit_l5542c0, 054d16c 811 Update_l54d16c, 054bf1c 811 Speed_l54bf1c, 04f7ca4 CEmmyLabAIComponent_Speed_l4f7ca4 |
| proven | Missile bit | Failed head test selects 2. Passing it with protector 0 selects 1. With protector 1 a live grab selects 6. Without that link CHARGE_BEAM (0x400) sets damage from fMaxLife, then the result is 0 with or without charge. Other protector values select 0. | 05542c0 811 AnswerHit_l5542c0, 08a40c0 CBasicLifeComponent_DamageFlag_l8a40c0 |
| proven | Damage write | Read maximum life from the owner's life component at +50. Multiply by 100, truncate to signed integer, divide by 100 in floating point and store at hit +f8. | 05542c0 811 AnswerHit_l5542c0, 08c1538 L08c, 115deac R CLifeComponent, 116132c src/clones/clones_06, data/class_members.csv |
| proven | Reaction | Skip retargeting in record state 2, with missing source object or on the door overlap test above. Require a source matching the manager's four-handle test or carrying CMissileMovement. Then request kind 1 for the current player. A live resulting record refreshes sighting fields and sets record +40 to 1 on change. | 05542c0 811 AnswerHit_l5542c0, 0df5c38 CGameManager, 0554660 src/reflection_statics/statics_00, 0ab9ae0 R CMissileMovement, 054782c 811 Emmy_ovb0193, 0546a30 811 Retarget_l546a30 |
| proven | Generic life | While timer +58 is positive or IgnoreDamageTrack plays, skip subtraction. Otherwise positive damage against positive life requests life minus damage via +168. With life locked or request +28, nonpositive life requests 1. Call +1b8 if life was positive and is now ≤ 0 after that check. | 116046c CLifeComponent_ApplyDamage_l16046c, 1160078 CLifeComponent_Life_ovb0000, 0d08f08 R CCharClassIgnoreDamageTrack, 115deac R CLifeComponent, 1161490 src/clones/clones_06 |
| unresolved | Actual kill | Result 0 doesn't establish dispatch to 116046c or a kill. Need life dispatch, weapon masks and shield definitions to resolve effective tunables, shot count and movement throughout heating. | 05542c0 811 AnswerHit_l5542c0, 116046c CLifeComponent_ApplyDamage_l16046c, 086bf60 Z Heat_l86bf60, 086b378 Z Update_l86b378 |

## After defeat

| Mark | Step | Result | Where |
|---|---|---|---|
| proven | Record | Mark scenario#owner and set the timer to .15 s. On expiry notify the registry. With a valid holder and target queue a grab using the penultimate entry for owner movement kinds 4 or 3, else the last. Set +2a369 on handoff. | 0554740 811 Defeated_l554740, 054cff8 811 GrabTimer_l54cff8, 113d940 G Grab_ovb0057 |
| proven | Count | Defeat cleanup returns early without +2a369. Otherwise release the linked Central Unit if present, call +830, increment GAME_PROGRESS.NumEmmisDefeated on the current board (read fallback 0, write needs writable section), then run the grant. | 0557ae4 811 Defeat_l557ae4, 0031894 J, 0ae39e0 ID |
| default | Reward | sInventoryItemOnKilled at +618 empty, so the grant needs configuration. | 051e104 R CCharClassEmmyAIComponent, 0558394 811 GrantItem_l558394 |
| proven | Grant | For a nonempty ID request the item. Ice Missile refills missiles. Power Bomb clears the report flag, requests maximum +2 and refill, then sets the flag. Menu and ability calls follow. The latter checks existing definitions and updates the map. | 0558394 811 GrantItem_l558394, 11437bc L114, 0ae39e0 ID, 0301860 E ActivateById_A2_b69 |
| proven | Zone | A different live E.M.M.I. reference vetoes release. Otherwise walk the door FX list (07b6ca0 has an empty body) and request Central Unit state 7. The registry test passes when each present Central Unit is in 7, including an empty list. | 0773c88 U Release_l773c88, 07b6ca0 L07b, 0ddb938 UnkUnit2547 |
| proven | Door FX | With cooldown clear, +120 ≤ 0 and the +70 test false, a missing registry or passing registry test selects a different timeline branch from failed test. | 07b5f58 CDoorEmmyFXComponent_SetState_l7b5f58 |
| unresolved | Persistence | Defeat, release and FX branch don't establish a disk write, which reward ships, actual door collision changes or music transitions. Need scenario calls, class data and save completion. | 0557ae4 811 Defeat_l557ae4, 0773c88 U Release_l773c88, 07b5f58 CDoorEmmyFXComponent_SetState_l7b5f58 |

## Check

[emmi_grace.cpp](emmi_grace.cpp) checks all 32,768 low-15-bit inputs and default early boundaries with T and lock clear.
Draw independence, shipped values and measured windows remain unknown. Run from this directory.

```sh
c++ -std=c++17 emmi_grace.cpp -o /tmp/emmi_grace && /tmp/emmi_grace
```
