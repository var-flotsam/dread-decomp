# Progression

Flags, inventory, checkpoints and files in 2.1.0. See the [marks](README.md). Amounts are counts unless stated.
Function references omit the leading `710` of the address. File names under `src/game/` omit `.cpp` and, for
component files, the repeated class prefix. L107 means `src/lifted/lifted_107.cpp`, likewise for other numbers.
M is `CGameManager.cpp`, 2553 means `UnkTU2553/UnkTU2553_`, Lua162 means `UnkTU2666/UnkTU2666_lua_ovb0162.cpp`.
Names below use two **proven** lists, D (`0ae39e0`, `src/game_s7/fn_7100ae39e0.cpp`, property names and types)
and IDs (`0031894`, `src/tables/strid_table_7100031894.cpp`, section names). Offsets are hexadecimal.

## In short

- A section groups typed values under one key. Several actors can use one scenario section.
- Giving Samus an item, remembering the pickup and counting it for the area are separate steps.
- A checkpoint can survive a retry in memory. To carry it into another session, follow the file operation to completion.

See [scenario loading](rooms.md#loading-a-scenario), [doors and paths](navmesh.md#what-changes-the-mesh-while-playing),
[spawn memory](spawning.md#death-leaving-and-saving) and [Corpius's reward](corpius.md#defeat-and-ability).

## Blackboard

Here and below C is current (+968), K checkpoint (+ab0), S savedata (+bf8), N snapshot (+d40) and P profile (+820)
on the manager. See the copy and request paths below. A definition and a value in C are separate.
Pick abbreviates CPickableItemComponent.

| Mark | Operation | Result | Function and file |
| --- | --- | --- | --- |
| proven | Find | The section ID indexes parallel IDs and section pointers. Missing section returns null. Inside a section another key selects a typed value. | 1047270 CBlackboard, 0332c80 fn_7100332c80 |
| proven | Ensure | Reuse the section or allocate one with a board back pointer and pass the key and section to board slot +28. The game insertion routine also indexes property names by section. | 10472e0 CBlackboard, 0aeba74 CGameBlackboard_AddSection_laeba74, 0aeb78c CGameBlackboard_AddName_laeb78c |
| proven | Qualify a property | Join nonempty prefix, nonempty definition group and final name with `:` (group and name via +20 and +28). With an actor prefix the key belongs to that actor. The outer section, often the scenario, is a separate argument. | 0ae9a10 fn_7100ae9a10, include/game/UnkGameBlackboard.h |
| proven | Indexed property | Some owners build that qualified name as text, then look up a subkey. A fresh entry appends `[key]` for a nonempty suffix. | 0ae9d7c CGameBlackboard, 03327a4 fn_71003327a4, 03328ac L033, 0ae9bb0 src/game_aca57c/fn_7100ea56f0 |
| proven | Definition lookup | Strip from the last `[` after position zero. Of three colon-separated tokens take the last two as group and name, of two use both, of one use the name. If the group is missing try ungrouped. | 0ae09a4 UnkTU1645_FindProperty_lae09a4 |
| unresolved | Group binding | Pick registers `PICKABLE` and a getter returns that ID. The getter and initializer leave its binding to +20 open. Use the qualified ID produced by the component. | 09d4ba0 Pick TUInit_l9d4ba0, 09d3ad0 src/reflection_statics/statics_01 |
| proven | Change a value | An equal existing value can return early. A store marks the section and an attached group if present and calls listener +38. | 0332c80 fn_7100332c80 |
| proven | RegisterLUAProp | Takes name and type name. Looks up the type by hash and requests a definition. A duplicate name fails insertion. On success it returns the qualified name with empty prefix. | 1074560 lua_bind_PropertyId_l074560, 0ae11b4 UnkTU1645_AddProperty_lae11b4 |
| proven | ExistsProps, ExistsProp | Test C for a section or a section and property. DeleteSection distinguishes `current`, `checkpoint`, `savedata`. | 1074840, 1074910, 10750e0 lua_bind_blackboard_ovb0073 |
| proven | GetProp | Reads C by section and key. Missing or unsupported returns no Lua results. Tags `b f i s` cover bool, float, signed integer and string. Native code also stores records such as the start transform below. | 1074a80 lua_bind_GetProperty_l074a80 |
| proven | SetProp | Pass section, key, tag and value. An existing key accepts a matching tag or a detected `n`. Otherwise the write is silently skipped. An absent key accepts any of the four supported tags. The setter ensures the section before checking C's +e8 veto and returns zero Lua results. | 1074d80 lua_bind_SetProperty_l074d80, 10475d0 CBlackboard_Sections_ovb0026 |
| proven | WriteSaveGameVersion | Requests C GAME `Version` (s32) from constant 710164b8b4 if the section is obtained and writing is allowed. | 10741d0 L107, D, IDs |

## What each object remembers

Selected writes and reads. Unless specified, use the current scenario section in C. B means a board passed by
the caller. Writes here are requests, subject to obtaining the section and the board allowing changes.
**Proven** for missing bool keys, 006d11c (`src/clones/clones_00.cpp`, `include/base/UnkCloneHelpers.h`)
returns false before touching the output. That can leave a previous value in place.

Door names below come from 08da6c0 (`src/game_s7/fn_71008da6c0.cpp`), usable names from 0aa4800
(CUsableComponent_TUInit_laa4800). Door load means 08d1e1c (UnkTU1376_LoadState_l8d1e1c). The scenario
key follows the ID remapping table, falling back to the input ID (11a2fbc CScenario, 0dfbda4 M). Map reads here
use C with the mapped scenario. See [A pickup](#a-pickup) for Give, Restore and Record.

| Mark | Object | Property and type | Write | Read and miss | Function and file |
| --- | --- | --- | --- | --- | --- |
| proven | CDoorLifeComponent | `Opened` bool | Door notification writes true after the optional `CurrentScenario.OnDoorOpened` call. | Door load from B needs a successful true read to restore masked flags. Missing skips this branch. | 08cdf84 UnkTU1376_Door_ovb0251, Door load |
| proven | CDoorLifeComponent | `Disabled`, `StayOpened` bool | Store inverse of enable. On enable update existing StayOpened to (+418 set and state +128 clear). The stay setter requires a target. Actor +1b4 with lock +11c and either +418 clear or lock +128 set skips its write. | Map door pass starts both false, can override open later. | 08d30e4 CDoorLifeComponent_b49, 08d1944 UnkTU1376_SetStayOpened_l8d1944, 0ea1d78 UnkTU2566_DrawDoors_lea1d78 |
| proven | CDoorLifeComponent | `ChangeWhenVisible` bool, `NextState` SState | For example, the true branch of the thermal link routine writes false and 2 for resolved doors. | Door load from B starts false and 0x7fffffff. With definition +12d and sentinel, write current state ID or sentinel back to B. | 0a928ec UnkTU1601_Freeze_ovb0279, 08db4e4 CDoorShieldLifeComponent_Store_A4_b76, Door load |
| proven | CDoorLifeComponent | `ControlledByUsable`, `FrozenDuringCooldown` bool | The control setter writes its argument. Door load with +41e writes the second true in B. | Door load starts the first false in B. The conditional map read starts the second false before further tests. | 08d8890 CDoorLifeComponent_b48, Door load, 0ea1d78 above |
| unresolved | CDoorLifeComponent | `IsWet` bool | The registration is explicit. | Searches for 71727311b0 and `IsWet` leave the writer, reader and miss open. | 08da6c0 above |
| proven | CDoorShieldLifeComponent | `Dead` bool | Past dead and component vetoes, after accepted hit application, write true if state 2 or life ≤ 0. | Item life reader on B returns before debris changes unless found true. Map case 5 starts false. | 08de8f4 Shield_ovb0001, 08de9d4 b48, 08e2ac0 CItemLifeComponent, 08e0adc fn_71008e0adc, 0e9e164 UnkTU2566_DrawMarkers_le9e164 |
| unresolved | Shield restore | `Dead` | See preceding row. | 08de8f0 forwards to the reader. The hit path and forwarder leave the shield load slot open. | 08de8f0 L08d, 08de8f4 above |
| proven | CBreakableTileGroupComponent | `TileStates` string, `FakeHusks` bool | On a member change encode 0 and 1 literally, state 2 as 2 if 0c9e290 ≤ 0 else 1. During load write the group's bool into B even on a string miss. | On a string hit apply digits by index to existing tiles. Missing skips replay. The map tile builder reads the bool into its cell, left unchanged on miss. | 07618d0 fn_71007618d0, 0759db8 OnTileChanged_l759db8, 0c9e290 L0c9, 0759b34 ReadStates_l759b34, 0e9748c UnkTU2566_BuildTiles_le9748c |
| proven | CPickableItemComponent | `PickedUp`, `Unveiled` bool | Give calls Record with true for the first. Reveal writes the second true. Tile or covered branches can initialize absent Unveiled false on B. | Restore reads B. First miss keeps +1b2 (starts false), second starts false. A true first flag unregisters and requests deactivation. | 09d4ba0 Pick TUInit_l9d4ba0, 09d383c Pick Entries_ovb0094, Give, Record, Restore, 09cfbf0 Pick b50 |
| proven | CUsableComponent | `Discovered` bool | Set +f8 true and store true in nonempty section from +2d8. | Unless +f8 already set, read B via +2d8. A hit updates +f8 and +538. A miss still sends the action at +500 via the owner animation. | 0aa01a4 Usable_ovb0101, 0a9eff4 CheckUsed_la9eff4 |
| proven | CUsableComponent | `Completed`, `Disabled` bool | With nonempty +2d8 section store true for Completed. Disabled writer stores true unless +fa and +fb both set. | Map reads Completed by marker ID into a flag initially false. | 0aa0034, 0a9f7f0 Usable_ovb0101, 0e9e164 above |
| unresolved | Usables | `Disabled` bool | See preceding row. | Checked the flag writers and discovery reader. Readback and miss behavior for Disabled and concrete +2d8 targets remain open. | 0a9f7f0, 0a9eff4 above |
| proven | CTriggerComponent | `Enabled` bool | +278 required, C +e8 and manager +1a58 veto. Stores supplied value. | With +278 apply to entity on success, skip on miss. | 0a64bb0 fn_7100a64bb0, 0a61790 SaveFlag_ovb0067, 0ded930 L0de, 0a5e4f8 Restore_la5e4f8 |
| proven | CTriggerComponent | `ConditionDone` bool per prefix and condition name | With +278, after handlers for matching, enabled, unfinished nonrepeating conditions passing optional actor class test. | With +278 restore into each done flag. Miss leaves it alone. | 0a64bb0 above, 0a5ee80 Send_la5ee80, 0a5e4f8 above |
| proven | CHeatRoomComponent | `HeatRoomEnabled` bool per owner name | After base setter, requires the object at +18 with its +1b2 set and C writable. | Load applies to entity on successful read. A miss skips the override and the enabled strength-1 branch. | 0a28310 fn_7100a28310, 0a271e0 b49, 024fb2c L024, 0a26e50 Load_la26e50 |
| proven | CAccessPointComponent | `Used` bool | With scenario, start writes true via section +2d8. If the first stream ID is nonempty and matches, clear the bit before the scenario write. An empty first ID returns early with local bit set. | Refresh with scenario reads into +590. Miss keeps it. See the +2d8 uncertainty above. | 0a6ef4c Start_la6ef4c, 0a70b74 ReadUsed_la70b74, 0a6e354 Refresh_la6e354 |
| proven | CAccessPointComponent | C GAME_PROGRESS flags and dialogue | With scenario, Start compares the owner name key with `PRP_CV_AccessPoint001` and `PRP_CV_AccessPoint002`, requesting true for `ShowSamusShip` and `ShowRemainingEmmis` respectively. | With scenario, Refresh reads `ADAMDIALOGUE` (CStrId) here. A missing key leaves the ID untouched by that read. An ID outside the local table can then be replaced from the fallback. | 0a6ef4c, 0a6e354 above, 051d464 src/clones/clones_01, include/base/UnkCloneHelpers.h, D, IDs |
| proven | CCharClassStartPointComponent | `LastCheckpointOffset` TCheckpointOffset | With its enable flag and the SaveGame state gate passed, write owner name, translation and angle offsets to C before checkpoint request. Snapshot variant writes N before promotion test. | Spawn starts from owner transform. Add C offsets on record read and name match. Otherwise keep base before facing adjustment. | 116d120 Init_ovb0140, 116c128, 116c870 Checkpoint_l16c128, 116c388 Save_l16c388 |
| proven | CBossAIComponent | `aBossDiscovered` bool per linked actor | With link resolved request true on C, K and N, then set local flag. | Refresh past settings +50c veto with link reads C into +14808. Miss keeps that flag. | D, 03b0300 FlagBoss_l3b0300, 03acb5c Refresh_l3acb5c |
| proven | CBossAIComponent | `aDefeatedBosses` bool | With kind other than −1 and counters enabled, write true in C section 71729ce198. Key normally scenario#owner, kinds 12 and 13 use `s070_basesanc#ChozoRobotSoldiers` and `s040_aqua#ChozoRobotSoldiers`. | Separate from discovery. | D, 03aea40 Defeat_l3aea40, 0ec78e8 UnkTU2571_Music_ovb0166 |
| proven | Boss count | C section 71729ce198 | The counter ensures the same section used for defeats when enabled. | Returns its property count, zero if disabled or unavailable. The rewards formatter uses that number for one key without testing individual bools. | 0ec78e8 above, 0ec78a0 UnkBlackboardStep_b47a3, 0f15b10 UnkTU2596_Rewards_ovb0242 |
| unresolved | Boss defeat | `aDefeatedBosses` | Section spelling open. | Lookups for 7172759680 and 71729ce198 leave per-key reads and their missing-value behavior open. | D, 0ec78e8, 0ec78a0 above |


## Items and abilities

**Proven** in D, lines 123–174. These are declared property names. `ITEM_NONE` is s32, the others are f32.
A declaration alone says nothing about where a pickup is placed or whether a move is implemented.

```
ITEM_NONE                        ITEM_METROID_COUNT              ITEM_METROID_TOTAL_COUNT
ITEM_MAX_LIFE                    ITEM_LIFE_SHARDS                ITEM_TOTAL_LIFE_SHARDS
ITEM_CURRENT_LIFE                ITEM_MAX_SPECIAL_ENERGY         ITEM_CURRENT_SPECIAL_ENERGY
ITEM_WEAPON_MISSILE_CURRENT      ITEM_WEAPON_MISSILE_MAX         ITEM_WEAPON_POWER_BOMB_CURRENT
ITEM_WEAPON_POWER_BOMB_MAX       ITEM_ENERGY_TANK_SHARDS         ITEM_ENERGY_TANKS
ITEM_MISSILE_TANKS               ITEM_MISSILE_PLUS_TANKS         ITEM_POWER_BOMB_TANKS
ITEM_HYPER_SUIT                  ITEM_GRAVITY_SUIT               ITEM_VARIA_SUIT
ITEM_WEAPON_BOMB                 ITEM_WEAPON_CHARGE_BEAM         ITEM_WEAPON_DIFFUSION_BEAM
ITEM_WEAPON_GRAPPLE_BEAM         ITEM_WEAPON_WIDE_BEAM           ITEM_WEAPON_ICE_BEAM
ITEM_WEAPON_WAVE_BEAM            ITEM_WEAPON_SPAZER_BEAM         ITEM_WEAPON_PLASMA_BEAM
ITEM_WEAPON_HYPER_BEAM           ITEM_WEAPON_SUPER_MISSILE       ITEM_WEAPON_ICE_MISSILE
ITEM_WEAPON_LINE_BOMB            ITEM_WEAPON_POWER_BOMB          ITEM_SPECIAL_ENERGY
ITEM_DOUBLE_JUMP                 ITEM_MORPH_BALL                 ITEM_SCREW_ATTACK
ITEM_SPACE_JUMP                  ITEM_SPRING_BALL                ITEM_MAGNET_GLOVE
ITEM_FLOOR_SLIDE                 ITEM_OPTIC_CAMOUFLAGE           ITEM_SPEED_BOOSTER
ITEM_GHOST_AURA                  ITEM_METROIDNIZATION            ITEM_SONAR
ITEM_MULTILOCKON                 ITEM_SPECIAL_ENERGY_SCANNING_PULSE
ITEM_CENTRAL_UNIT_ENERGY         ITEM_CENTRAL_UNIT_DECAYED_ENERGY
```

I means CInventoryComponent. Set below is 1142a28 I SetAmount_l142a28. All amounts in this path are floats.

| Mark | Operation | What changes | Function and file |
| --- | --- | --- | --- |
| proven | HasItem, GetItemAmount | With inventory, test amount > 0 or return the amount. A missing item gives false or zero. After argument parsing, if the actor or inventory is absent, HasItem returns a Lua result count of 1 without pushing a replacement value. GetItemAmount returns zero results. | 108f3d0, 108f050 Lua164, 11428bc, 1142928 L114 |
| proven | SetItem, SetItemAmount | With actor and inventory, write 1 or the supplied amount, enabling all three switches below with extra 0. Both return zero results after the write. If either lookup fails after parsing, both return a count of 1 without pushing a replacement value. | 108f570 Lua164, 108f1e0 UnkTU2666_SetItemAmount_l08f1e0 |
| proven | Replace or add | Set replaces the stored float. Switch 2 requests a write to the nonempty configured section of C if writable. The add helper supplies old + delta, switches 1 and 2 on, caller's switch 3 and delta as extra. | Set, 1144104 L114 |
| proven | Tell listeners | Switch 1 and owner equal to the manager's current actor send the ID, new amount and whether it increased to +1ba8. Listeners run in reverse order. Equal amounts can still issue this event. | Set, 0dec788 L0de, 0841f60 CGunComponent_DispatchEvent_l841f60 |
| proven | Subscribers | Player info registers there. With a current actor the HUD registers three listeners there and, with life present, a separate one on life. The minimap start path registers on +1ba8 past its INGAME check. | 0f0bc50 CPlayerInfo_Pending_ovb0071, 11e3ff0 GUI/CHUD/CHUD_AmmoCounters_l1e2950, 0e99ff8 UnkTU2566_Start_le99ff8, 0deabc4 L0de, 0841270 src/clones/clones_02 |
| proven | Apply a section | A nonempty section name at +88 found in C feeds Apply. Clear the amounts and restore each nonempty key with usable float data via Set (off, off, on, extra 0). This skips the amount event and ordinary writeback. | 1149354 I Items_ovb0094, 114433c I ApplySection_l14433c, Set |
| proven | PLAYER_INVENTORY | 11406cc writes the same amount to missile maximum and current in C here. Apply checks this section for P SETTINGS `Difficulty` 3. Missile max exactly 15 then writes max and current 30 via Set, switches off, on, on. A separate player info check reduces current missiles and power bombs exceeding their respective maxima. | 11406cc I Items_ovb0094, 114433c above, 0dffc58 2553 Manager_ovb0205, 0f0bf10 CPlayerInfo_ClampAmmo_lf0bf10, D, IDs |
| proven | Count a tank | Switch 3, enabled board, owner permission, positive result, known key and false classification count a **call**, even at equal amounts. 11415f4 first calls Apply for an existing nonempty section ID, then clears and rebuilds the classification (26 true, four false). Reporting and tank increments during restore depend on the entries already present and the gates above. | Set, 11415f4 fn_71011415f4, 114433c above |
| proven | Which counter | False keys at 7172a093a8, 7172a093b0, 7172a093b8, 7172a093c0 select respectively missile plus if extra > 2 else missile, power bomb, energy tank, energy tank shard. Associated totals 11 or 75, 13, 8, 16 are supplied independently of the increment. | Set, 1143a94 I AddTank_l143a94, D |
| proven | Increment | Kinds 0–4 add one to `ITEM_ENERGY_TANK_SHARDS`, `ITEM_ENERGY_TANKS`, `ITEM_MISSILE_PLUS_TANKS`, `ITEM_MISSILE_TANKS`, `ITEM_POWER_BOMB_TANKS` respectively, starting at zero on miss. The increment calls Set with switch 3 off. Count converts to signed integer. | 1143a94 above, 1143db0 I TankCount_l143db0 |
| unresolved | Input names | The classification rebuild and Set compare static IDs. Their four input spellings remain open. Do not use the counter names as evidence for the input keys. | 11415f4, Set above |
| proven | Life shards | Below 4 write `ITEM_LIFE_SHARDS`. At 4 or more subtract 4 once, call life +170 with maximum + 100 then +168 with true and the maximum. For nonpositive remainder with inventory write 1 then 0. The total-shards check compares to 16. | 11697a0 CPlayerLifeComponent_Life_ovb0049, D |
| proven | Ability definition | CAbilityOpticCamouflage, CAbilityGhostAura, CAbilitySonar and CAbilityMultiLockon pair with `ITEM_OPTIC_CAMOUFLAGE`, `ITEM_GHOST_AURA`, `ITEM_SONAR` and `ITEM_MULTILOCKON` respectively. CAbilitySpeedBooster and CAbilityShinespark both use `ITEM_SPEED_BOOSTER`. CAbilityEnergyWave has an empty item entry. | 02fc970 CAbilityComponent_FindDefinition_l2fc970, D |
| proven | Definition IDs | Look up `EnergyWave`, `OpticCamouflage`, `SpeedBooster`, `GhostAura`, `Shinespark`, `Sonar` or `MultiLockon`. Each entry separately supplies the matching class name prefixed with `CAbility` for reflected type lookup. | 02fc970 above, 03000cc CAbilityEnergyWave_FindOrAdd_l3000cc |
| proven | AddAbility | Reads a name, looks up an instance, or with a matching definition and acceptable reflected type creates one, calls +30 and appends it. An entry gets the request at +80. | 02fff58 CAbilityEnergyWave_Property_l2fff58, 03000cc CAbilityEnergyWave_FindOrAdd_l3000cc, IDs |
| proven | Select by ID | Needs a selectable instance and unsigned state ≥ 2. Same current name refreshes attachments. On a change call old +90 if present, set current and call new +88. Attachment helpers target owner +260 and +210 when present. | 03010e0 CAbilityEnergyWave_Select_ovb0022 |
| proven | Native grant | Keep a positive amount unchanged. Otherwise Set 1 with all three switches on and extra 0. A caller can still request activation after either result. | 11437bc L114, Set, 03afca0 CBossAIComponent/fn_71003afca0 |
| proven | Boss defeat | The fake defeat path returns early. Otherwise `bGiveInventoryItemOnDead` (+522) gates dispatch. Nonempty `sInventoryItemOnKilled` (+518) requests the native grant, activation by item and menu log in order. | 03aea40 above, 03afca0 above, 04187e0 src/reflection/CCharClassBossAIComponent, 0b30454 GUI/CIngameMenu/CIngameMenu_ShowAbilityLog_lb30454 |
| proven | Core X | With global 71726bc570 +b8 set, return before the reward. Otherwise a nonempty `sInventoryItemOnBigXAbsorbed` (+558) requests the same sequence. | 04db05c CCoreXAIComponent_Absorbed_l4db05c, 04d8588 src/reflection/CCharClassCoreXAIComponent_CTunableCharClassCoreXAIComponent |
| proven | Other grants | 0558394 grants a nonempty ID, handles the ammo cases below, then calls the menu and activates by item. 0dab040 requests grant, activation and menu handling for a nonempty ID in state 2 with 71726bc570 +b8 clear. | 0558394 UnkTU811_GrantItem_l558394, 0dab040 CAIManager/CTunableAIManager/CTunableAIManager_OpticalCamo_ldab040 |
| proven | Ammo in 0558394 | `ITEM_WEAPON_ICE_MISSILE` sets current missiles to maximum. `ITEM_WEAPON_POWER_BOMB` clears the report board's +28 flag, adds 2 to the power bomb maximum, fills current to the new maximum and sets the flag true. | 0558394 above, Set, 1142928 L114, D |
| proven | Activate by item | Request enable on each **existing** ability whose definition has the same nonempty item ID at +20. Then call the map update even if none matched. | 0301860 CAbilityEnergyWave_ActivateById_A2_b69, 02fc970 above, include/game/CAbilityLayout.h |
| proven | Change enabled state | Compare state > 1 (pending first, then current, fallback 7) with the requested bool. If equal, return. With actor inventory, clear actor reporting flag +3d2, Set 1 or 0 and set the flag true. With or without inventory, run the refresh check on enable or request state 1 on disable. | 02f9694, 02f8848 UnkStateMachineA1_b64, Set |
| unresolved | Automatic acquisition | Neither the amount event nor activation by item establishes how an arbitrary key could create a new class instance or set its selectable bit. The +30 and +80 bindings per class and actual configured rewards remain open. | Set, 0301860, 02fff58, 03000cc above |
| proven | Progress | Counts held entries until the first miss in its 26-entry traversal. At zero with `ITEM_HYPER_SUIT`, returns 26 with `ITEM_WEAPON_HYPER_BEAM`, else 25. This is a count, separate from selection. | 1144a5c I AbilityProgress_l144a5c, D |

## A pickup

Give is 09d0644 Pick Give_l9d0644, Record is 09d1b8c Pick RecordPickup_l9d1b8c,
Restore is 09d2558 Pick RestoreState_l9d2558. These are the steps within each path. Virtual calls leave gaps
between them, so message and grant order can depend on the path.

| Mark | Step | Result | Function and file |
| --- | --- | --- | --- |
| default | Class and instance | `sOnPickCaption` and the four energy fragment and unknown tank captions start empty. `fTimeToCanBePicked` starts at 0 seconds, `sStartPoint` empty. | 09cc0b0, 09ce630 src/reflection/CCharClassPickableComponent and CPickableItemComponent |
| proven | Configure | The reader takes primary ID +98, amount +a8, float +50, kind, secondary ID +a0, component ID +b8, strings +c0 and +f0 and powerup flag +128. Optional tail includes two bytes, a count key +1a0 and custom amount +ac. Resets +1b2 false. | 09cfbf0 Pick b50, 09cfe98 Pick Set_l9cfe98 |
| proven | Delay | Wait while positive duration exceeds elapsed time. Then +160 clear runs base pickup. With +160 set it calls Give directly if +1b2 is clear. | 09d0570 Pick Entries_ovb0094 |
| proven | Contact | Base needs a current actor and rejects a true 087238c on its +1d8. Optional filter and +178 permission must pass. Touch in all three box axes, then overlap a `Body` collider box in x and y. Edge contact counts. Calls +180 on success. | 09cd8e0 CPickableComponent_Pickup_ovb0023, 09cd9e0 CPickableComponent_Overlaps_l9cd9e0, 087238c L087, IDs |
| proven | Caption | 09d1690 calls the message helper. Empty base caption returns early. On the inventory route with the initialized owner name (+170) containing `tank`, try the secondary name stripped of `_MAX` and `_CURRENT`, falling back on lookup failure to primary then secondary. A nonempty tested key lacking positive amount selects `sOnPickTankUnknownCaption` and passes false to +1a8. | 09d1690 L09d, 09d0e28 Pick ShowMessage_l9d0e28, 09d0184 Pick b50, 09d023c src/reflection_statics/statics_01, 11428bc L114 |
| proven | Fragment | For primary `fLifeShards`, with inventory read `ITEM_TOTAL_LIFE_SHARDS` (Set zero on miss), then write one more. With life present the next shard number modulo 4 selects captions 1, 2, 3, complete at 0. | 09d0e28 above, 1142988 L114, D |
| proven | Sound and end | Message helper calls +1a8 before requesting the popup. Its callback calls +1b0. The jingle helper chooses `powerup_jingle` for +128, else `pickup_jingle` for true and `unknown_pickup_jingle` for false. A finish routine calls Give if +1b2 is clear. | 09d0e28 above, 09d45cc, 09d14e4 L09d, 09d16c4 Pick PlayJingle_l9d16c4 |
| unresolved | Order | Overlap, caption and callback bodies leave +180 → 09d1690, +1a8 → jingle and +1b0 → finish unconfirmed. | 09cd8e0, 09d1690, 09d0e28, 09d45cc above |
| proven | Give to inventory | Mark +1b2 true and fetch the current player. Empty component ID selects inventory. With primary ID and absolute amount > 1.1920929 × 10⁻⁷, Give reads the player's inventory without first checking for a null player. With inventory, a powerup writes `abs(old held amount) + supplied amount` via Set with extra 0. A non-powerup adds the supplied amount with switch 3 on. | Give, 0dec788 L0de, 09cfe98 above, 1144104 L114 |
| proven | Secondary | With a secondary key in that same branch, `Tank` adds the amount, `Full` replaces from the key with `CURRENT` changed to `MAX`, `Custom` adds +ac. `None` has no secondary case. | Give, 09cfe98 above |
| proven | Component instead | Nonempty component ID passes the current player to component lookup without a null check in Give. If found and type check passes, request primary field plus amount. `Tank` adds the same to secondary, `Full` assigns the new primary to secondary. | Give, 09cfe98 above |
| proven | Script | A nonempty +f0 and current actor call that function with player and pickup names after the amount branches, even if inventory grant was skipped. The return does not gate Record. Script effects remain open. | Give, 09cfe98 above |
| proven | Finish grant | If abilities available try `EnergyWave` selection (current state > 1 vetoes). Then Record on C with true and notify two lists. With +128 and the SaveGame state gate request a forced checkpoint `AfterNewAbilityAcquired` with `sStartPoint`. | Give, 0df5440 L0df, 02fdbc0 CAbilityEnergyWave_Select_ovb0022, IDs |
| proven | Count | For +1a0 equal to `NumTanksPickedUp`, Record increments that s32 in C for the mapped scenario and GAME from zero on miss. Restore instead increments C scenario `NumTanksPickedUpMax` even if already collected. Mapping looks up the scenario ID and falls back to itself. | Record, Restore, 0de9bf8 L0de, 0dfbda4 M, D |
| proven | Reset maximum | FinishLoad calls the scenario routine that requests zero for a positive `NumTanksPickedUpMax` in the mapped current scenario on writable C. | 0e0203c 2553 FinishLoad_le0203c, 11a4050 CScenario, D |
| proven | Area percent | On C in the mapped section, return 0 if the maximum is below 1. Otherwise divide picked by maximum as floats, multiply by 100 and truncate to s32 without clamping. A missing count starts at zero. The map title uses it when updating the pending area’s percent label with +234 unequal to 2. | 0dfbba8 2553 Registry_ovb0206, 0b40f2c UnkTU1689_UpdateTitle_lb40f2c, D |
| proven | Whole-game percent | Take the integer `NumTanksPickedUp` from `Init.GetMaxGameProgressStats` as total. Return 0 if absent or nonpositive. Otherwise use the same float calculation with C GAME `NumTanksPickedUp` (zero on miss) and that total. | 0dfb930 2553 Progress_ldfb930, D, IDs |
| unresolved | Final totals | FinishLoad and Restore alone leave the order of reset and pickup increments open. The script total remains unknown. Record tests GAME count 123 inside the archive unlock branch, which does not establish the denominator. | 0e0203c, 11a4050, Restore, 0dfb930, Record |
| proven | Complete | In P CHOZO_ARCHIVES, with a positive maximum reached exactly and `ArchivesLocked` true for the index (true if absent), request `ShowNewItemPopUp` true and append the scenario to `UnlockedArchives`. A separate check compares the configured count against the same maximum. | Record, 09d3128 fn_71009d3128, 09d2dc0 Pick ArchiveLocked_l9d2dc0, D, IDs |
| proven | Map | Marker case 7 uses marker ID as prefix. Successful `PickedUp` read sets active to its value and successful `Unveiled` read sets hidden to its inverse at this step. These are intermediate tests. | 0e9e164 UnkTU2566_DrawMarkers_le9e164, 04f1748 L04f, 09d4ba0 Pick TUInit_l9d4ba0 |
| proven | Boss marker | In layer case 3, intermediate visibility requires a successful true read of `aBossDiscovered` indexed by the marker ID in the mapped scenario section of C. | 0e9e164 above, 1047484 CBlackboard, D |
| proven | Special pickup marker | In case 7 for `ItemCube` and marker key 0x7aabf8d87f9b25c5 (name unknown), visibility becomes C GAME_PROGRESS `NumEmmisDefeated` > 1 (zero on miss). With the mapped section, read `aBossDiscovered` indexed by `SG_Scorpius` into the hidden flag. A true result hides the item. | 0e9e164 above, 0e72680 src/game_s7/fn_7100e72680, 0e68cac UnkTU2564_Defs_ovb0234, 0e63280 src/game_s7/fn_7100e63280, D, IDs |
| proven | Map listener | Minimap callback 18 forwards the amount event. For Set's event the map update needs an increase (+c true), new amount exactly 1 and a nonzero count in C for the intro flashback-end cutscene. Activation by item calls the update directly. | Set, 0e8c114 CMinimapManager, 0e99ff8 above, 0eb33c8, 0e9d0b8 UnkTU2566_Minimap_ovb0200, 119882c UnkTU2730_Lists_ovb0188, 0301860 above |
| proven | Hidden icons | Selected items remove entries from the `IconLabelsHidden` list. For `ITEM_OPTIC_CAMOUFLAGE` the update tries to remove `DoorPresenceL` and `DoorPresenceR`, first match each. | 0e9c43c UnkTU2566_Minimap_ovb0200, 0e9565c UnkTU2566_RemoveId_le9565c, 0e99ff8 above, 0eb4510 UnkTU2566_StaticInit_leb4510, 0e72680 src/game_s7/fn_7100e72680, 0e68cac UnkTU2564_Defs_ovb0234, D |
| proven | Keep hidden icons | The item update always calls the store helper, even on no match. It requests the list at map +d642c8 as `IconLabelsHidden` in MINIMAP on C then N, each subject to that board's +e8 veto and section availability. These are in-memory writes. | 0e9c43c, 0eb4510 above, 0e957a8 L0e9 |
| proven | Restore hidden icons | Past the INGAME gate, minimap start reads this list from C. If the read fails and section `s010_cave` lacks `LUA:CAVES_GAME_INTRO`, fill the hidden list with every registered kind. The intro check tests key presence. | 0e99ff8, 0eb4510, 0e72680 above |
| proven | Magnet glove | For `ITEM_MAGNET_GLOVE` the update instead requests true for the `ForceVisible` bool indexed by `SG_Scorpius_ItemCube` on C in the section mapped from `s010_cave`. This write alone does not establish final visibility. | 0e9c43c, 0e9cbac UnkTU2566_Minimap_ovb0200, 0eb4510, 0e72680 above, 0e63280 src/game_s7/fn_7100e63280, 0dfbda4 M, D |
| proven | Check visibility | DrawMarkers needs an icon. When fewer than half the tested cells have kind > 3, initial visibility comes from `ForceVisible` indexed by marker ID (false on miss). With icon +b2 clear, the marker must be visible and overlap the view to reach the layer-specific tests. | 0e9e164, 0eb4510 above, 0e79c64 src/base/reflection/reflection_IsRevealed_le79c64 |

## Saves and checkpoints

An arrow below goes from source to destination. A merge requests replacement of selected **whole sections**.
A full copy first calls destination +18, then submits clones with +28. Merge uses +30 to remove a replaced section.
The bindings of these calls remain **unresolved** in 1047068 and 1046e78 below.

| Mark | Operation | Effect | Function and file |
| --- | --- | --- | --- |
| proven | Full copy | CopyCurrentToCheckPointAndSaveData does C → K then K → S, walking non-null sections. This is still memory. | 10744f0 L107, 0df99e4 L0df, 1047068 fn_7101047068 |
| proven | Merge | In the usual (true,false) call take new or marked sections. With (true,true) take marked sections, skipping even new sections if unmarked. With (false,false) take all source sections. Mark each replacement. | 1046e78 CBlackboard_Merge_l046e78 |
| proven | SaveGame(kind,name,tag,flag) | Requires the manager chain +29b8 → +10 → +1c0 and state +70 other than 2. Dispatches `checkpoint` or `savedata`. The logic action needs a nonempty `sCheckpointKey`, this test and global 71726bc570 +b8 clear. Modes 1 and 0 request checkpoint and file respectively. | 1078950 Lua162, 0dfbe3c L0df, 0a41680 CSaveGameLogicAction_Step_b54 |
| default | CSaveGameLogicAction | `eDestination` starts at `checkpoint` (1), `sCheckpointKey` empty and `bForce` false. With those defaults the empty key stops the request. Set the key and choose `savedata` (0) for the file branch. | 0a40f94 src/reflection/CSaveGameLogicAction, include/reflected/CSaveGameLogicAction.h, 0a41680 above |
| proven | Linked start | The save action passes the linked `wpStartPoint` actor name or empty text. CSaveSnapshotToCheckpointLogicAction sends `sSnapshotId`, `sCheckpointKey`, the linked name or empty text and `bForce` to snapshot promotion. | 0a41680 above, 0a42328 src/reflection/CSaveSnapshotToCheckpointLogicAction, 0a42b48 CSaveSnapshotToCheckpointLogicAction_Step_b53 |
| proven | Common switch | Without a scenario return true before copying. Otherwise a matching nonempty PLAYER `CheckPointKey` on the source blocks an unforced repeat. When requested, refresh metadata before merging. | 0dfc0c8 2553 SwitchSlot_ldfc0c8 |
| proven | Metadata | In the selected board update PLAYER key and `StartPoint` string. An empty start can use a start point lookup at the current actor’s coordinates. Literal `[MANTAIN]` preserves the respective field. GAME gets `ModifiedBuildVersionNumber`. | 0dfc638 M, D, IDs |
| proven | Checkpoint | With +b8 clear, call registered callbacks, then request C → K (new or marked), refreshing C and clearing its section marks on the copy path. | 0dfaf88 2553 Manager_ovb0205, 0dfc0c8 above, 1047178 CBlackboard |
| proven | SaveGameToSnapshot | Same state gate as SaveGame. Store the name, call N +18, mark GAME, PLAYER and the scenario in C, then request C → N (marked sections), preserving C marks. The common repeat test still applies. | 1078a90 Lua158, 0dfbe78 2553 Mantain_ovb0207, 0dfc0c8 above |
| proven | SaveSnapshotToCheckpoint | Must match the stored name. Calls callbacks, requests N → K (new or marked) with key, start and force flag. On success refreshes metadata in C too. | 1078b20 Lua160, 0dfc344 2553 Manager_ovb0205, 0dfc0c8 above |
| proven | Ordinary file request | With +b8 clear, request C → K (new or marked), then merge K → S (new or marked), clear K marks, transfer seven bools from S GAME to P SETTINGS. The first switch's false result does **not** stop submission. | 0dfd174 2553 SaveScenario_ldfd174 |
| proven | Seven flags | `ITEM_RESERVE_TANK_LIFE_ACTIVE`, `ITEM_RESERVE_TANK_LIFE_FULL`, `ITEM_RESERVE_TANK_SPECIAL_ENERGY_ACTIVE`, `ITEM_RESERVE_TANK_SPECIAL_ENERGY_FULL`, `ITEM_RESERVE_TANK_MISSILE_ACTIVE`, `ITEM_RESERVE_TANK_MISSILE_FULL`, `MENU_UNLOCKED`. Each read starts at false in both directions. These have separate bool definitions from the inventory list. | 0f11780 CReserveTankInfo_StaticInit_lf11780, 0dfd174 above, 0dfa1e4 2553 RestoreSave_ldfa1e4 |
| proven | Order | The ordinary request lists **S then P** (kind 1, flag false), then calls `slots.SetDirtyByProfileID` regardless of the submission result. With a profile selected the profile request lists **P** (mode 0), **P then S** (1 or 2), kind 4, flag true. Empty profile ID returns 0x7fffffff and calls back with 5 if supplied. | 0dfde4c fn_7100dfde4c, 0df99f8 M |
| proven | SaveNewGame | Calls +18 on S then K, resets three counters, asks for profile mode 2. That requests C GAME `UserID` = 0, runs callbacks if +b8 clear and then, with a scenario, updates C (`profilesave`, `[MANTAIN]`) and merges C → K. K → S takes all source sections even if that step was skipped. | 1079290 L107, 0ec6698 L0ec, 0df99f8 M |
| proven | Request or completion | The owner passes kind, flag and board list to a pending request. With argument b false and owner +48 set, signal and return 3. Otherwise use the runner path, which can call +48 on the runner when ready and owner +2a8 clear. | 12034b0 UnkUserDataOwner, 0fc7920 UnkScenarioLoadRequest, 1203620 UnkTU2768_Load_ovb0225 |
| proven | Lua file result | SaveGame with `savedata` returns true only for a zero request result. The ordinary request passes b false, so a signalled operation returning 3 gives false even while pending. The bool alone cannot establish durable completion. | 1078950, 0dfd174, 0dfde4c, 12034b0 above |
| proven | Device command | Kinds 1 and 4 select the writer. Walk the board list, advancing through groups within each board. With flag false process ungrouped boards or groups marked at +60. With true bypass this test. Serialize, write under the target path, stop on write error, otherwise attempt commit after the loop. | 0fc38e0, 0fc39b0 UnkTU2621_Save_ovb0235, 0fc7b3c, 0fc7d58, 0fc7cfc L0fc, 0fc7b78 UnkTU2622_Load_ovb0246 |
| proven | AddPackage | On successful argument parsing, create a named group on S and append the supplied names to its section-name list. | 10742f0 lua_bind_blackboard_ovb0073, 1048820, 10486bc CBlackboard_Sections_ovb0026 |
| proven | SetDefaultPackage | Given a parsed name, set S +78 to the matching group, creating one if needed. | 1074410 lua_bind_blackboard_ovb0073, 1048940 L104, 10486bc above |
| proven | Assign a section | The game insertion routine calls the base insertion directly. Attach the section to the first group listing its key, otherwise to +78 if set. Attachment adds a missing key to the group's names. | 0aeba74 above, 10489c4 CBlackboard_Sections_ovb0026, 10467e8 CBlackboard_AddSectionToGroup_l0467e8 |
| proven | Names | The single-file path lowercases stem + suffix. S initializes to `game.bmssv`, P uses constants 7101aa99b0 and 7101aa99b8. The split path increments +44 on the group name's pool entry and lowercases group name + board suffix. | 0df8128 CGameManager_ProfileInit_b49, 0fc7c7c L0fc, 10476a0, 1047b2c CBlackboard_Sections_ovb0026, include/game/UnkSectionGroup_b0026.h, include/base/global/CStrId.h and StringPool.h |
| unresolved | Files actually written | The insertion and copy paths leave slot +28 binding open. Request setup and iteration leave runner +48, P filename, shipped packages and actual writes open. The use of the name counter beyond the increment is unclear here. | 10472e0, 10489c4, 1047068, 1203620, 0df8128, 1047b2c, 0fc7c7c, 0fc39b0 above |
| proven | Completion | Results 5 and 2 take the `guicallbacks.OnASyncOpIOError` path. The other path can call back and for kind 4 calls `slots.SetDirtyByProfileID`. | 0dee46c M |

### Coming back

| Mark | Entry | What is put back | Function and file |
| --- | --- | --- | --- |
| proven | Death | Manager +178 gates `CurrentScenario.OnPlayerDeadControl`. Then call `logiccallbacks.OnPlayerDead` and `CurrentScenario.OnPlayerDead` with actor name and later request loading-screen handling. | 1167e58 CPlayerLifeComponent_Die_l167e58, 0e19954 UnkTU2559_LoadingNames_ovb0262 |
| unresolved | Choice on death | The death handler and loading helper do not establish which script or retry choice selects a board. | 1167e58, 0e19954 above |
| proven | Load | The separate Load binding calls the reader on S. Call +18, then try group paths in list order. Skip files that fail to open. A failed read of an opened file stops the loop. Only if no group file opened, try the board's own path. | 10744c0 L107, 1047ca8 fn_7101047ca8, 10477f0 fn_71010477f0, 10476a0, 1047b2c above |
| proven | LoadGame | `current` first copies C → K. Both that and `checkpoint` run checkpoint restore. `savedatacache` copies S → K and calls `Scenario.OnLoadGameFromSaveData` before restore. `savedata` requests a read. | 1078490 Lua162, 0dfedd0 L0df |
| proven | Continue | A valid entry with +2a4 positive requests the read. For a new slot first generate a UUID, request P GAME `SaveDataID`, assign it to the slot copy and request a profile save (mode 0). | 0afa6ec GUI/CContinueGameButton/CContinueGameButton_Continue_lafa6ec, 0df99f8 M, D, IDs |
| proven | New-game alternative | Otherwise call `Init.CreateAndInitNewGame` with the entry integer, `s010_cave`, `StartPoint0`. Then request the UUID write to P GAME and assign it to the slot copy in memory. This branch makes no direct profile file request. Script effects remain open. | 0afa6ec above, D, IDs |
| proven | File route | Requests S (kind 0). The registered continuation checks success and S PLAYER keys `LevelID`, `ScenarioID`, `StartPoint` before copying the seven flags back from P SETTINGS to S GAME, then S → K, calling `Scenario.OnLoadGameFromSaveData` and restoring. | 0dfecec 2553 Manager_ovb0205, 0dfeb10 2553 Reload_ldfeb10, 0e0621c L0e0, 0dfa1e4 2553 RestoreSave_ldfa1e4 |
| proven | LoadGameFromCheckpoint | Requests INGAME if needed, copies K → C, resets with C. To dispatch the destination, C needs GAME and all three PLAYER strings readable. | 10785b0 L107, 0dfe36c 2553 Registry_ovb0206, 0dfe560 M, D |
| proven | Station prompt | A user is required. Missing popup or composition returns true before showing the question. Accept and back call +268 and +270. | 0a89bf8 CSaveStationUsableComponent_Use_ovb0118, 0a8ad50, 0a8ad5c L0a8 |
| unresolved | Station to file | The prompt and save action show separate ends. Binding accept to a particular file request through those slots remains open. | 0a89bf8, 0a8ad50, 0a41680 above |

## What a new item, flag or save point needs

| Mark | Setting | Why and what happens without it | Function and file |
| --- | --- | --- | --- |
| proven | Stable actor and marker IDs | Pick initializes its property IDs with the owner name. Case 7 looks them up with the marker index. A different prefix changes the qualified key and can miss the flag. | 09d0184 Pick b50, 09d023c src/reflection_statics/statics_01, 04f1748 L04f, 0ae9a10 above, 0e9e164 above |
| proven | Typed flag and fallback | On an older board lacking your key, ExistsProp is false and GetProp gives no result. Initialize with a supported tag on writable C. Check with ExistsProp and GetProp since SetProp returns no success flag even on a type mismatch. A native bool miss can leave the caller's previous value. | 1074910, 1074a80, 1074d80, 10475d0 and 006d11c above |
| unresolved | Automatic migration | Registration and version writes do not establish how other loader paths might seed a new field. Check the loaded section before the first script write. | 1074560, 10741d0 above |
| proven | Inventory example | With inventory present, empty component ID, powerup false, primary `ITEM_WEAPON_MISSILE_MAX`, amount 2, `Tank` and secondary `ITEM_WEAPON_MISSILE_CURRENT`, Give requests +2 to both. An empty secondary skips the second change. This illustrates arithmetic, not a shipped pickup. | Give, 09cfe98, 1144104 above, D |
| proven | A move of its own | A positive amount passes HasItem. For AddAbility use the definition ID, for example `GhostAura`. Without an existing instance, creating one requires a usable reflected class, here `CAbilityGhostAura`. Unresolved lookup returns 0. Selection still has its own gates. | 11428bc, 02fff58, 02fc970, 03000cc, 03010e0 above |
| proven | Count key | Supply `NumTanksPickedUp` for the two increments in Record and the maximum in Restore. A different key skips those branches even on a successful grant. | Record, Restore, D |
| proven | Destination | Scenario load also calls the setter for C PLAYER `LevelID`, `ScenarioID` and `StartPoint` strings. Missing one on restore blocks destination dispatch. Match the record name for relative placement. | 0df6e04 2553 SetCheckpoint_ldf6e04, 0df0544 2553 LoadScenario_ldf0544, 0dfe560 M, 116c870 above |
| proven | Save point | Pass the state gate, choose the destination and use a fresh checkpoint key or force the repeat. Choose the file route to submit S. Reusing a key unforced can leave the earlier checkpoint in that submission. | 1078950, 0dfc0c8, 0dfd174, 0dfde4c above |

## Check without the game

No small standalone check here. 1143a94 (I AddTank_l143a94) needs the inventory dictionary,
qualified property IDs and Set. The actual four-part threshold is in 11697a0 (CPlayerLifeComponent_Life_ovb0049)
with virtual life updates. 0ae9a10 (fn_7100ae9a10) needs virtual definitions, pooled IDs and string allocation.
Running either proposed helper would need more than a few lines of substitutes.
