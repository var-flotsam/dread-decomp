# Corpius

How Corpius fights in 2.1.0. The code calls it **Scorpius**. The marks (**proven**, **default**, **observed**,
**unresolved**) are defined in [`README.md`](README.md). Lengths are game units, times are seconds. Files without a
folder are in `src/game/CScorpiusAIComponent/`, and `CScorpiusAIComponent_` is left out of their names. An attack's
files are in `src/game/<its class>/`; "L68", "L69" and so on are `src/lifted/lifted_068.cpp`, `lifted_069.cpp`.

An action, collider or landmark named here is a string of the code (its static initialisers, L68 and L69) or hashes to
the number there (CRC-64, `StringCrc64`, `src/base/global/fn_7100001570.cpp`).

## In short

```
            preset STAGE_2's condition       preset STAGE_3's condition, or weak point broken
  STAGE 0 --------------------------> STAGE 1 --------------------------> STAGE 2 ---------> DEFEAT
  "STAGE_1"                          "STAGE_2"                           "STAGE_3"   no life left
  visible                            camouflaged                         visible; camouflaged again at a life limit,
  mask takes damage                  tail's weak point can be hit        until the mask regenerates
```

- Two parts take damage: the **mask** costs life, the **weak point** has a count of its own, only while camouflaged.
- Breaking the weak point ends stage 1. In stage 2 it sends the boss to regenerate; only the start of its tail defence,
  against Samus sliding through a tunnel, repairs it.
- **Three things are easily mixed up**, and only the first is a phase of the fight:

| Number | What it is | How it is known |
|---|---|---|
| +0x1140: 0, 1, 2 | **the fight's stage**, an index into the presets (`tPresets`) of the boss's data | proven: `fn_71010ffa3c` takes the preset by it, `src/game/UnkTU2702/UnkTU2702_AI_ovb0144.cpp`; the ids `STAGE_2`, `STAGE_3` go with "#CUT_SCORPIUS_STAGE_2" and "_3" in `fn_7100693150` |
| +0x14c30 and +0x14d08: 1, 2, 3 | **height of the head** and of the tail: low, medium, high | proven: `fn_71006966d0` leaves out 2 during `CCharClassScorpiusAvoidMediumHeadPositionTrack`, `PickHeadPosition_l6966d0.cpp`; +0x14d08 drives the animation value "tailheight", `UpdateTail_l695d78.cpp` |
| +0x14d88: 0, 1, 2... | **how often the tail defence has started** | proven: `fn_7100697ce0`, `fn_7100697ce0.cpp`, the only place that adds to it |

## Types

| Type | What it is | Source |
|---|---|---|
| `CScorpiusAIComponent` | the boss (0x14ec0 bytes); its base is `CBossAIComponent` | `Construct_l6911dc.cpp` |
| `CScorpiusAttack` | base of the eight attacks; its base is `CAttack` | `src/game/CScorpiusAttack/`, L68 |
| `CScorpiusSpikeBallPrickAttack` | spike ball prick, "the stab" below | `src/game/CScorpiusSpikeBallPrickAttack/`, L68 |
| `CScorpiusPoisonousSpitAttack` | the spit | `src/game/CScorpiusPoisonousSpitAttack/`, L68 |
| `CScorpiusDefensiveSpikeBallPrickAttack` | "the tail defence" below | `src/game/CScorpiusDefensiveSpikeBallPrickAttack/`, L68 |
| `CScorpiusTailSmashAttack` | the other defence | `src/game/CScorpiusTailSmashAttack/` |
| `CScorpiusPoisonousGasAttack` | the gas cloud | `src/game/CScorpiusPoisonousGasAttack/`, L68 |
| `CScorpiusMovingPoisonousGasAttack` | gas that moves; its base is the gas attack | `src/game/CScorpiusMovingPoisonousGasAttack/`, L68 |
| `CScorpiusWhiplashAttack`, `CScorpiusDraggedBallPrickAttack` | whiplash, dragged ball prick | L68 |
| `behaviortree::CScorpiusRegereratingMaskAction` | the regeneration (the game's spelling) | `src/game/behaviortree/CScorpiusRegereratingMaskAction/` |
| `CScorpiusPoisonousSpitMovementComponent` | the spit in flight; its base is `CProjectileMovement` | `src/game/CScorpiusPoisonousSpitMovementComponent/`, L69 |
| `CScorpiusFXComponent` | draws the gas | `src/game/CScorpiusFXComponent/` |
| `CCharClass...` of each but the action | its data and defaults ("Values") | `include/reflected/`, `src/reflection/` |

All **proven** by the reflection (`data/reflection_types.csv`). What an attack looks like isn't in the code.

## Stages

| What | Mark | Function, file |
|---|---|---|
| Each update checks the next preset, if present (see Values) | proven | `fn_7101103aa8`, `fn_71010ffa3c` |
| A positive threshold starts the stage at or below maximum HP minus that amount | proven | `fn_7100576a90` |
| Stage 1 also ends when the weak point's count is used up and the boss isn't in a grab | proven | `fn_7100696f04`, `OnDamage_l696f04.cpp` |
| The start stage is 0. `iInitialStage` 1 or 2 then enters that stage at once, whatever its condition, if the boss's data has a preset for it | proven | `fn_71010f813c`, `fn_71010fe740`; `fn_71006927ec`, `fn_71006927ec.cpp`; `fn_71010ffb30`, `src/game/UnkTU2702/UnkTU2702_AI_ovb0144.cpp` |
| Entering `STAGE_2` or `STAGE_3` hands the stage's cutscene to the game's manager. Only if it isn't taken, the code goes on at once: title, and camouflage on (`STAGE_2`) or off (`STAGE_3`) | proven | `fn_7100693150`, `fn_7100693150.cpp` |
| When `STAGE_2`'s cutscene is over, the camouflage goes on. When `STAGE_3`'s is over, it goes off, and what the row below has for stage 2 follows here too: both to the second pair of landmarks, `maskregen-tail`, the two surfaces breakable. Neither moves anyone to `LM_ScorpiusAfterCutscene` | proven | `fn_7100693a3c`, `TimelineEnded_l693a3c.cpp`; it acts on state 2, which the cutscene manager sends as it drops the cutscene: `fn_7101197ae0`, `src/game/UnkTU2730/UnkTU2730_Lists_ovb0188.cpp` |
| After the title both are moved to `LM_ScorpiusAfterCutscene` and `...Samus`; in stage 2 then to `LM_ScorpiusAfterDeactivateOCCutscene` and `...Samus`, with `maskregen-tail`, and `LE_ScorpiusMagnetLeft` and `Right` become breakable | proven | `fn_71006943c0`, `Cutscene_l6943c0.cpp` |

## Attacks

Which attack is asked for, and in what order, is the behavior tree's (`.bmtre`): **unresolved**. All of them first need
`CAttack`'s own check, a long list set by data (cooldown, target in reach and seen, distances, time since a counter and
more): **proven**, `fn_7100360b84`, `src/game/CAttack/CAttack_CanStartBase_l360b84.cpp`. "Reach" is `fn_7100686860`,
`CScorpiusAttack_IsTargetInReach_l686860.cpp`: the boss hasn't passed the front limit of its walk, the way it faces, and
the target is no farther beyond that limit than the attack's largest distance. The front limit is `fFrontMaxDistance`
short of the end of the path that the boss faces, the back limit `fBackMaxDistance` short of the other end, along x.
They are worked out anew each time they are asked for (**proven**: `fn_7100697834`, `fn_7100697834.cpp`). "On the
magnet" is Samus in movement state 13, the Spider Magnet's (`fn_71009e6434`, `src/lifted/lifted_09e.cpp`). "Caught"
(+0x14cf9) is set when she is on the magnet at any update after a gas's charge, near or far, until the component's
reset; "smash" is the flag +0x14cfa: the moving gas has got as far as its wall smash (**proven**: `fn_7100688810`, the
only place found that sets it). Nothing was found that clears it again: the component's reset (`fn_7100691f88`) clears
"caught" and leaves it.

| Attack | Also needs | What it does, how it ends | Mark | Function, file |
|---|---|---|---|---|
| Whiplash | reach; Samus not on the magnet, who isn't hit there either | the action only | proven | `fn_710068c8b0`, `fn_710068c900`, L68 |
| SpikeBallPrick | reach; on the magnet the action is `sMagnetAttackAnim`, and the distance to chase to is 750, not `fChaseCenterDistance` | the animation value "distance" follows Samus until the action's notification event. Then the first of the action's check events picks a count: with Samus farther than the last distance followed, 1, or in stage 2 0 or 1; else 1 or 2. Each later one takes 1 off, and the one after 0 sends the action to frame `fFrameToReleaseTail`, blend 0.06 | proven | `fn_710068b888`, `fn_710068b8c0`, `fn_710068bacc`, `fn_710068bc08`, `fn_710068bc58`, L68; `fn_710068bad4`, `CScorpiusSpikeBallPrickAttack_Update_ovb0125.cpp`; `fn_7100364734`, `src/lifted/lifted_036.cpp` |
| PoisonousSpit | Samus in front of the back limit by more than the least distance (less when the boss is near that limit) and half the larger side of her collision box | the tail goes high (3) at once and stays, the head only if it is due to move. One projectile, from the model's spit node, else from the boss's position, 45° up the way the boss faces ("The spit's throw") | proven | `fn_710068ae0c`, `CScorpiusPoisonousSpitAttack_Reach_ovb0114.cpp`; `fn_710067e048`, `src/game/CCharClassScorpiusAttack/CCharClassScorpiusAttack_Distance_ovb0125.cpp`; `fn_7100697680`, L69; `fn_710068af10`, `CScorpiusPoisonousSpitAttack_Spit_l68af10.cpp` |
| DefensiveSpikeBallPrick | `CCharClassScorpiusAllowDefensiveAttacksTrack`; Samus in a floor slide (movement state 3) in a `FLOOR_SLIDE_TUNNEL` or `FLOOR_SLIDE_TUNNEL_ALT` collider | repairs the weak point ("Damage") and offers a counter ("Counters") | proven | `fn_7100686f64`, L68; `fn_71010dbc18`, `src/lifted/lifted_10d.cpp` |
| TailSmash | the same track; Samus not straight ahead (cosine under 0.8); `CAttack`'s own check; and all three for longer than `fTimeRegenTailSlowMovement` + `fTimeRegenTailFastMovement` in all, while the weak point is broken and `CCharClassScorpiusRegeneratingMaskTrack` runs | the action; with Samus behind, that time starts again, as it does when the weak point breaks, after a stage's title and at the regeneration's end | proven | `fn_7100696088`, `Defend_l696088.cpp`; `fn_710069554c`; `fn_710068c284`, `CScorpiusTailSmashAttack_b38.cpp`; `fn_7100697ce0` |
| PoisonousGas | not camouflaged, unless a gas has finished its charge before; Samus not caught, unless camouflaged and no smash; not twice in a row | At `fShockWaveLength` or nearer to the end of its path, the boss doesn't charge. Else it charges until it is, for at least `fMinChargingTime`, then `sAfterChargeAttackAnim`. From the event that lets the gas out ("Telegraphs") the picture grows by `fShockWaveLength` in each `fShockWaveTimeGrowing`, up to its fifty effects, 100 apart, though the hit stops growing. `fAttackTime` after the event, `attack_poisonousgas-end`, but not for the moving gas | proven | `fn_7100689b28`, `fn_7100689d84`, L68; `fn_7100689f80`, `CScorpiusPoisonousGasAttack_Update_l689f80.cpp`; `fn_710080f3c4`, `src/game/CScorpiusFXComponent/CScorpiusFXComponent_PlaceLine_l80f3c4.cpp` |
| MovingPoisonousGas | Samus caught; not camouflaged, or smash; neither gas attack was the last one | 0: until the end of the path it faces is `fShockWaveLength` (the plain gas's) or nearer; then the attack's own action. 1: until its clock is at `fTimeToMove`; then `attack_movingpoisonousgas-init`. 2: the gas is moved along on each update, until that end is `fDistanceToStopMoving` or nearer; then `attack_poisonousgas-loop`, and the clock is 0. 3: for `fTimeToSmash`; then `attack_spikeballprickwall`. 4: "smash" is set. The clock starts with the attack, and again when the plain gas's charge is over. A hit in the last step, during `CCharClassScorpiusAllowAttackSuccessTrack`, leads to `attack_spikeballprickwallsuccess` | proven | `fn_7100688420`, `CScorpiusMovingPoisonousGasAttack_Check_b69a4.cpp`; `fn_7100688810`, `fn_7100688810.cpp`; `fn_7100688c18`, `CScorpiusMovingPoisonousGasAttack_PathEndDistanceSq_l688c18.cpp`; `fn_7100688504`, `CScorpiusMovingPoisonousGasAttack_b38.cpp` |
| DraggedBallPrick | reach; Samus not on the magnet | the action only | proven | `fn_7100687dc0`, L68 |

**Order in stage 2** (**proven**: `fn_7100696258`, `Prioritize_l696258.cpp`): the base's order, but if the base lists
it, gas goes first once one attack has started. After a gas has finished its charge, it goes first only when exactly
three have started, gas included, with Samus not caught; with her caught, the moving gas goes first from three on, while
not camouflaged and before a smash. Neither directly after the plain gas, nor the moving gas after itself. The two
defences aren't counted (`fn_7100697ce0`), and the count goes back to 0 at `STAGE_3`'s cutscene (`fn_7100698608`, L69).

### The spit's throw

The throw doesn't choose a speed: it chooses the **gravity** (**proven**: `fn_710068af10`). The spit leaves at
`fSpeed` of its own movement data, 45° up, and gets the gravity that bends this path through the aim:

```
gravity = fSpeed² × (|dx| − dy) / dx²,   but at least 100 and at most 7500
```

- **dx, dy** go from where it starts to the aim: Samus's position, or, off the magnet, a point lower by the value at
  +0x60 of her component at +0x228 (`fn_7100d7b7a8`, `src/lifted/lifted_0d7.cpp`).
- **At the two limits** the path no longer goes through the aim. An aim at 45° or more above the start always gives
  100.
- **That it is gravity:** +0x108 is what `fn_7100ac4184` (`src/lifted/lifted_0ac.cpp`) gives as gravity, with
  `fGravity` only when it is negative, and `fn_7100ac41e0` (`src/game/CProjectileMovement/fn_7100ac41e0.cpp`) takes it
  from the upward velocity. The speed in `fn_7100ac64cc` (`CProjectileMovement_Velocity.cpp` beside it) is `fSpeed`
  (`fn_7100ac3970`) times +0x7c, which starts at 1 (`fn_7100ac3184`). All **proven**.
- `fSpeed` is 0 by **default**; the spit's own is in the data (**unresolved**).

### Height of head and tail

The next height follows from the last three, by the table in "Check" (**proven**: `fn_71006966d0`). When the tail
defence starts, the head is set to medium at once (**proven**: `fn_7100697ce0`).

| What | Mark | Function, file |
|---|---|---|
| The head moves when the mask has taken `fDamageToChangeHeadPos` since the last move, or is at medium while the action avoids it; never during another move | proven | `fn_7100696570`, `IsHeadSettled_l696570.cpp`; `fn_7100695900`, `UpdateHead_l695900.cpp` |
| The tail moves every `fTailMinTimeToChange` to `fTailMaxTimeToChange` seconds (the time stands still in a cutscene), but not before it has arrived; for the spit at once | proven | `fn_7100695d78`, `UpdateTail_l695d78.cpp`; `fn_7100697680`, L69 |

## Telegraphs and hitboxes

| What | Turned on, off or sized by | Mark | Function, file |
|---|---|---|---|
| the boss's own parts in an attack | nothing in Corpius's own classes; a general event such as `CCharClassEnableCollidersEvent` would do it, from the action's file | unresolved | none found in the units of "Types" |
| weak point | its collision mask is set to `HITTABLE_ENEMY` and `DAMAGE` by each stage's cutscene, and after a title on every update until the component's reset | proven | `fn_710069859c`, `fn_7100698608`, L69; `fn_710069554c`, `Update_l69554c.cpp`; names: `src/game/UnkTU2507/UnkTU2507_ReadShapeKinds_ld4bc00.cpp`; that slot 0x60 sets the mask: `fn_7100d45fd8`, `src/game/logic/collision/CCollisionImporter/CCollisionImporter_ReadCollider_ld45fd8.cpp` |
| the gas's hit | a shock wave of `fShockWaveLength` + 84, started by the action's `CCharClassAIAttackNotificationEvent`, over `fShockWaveTimeGrowing`, kept for `fShockWaveTimeAtMaxRadius`; removed when the attack ends. Neither it nor the picture starts if the model lacks its attachment point | proven | `fn_710068a200`, `CScorpiusPoisonousGasAttack_Start_l68a200.cpp`; `fn_7100689ea8`, L68; the event `fn_7100cacfdc`, `src/lifted/lifted_0ca.cpp` |
| the spit's hit | its collision goes off when it hits; a shock wave of `fExplosionRadius` over `fTimeToReachExplosionRadius`, kept for `fTimeToMaintainExplosionRadius` | proven | `fn_71006993e0`, `CScorpiusPoisonousSpitMovementComponent_Burst_l6993e0.cpp` |
| the stab stops following; the stab counts | `CCharClassAIAttackNotificationEvent`; `CCharClassAIAttackCheckFinishedEvent` | proven | `fn_71011343f0`; `fn_7101134408`, `src/lifted/lifted_113.cpp` |

**When** any of these fires is **unresolved**: data. The only warning found in the code is the gas's charge, if it
charges.

## Counters

| What | Mark | Function, file |
|---|---|---|
| The tail defence's window is `CCharClassOverrideSamusMeleeActionTrack`: while it runs, Samus's melee is the track's `sMeleeAction` | proven | `fn_7100687170`, `CScorpiusDefensiveSpikeBallPrickAttack_Update_ovb0116.cpp` |
| When an action with `attack_synchrofaildefensivespikeballprick` in its name starts on another track, that attack starts it on the track `Tail` too | proven | `fn_7100687278`, `CScorpiusDefensiveSpikeBallPrickAttack_Event_l687278.cpp` |
| Every other window is the general one, of the actions and `CMeleeComponent` | unresolved: data | none in Corpius's classes |
| The boss lets a grab start only while Samus's melee component has a target | proven | `fn_71003ad418`, `src/lifted/lifted_03a.cpp`; `fn_710113d25c`, `src/game/CGrabComponent/CGrabComponent_Grab_ovb0057.cpp` |
| When a grab starts, Samus's shots are aimed at the collider `Mask001` and the count of damage in the grab is 0 | proven | `fn_7100696c54`, `Range_ovb0093.cpp`; called by `fn_710113c304`, `src/game/CGrabComponent/CGrabComponent_Start_l13c304.cpp` |
| When it ends, unless the boss is dead: `relax`, and it keeps facing the same way | proven | `fn_7100696d68`, `Range_ovb0093.cpp`; `fn_710113b8cc`, `CGrabComponent_End_l13b8cc.cpp` beside it |

For tail defence, select the unprefixed `attack_defensivespikeballprick` in the boss's 2.1.0 `scorpius.bmsas`.
Read `sMeleeAction` on each `CCharClassOverrideSamusMeleeActionTrack`. Multiply both stored bounds by 0.1
(`fn_710006afd4`, `src/base/global/timeline/CTrack/CTrack_ReadFields_l06afd4.cpp`). The action query uses
animation frames (`fn_7100c979a8`, `src/lifted/lifted_0c9.cpp`). Neither endpoint is the action's final frame,
so the end is excluded (`fn_710006bb80`, `src/game/nn/time/time_Timeline_ovb0044.cpp`).

- *Observed (data)*, `meleefloorslideearlyfail` on animation frames [0, 7).
- *Observed (data)*, `meleefloorslidescorpius` on animation frames [7, 14).

These intervals select Samus's melee action during the attack. A separate check,
`fn_71009299bc` (`src/game/CMeleeComponent/CMeleeComponent_CanMelee_l9299bc.cpp`), reads
`CCharClassIgnoreMeleeTrack` to decide whether melee may start. The grab check `fn_710113d25c` does not read it.

**A hit by the boss** is something else: when an attack hits Samus during `CCharClassScorpiusAllowAttackSuccessTrack`,
it goes on with its success action: `attack_dragspikeball_success` (`fn_7100687e1c`, L68), or for the stab
`attack_spikeballprick_oc_success`, if she isn't on the magnet and is more than 150 outside the path (`fn_710068b9a0`,
`CScorpiusSpikeBallPrickAttack_Update_ovb0125.cpp`). **Proven**; the call is in `fn_7101134f04`,
`src/game/CAIAttackComponent/CAIAttackComponent_HandleHit_l134f04.cpp`.

## Damage

All **proven**, in `fn_7100696f04`, `OnDamage_l696f04.cpp`, in this order:

| Hit on | What counts |
|---|---|
| anything, in a grab | the damage is first multiplied by the weapon's factor in `oGrabDamageSourceFactor` |
| nothing, or the boss has no collision or animation component | refused |
| `mask` | only missiles (plain, super, ice), bombs, line bombs and charged beams; anything else, power bombs among them, is refused. It is added to the count for the head's move, and in stage 2 to the count in a grab (+0x14cc8; also when the boss has no grab component), or outside one to the count since the camouflage (+0x14cc4), which may turn it on again. Then the boss loses life by the base's rules (`fn_71003adaf8`) |
| any other part, in stage 0 or without camouflage | refused |
| `weakpoint` | taken off its count (+0x14cbc), not off the boss's life. Its glow goes from orange to red by the cube of what is left |
| another part, 140 or nearer to the weak point's middle | as `weakpoint` |
| another part, farther | damage times `fDamageMultiplayerInPhase2`, and refused |

- **The count** starts at `fLifeScorpiusTail` (**proven** by `fn_71006927ec`) and is set to
  `fLifeScorpiusTailPhase3` when the tail defence starts (**proven**: `fn_7100697ce0`).
- **At 0 or less**, outside a grab, the weak point is broken (+0x14cc0, `fn_7100696b48`, `Timeline_b59.cpp`), and stage
  1 becomes stage 2. It stays broken until the tail defence starts (**proven**: `fn_7100697ce0`).
- **To Samus:** gas does `fDamageScorpiusPoisonousGas` (`fn_710068a200`), the spit `fPoisonDamage` by touch and
  `fPoisonDamagePerSecond` by its burst (`fn_71006993e0`): **proven**. Which value the others use: **unresolved**, data.

## Camouflage and mask

`fn_71006935a4` (`Finish_l6935a4.cpp`) turns the camouflage on and `fn_7100692c8c` (`LeaveStage_l692c8c.cpp`) off;
neither enters or leaves a stage. **Proven** by the tunable that forces them, `iForceOpticCamouflageDisabledMode`, whose
type is `EForceOpticCamouflageMode`: every frame, `fn_710069554c` calls the first for `ForceEnabled` (1), the second for
`ForceDisabled` (2), and follows the flag +0x14c28 for `Default` (0).

| The camouflage | When | Mark | Function, file |
|---|---|---|---|
| on | entering `STAGE_2`: at once with no cutscene, else when it is over | proven | `fn_7100693150`; `fn_7100693a3c` |
| on again | in stage 2, when an attack other than the two defences starts, or the mask is hit outside a grab, if the limit below is met. For a hit also: it doesn't come with the flag +0x28, any Corpius attack running has `CCharClassAttackCanBeAbortedTrack` (the moving gas must also be farther than `fDistanceToStopMoving` + 400 from its end), and the moving gas isn't running, or smash | proven | `fn_7100697ce0`; `fn_7100696f04`; `fn_71006869e8`, `src/clones/clones_02.cpp`; `fn_7100688d1c`, L68 |
| off | at the start; entering `STAGE_3`, at once with no cutscene, else when it is over; when `maskbreak_turn` ends on the track `Tail` during `CCharClassScorpiusRegeneratingMaskTrack`, but only if `maskregen-tail_taillayer` could then be started on that track | proven | `fn_71006927ec`; `fn_7100693150`; `fn_7100693a3c`; `fn_710068d050`, `CScorpiusRegereratingMaskAction_Event_l68d050.cpp` |

**The limit** is on the boss's life left (`fCurrentLife`), by how often the tail defence has started (**proven**, in
both functions). After 1: 1900 or less, or 750 or less if the last grab did more than 250 damage. After 2: only with 400
or more damage to the mask since the camouflage ended, 750 or less, or 300 to 650 after such a grab. Otherwise never.

**The mask regenerates** in stage 2, after the weak point was broken. If the body is playing `maskregen-tail`, as after
`STAGE_3`'s title, the action begins with step 1 (**proven**: `fn_710068ce30`,
`CScorpiusRegereratingMaskAction_Start_A3_b73.cpp`):

| Step | Mark | Function, file |
|---|---|---|
| It begins when Samus is ahead (more than 0.5 along the way it faces), on the ground or on the magnet, and the boss isn't turning, in a grab, or in (or just failed) an attack without `CCharClassAttackCanBeAbortedTrack`, as above: `maskbroken_walk_init`, the kept back and front limits (+0x14cf0) change places, and the way it faces is stored | proven | `fn_710069554c`, `Update_l69554c.cpp`; `fn_7100695f64`, `Timeline_b59.cpp`; `fn_710069792c`, L69 |
| 0: at `fStartRegenerationWallDistance` or less from the end of its path: `maskbreak_turn`, and it turns to face the other way | proven | `fn_710068d3b8`, `CScorpiusRegereratingMaskAction_Update_l68d3b8.cpp` |
| Whenever an action other than `relax` ends during the regenerating track, and the action's field +0x14 is 0: `maskregen-loop`. The field comes from the action's file. What 0 stands for is unresolved: the code shows only that an action with 1 there doesn't end by its time | proven | `fn_710068d050`; `fn_7100b89854`, `src/game/CAction/CAction_Read_lb89854.cpp`; `fn_7100c95f74`, `src/game/CActionInstance/CActionInstance_SetTime_lc95f74.cpp` |
| 1: after `fTimeRegenTailSlowMovement` it goes on once an attack is running or has failed, or the regenerating track is there | proven | `fn_710068d3b8` |
| 2: after `fTimeRegenTailFastMovement` + 0.5, with no attack running or failed: Samus behind, `maskbreak_init` and step 1 again (over both times the tail speeds up from 1 to `fRegenTailMaxAnimSpeed`, by the curve `sRegenTailAnimSpeedFunc`); else `relax`, step 3 (which any `relax` that starts leads to: `fn_710068d050`). The update always gives 2, never an end | proven | `fn_710068d3b8` |

## Defeat and ability

All **proven**: `fn_7100694ea8`, `fn_7100694ea8.cpp`, and in 1 to 4 the base `fn_71003aea40`,
`src/game/CBossAIComponent/CBossAIComponent_Defeat_l3aea40.cpp`.

1. The log message "#MLOG_DEFEAT_BOSS_SCORPIUS", the base's death and the count of defeated bosses. For a fake boss, a
   flag of the data, the setup `<name>_Fake_Boss_Defeated` is asked for instead of 2 to 4.
2. The team manager is told (unless `bManuallyRemoveFromTeamManager`), and the music, if a flag of the boss is set.
   Samus loses input (`bRemovePlayerInputOnDeath`), can't be hurt (`bSetPlayerInvulnerableWithReactionOnDeath`), and
   gets the defeat's record in her inventory, if the boss is of a kind that has one.
3. **The ability**, if `bGiveInventoryItemOnDead`: `sInventoryItemOnKilled` goes to the inventory, to the abilities and
   to the menu (`fn_71003afca0`, `src/game/CBossAIComponent/fn_71003afca0.cpp`).
4. The setup `<name>_Boss_Defeated` is asked for.
5. If the blackboard has no mark for `STAGE_3`'s cutscene, it gets one (`fn_710119780c`) and the listener is dropped.
   The death's cutscene is handed to the manager; if it isn't taken, the title "#CUT_SCORPIUS_DEAD" is shown and
   `fn_7100694dc0` (L69) finishes.

**The Phantom Cloak** is given by step 3, a function all bosses share, not by Corpius's code. That the item is
`ITEM_OPTIC_CAMOUFLAGE` is **unresolved**: `sInventoryItemOnKilled` is empty by default and set by data. `fn_7100558394`
(`src/game/UnkTU811/UnkTU811_GrantItem_l558394.cpp`) isn't on this way: only `fn_7100557ae4`, the E.M.M.I.'s defeat,
calls it.

## Values

The **defaults** come from `src/reflection/`. To check an *observed (data)* value, open the tunables file
(`.btunda`) from your own copy of 2.1.0. Under `Life` for the life component or `Scorpius` for AI and gas,
find the tunable class in the first column and read the named field.

The actor's `sLife` names the field that `fn_71008bbc24` looks up in `CCharClassLifeComponent`. This lookup
applies no difficulty adjustment to `fLifeScorpius`. In the 2.1.0 boss actor definition
(`scorpius.bmsad` in the Artaria boss package, excluding the cutscene actor), read LIFE → `sLife`.
The binding is `fLifeScorpius` (*observed (data)*). This selects the initial HP setting below.
Damage to the player scales separately (`fn_7101166c6c`, `CPlayerLifeComponent`). Effective HP, weapon damage
and gameplay timings were not measured.

In the same actor definition, read the AI component's own `tPresets` by `sId`, outside the individual attacks.
The update (`fn_7101103aa8`, `src/game/UnkTU2702/UnkTU2702_Update_l103aa8.cpp`) checks the next preset.
In `src/game/CEnemyPreset/`, `CEnemyPreset_Ctor_A3_b66.cpp` sets `fLife` to −1 by default. For a negative value,
`fn_7100576ae8.cpp` looks up the named tunable if given, otherwise returns the value unchanged.
`fn_7100576a90` (`src/lifted/lifted_057.cpp`) requires a value above zero. If omitted fields keep their defaults,
neither ID-only preset can trigger a stage by life.

- `STAGE_1` has only its ID (*observed (data)*, 2.1.0).
- `STAGE_2` omits `fLife`. Its `sLifeTunableVar` names `fLifeScorpiusStage1` (*observed (data)*, 2.1.0).
  Follow `sLifeTunable` to the life tunables below. This stage starts at **2600 HP or less**, derived from
  the two observed settings (3800 − 1200), without a gameplay measurement.
- `STAGE_3` has only its ID (*observed (data)*, 2.1.0). With the default retained, the weak-point count
  is the only trigger found for this stage (see Stages).

| From | Field, default and any observation |
|---|---|
| `CTunableCharClassLifeComponent` | `fLifeScorpius` default 4000 HP, *observed (data)* 3800 HP in 2.1.0 |
| `CTunableCharClassLifeComponent` | `fLifeScorpiusTailPhase3` defaults to 400 damage points. The reset value *observed (data)* in 2.1.0 is 600 damage points. `fn_7100697ce0` resets the weak-point counter when tail defence starts. At startup `fn_71006927ec` reads the separate `fLifeScorpiusTail` field (default 600 damage points). |
| `CTunableCharClassLifeComponent` | `fLifeScorpiusStage1` damage points, default 1000, *observed (data)* 1200 (2.1.0) |
| `CTunableCharClassLifeComponent` | `fLifeScorpiusSpit` 100, `fLifeScorpiusTail` 600 |
| `CCharClassAttackComponent::CTunableCharClassAttackComponent`, `fDamageScorpius...` | `DefensiveSpikeBallPrick`, `DragSpikeBall`, `PoisonousGas`, `PoisonousSpit`, `TailSmash`, `Whiplash` 50, `SpikeBallPrick` 100 |
| `CTunableCharClassScorpiusAIComponent` | `fStartRegenerationWallDistance` defaults to 850 game units. The threshold *observed (data)* in 2.1.0 is 550 game units. `fn_710068d3b8` checks whether the distance to the end of the path is at or below it before the regeneration turn. |
| `CTunableCharClassScorpiusAIComponent` | `fDamageToChangeHeadPos` defaults to 200 damage points. The threshold *observed (data)* in 2.1.0 is 75 damage points. Once the weapon check passes, `fn_7100696f04` adds mask damage to the count. The base class can still refuse the hit afterwards. `fn_7100696570` checks the count as one condition for moving the head. |
| `CTunableCharClassScorpiusAIComponent` | `fDamageMultiplayerInPhase2` defaults to 0.5×. The multiplier *observed (data)* in 2.1.0 is also 0.5×. In any stage after stage 0 while Corpius is camouflaged, `fn_7100696f04` scales the damage request if the hit is on neither the mask nor the weak point and is more than 140 game units from the weak point's centre. It then refuses the hit. The multiplier alone does not establish HP loss. |
| `CTunableCharClassScorpiusAIComponent` | `iInitialStage` 0, `fFrontMaxDistance` and `fBackMaxDistance` 1000, `iForceOpticCamouflageDisabledMode` 0 |
| the same; no reader found | `fMaskLife` 1000, `fHeadPosInterpolationSpeed` 2, `fHeadPosChangeMinTime` 1.5, `fHeadPosChangeMaxTime` 3, `fRegenerationTime` 6, `fChaseMinDistance` 1200, `fChaseMaxDistance` 1400, `fTailDamageToActivateCamouflage` 300 |
| `CCharClassScorpiusAIComponent` | `fTailMinTimeToChange` 3, `fTailMaxTimeToChange` 5, `fTailHeightInterpolationSpeed` 0.5, `fRegenTailMaxAnimSpeed` 5, `fTimeRegenTailSlowMovement` 1.7, `fTimeRegenTailFastMovement` 0.8, `fHeadMinSpeed` 0.8, `fHeadMaxSpeed` 1.2, each factor of `oGrabDamageSourceFactor` 1 |
| largest distance (`fMaxAttackDistance`) | Whiplash and spit 1200, TailSmash 1050, SpikeBallPrick, DraggedBallPrick and gas 500, tail defence 300; the least is -1, none. The moving gas has neither |
| `CTunableCharClassScorpiusPoisonousGasAttack` | `fAttackTime` defaults to 5.0 s. The timer threshold *observed (data)* in 2.1.0 is 4.0 s. `fn_7100689f80` checks it when ending ordinary gas. The full attack and hazard durations remain unmeasured. |
| gas; moving gas | `fMinChargingTime` 1, `fShockWaveLength` 900, `fShockWaveTimeGrowing` 0.5, `fShockWaveTimeAtMaxRadius` 6; `fTimeToMove` 5, `fDistanceToStopMoving` 300, `fTimeToSmash` 1 |
| spit; stab; TailSmash | `fExplosionRadius` 150, `fTimeToReachExplosionRadius` and `fTimeToMaintainExplosionRadius` 0.1, `fTimeToDisapear` 0.4, `fPoisonDamage` 20, `fPoisonDamagePerSecond` 5; `fFrameToReleaseTail` 136; nothing that reads `fTimeToDisableAttackAfterMeleeSuccess` 50 or `fMinTimeToAttack` 2.5 was found |

## Unresolved

- How long the grab's counter window lasts. Neither `grabdossamusscorpius` action’s
  track list gives it (left and right, 2.1.0 boss and Samus `.bmsas` files).
- Which attack is chosen, which item is given, which other tunables are replaced, when a
  hitbox, counter window or warning starts and how long it lasts: in the data files.
- `CCharClassScorpiusSpikeBallPrickFailEvent` starts a clock (+0x14cfc, `fn_7100bcf29c`, `src/lifted/lifted_0bc.cpp`),
  and the damage in all grabs is counted at +0x14ccc; nothing that reads either was found.

## Check

[`corpius_heights.cpp`](corpius_heights.cpp) runs the matched code of "next height" on a PC, without game files, and
fails when this table is wrong (heights newest first; "avoids" is the track that leaves out medium):

| Last three heights | Next | While it avoids medium |
|---|---|---|
| none, or only high | low or medium | low |
| only low; only medium | medium or high; low or high | high; low or high |
| low and medium; medium and high | high; low | the same |
| low and high | medium | low |
| all three | one of the two that aren't the newest | the same without medium |

From the repository's root:

```
clang++ -std=c++17 -w -Iinclude -o /tmp/heights docs/systems/corpius_heights.cpp \
  src/game/CScorpiusAIComponent/CScorpiusAIComponent_PickHeadPosition_l6966d0.cpp && /tmp/heights
```

Whether Corpius's own sources still match is the last column (`O`, or `m` with a `proved` row in `data/equivalence.csv`)
of `grep -E "^0x71006(8[6-9a-d]|9[0-9])" data/functions/main_06.csv`.
