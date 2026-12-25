#pragma once

// UnkTU2566: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2566,
// 0x7100e7cdfc-0x7100eb695c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/CClass.h"
#include "types.h"
#include "base/global/CRntVector.h"

struct UnkMinimapModifiers;
struct UnkSetFlagDef_b0200;
struct UnkNamedId_b0200;
struct UnkNamedDef_b0199;
struct UnkKeyed118Array_b49;
struct UnkMinimapSetter_b0200;
struct UnkKeyBuckets_b0200;
struct UnkKeyIter_b0200;

// Removes the id from the vector of hidden icon kinds (src/game/UnkTU2566/UnkTU2566_RemoveId_le9565c.cpp).
void fn_7100e9565c(base::global::CRntVector<base::global::CStrId>* self, const base::global::CStrId* id);
struct UnkMapNamedDef_b49;
struct UnkMinimapStatics;
struct UnkNamedDef_b43a3;
struct UnkMapData;
struct UnkMapTimersView_b43a3;
struct UnkMinimapManager_e9336c;
struct UnkMinimapOwner;
struct UnkMinimapInput_b0200;
struct UnkMinimapRect;
struct UnkMmOwner_b0199;
struct UnkRecord_e9bf60;
struct UnkRecord118;
struct UnkRecordBuckets;
void fn_7100ea7034(UnkRecord118* self);
UnkMapData* fn_7100e8d8b0();
UnkRecord_e9bf60** fn_7100eb3814(UnkRecordBuckets* set, u32 bucket);
void fn_7100e94054(UnkMapTimersView_b43a3* self, f32 zoom);
UnkMinimapRect fn_7100e948b4(UnkMinimapOwner* self, bool flag);
// The bounds of the current map (src/game/UnkTU2566/fn_7100e94e10.cpp).
UnkMinimapRect fn_7100e94e10();
void fn_7100e95038(void* world, void* object);
void fn_7100e950b4(void* world, void* object);
void fn_7100e951d4(UnkMinimapOwner* self, u32 count, void* items, bool by_kind);
void fn_7100e957a8(UnkMinimapOwner* self);
struct UnkMinimapOwner_le8efac;  // each file's own view of the owner
struct UnkMinimapOwner_le9405c;
struct UnkMinimapOwner_le94a6c;
struct UnkMinimapOwner_le96c60;
struct UnkMinimapOwner_le9748c;
void fn_7100e8efac(UnkMinimapOwner_le8efac* self);                                        // takes the map down
void fn_7100e9405c(UnkMinimapOwner_le9405c* self, const void* v);
void fn_7100e94a6c(UnkMinimapOwner_le94a6c* self);                                      // updates the bounds
void fn_7100e96c60(UnkMinimapOwner_le96c60* self, const base::global::CStrId* scenario);  // shows a scenario
void fn_7100e9748c(UnkMinimapOwner_le9748c* self);                                        // builds the tiles
// Grows the cell list (the 0x90-byte cells and their ids) to `capacity`.
void fn_7100e97c60(void* self, u32 capacity);
void fn_7100ea585c(UnkMmOwner_b0199* self);
void* fn_7100ea5d7c(char*, void*);
void fn_7100ea7c6c(void*);
extern UnkNamedDef_b43a3 g_unk_71727c9f88;
extern bool g_unk_71727cc998 __attribute__((visibility("hidden")));
extern u8 g_unk_71727cc99c[] __attribute__((visibility("hidden")));
extern UnkMinimapStatics g_unk_71729cdaa0 __attribute__((visibility("hidden")));
void fn_7100e8f9a0(char* self, bool remove, base::global::CStrId* key);
extern base::global::CStrId g_unk_71727cc990;
void fn_7100e9c43c(UnkMapData* map, const base::global::CStrId* id);
void fn_7100e9cbac(void* world, const base::global::CStrId* current, base::global::CStrId* id, bool flag);
extern UnkTunable g_tunable_minimap_manager;
extern const f32 g_unk_710164be30;  // a margin of the minimap's cells (read only by minimap code)
void fn_7100e94254(UnkMinimapInput_b0200* self);  // Reads the minimap's input queue.
void fn_7100e9d7fc(UnkMapData* self);
extern UnkMapNamedDef_b49 g_unk_71727c9e00;
extern void* g_unk_7101ca9e38[];
void* fn_7100e94428(void* world, base::global::CStrId* id);
struct UnkMinimapSetter_le8fb5c;
void fn_7100e8fb5c(UnkMinimapSetter_le8fb5c* self, bool colors, bool area);
UnkKeyIter_b0200 fn_7100eb39f0(UnkKeyBuckets_b0200* buckets, const base::global::CStrId* key);
void fn_7100ea09a0(UnkMinimapManager_e9336c* self, void* record, u32 flag);
extern UnkPropertyEx<> g_unk_71727ca190;
extern base::reflection::CType g_unk_71727cb000;
void fn_7100eae334(UnkKeyed118Array_b49* self, u32 capacity);
extern UnkNamedDef_b0199 g_unk_71727c9c78;
void fn_7100e910fc(UnkMapData* map, const void* name);
// Refreshes the map's flags, and whether a door's E.M.M.I. effect is active when `refresh_doors` is set. The
// struct is this function's own view of the map (UnkMapData).
struct UnkMinimapTunable_le91a28;
void fn_7100e91a28(UnkMinimapTunable_le91a28* self, bool refresh_doors);
extern UnkSetFlagDef_b0200 g_unk_71727c9968;
extern UnkNamedId_b0200 g_unk_71727ca210;
void fn_7100ea9dcc(void* sub);
void fn_7100e90e6c(UnkMinimapOwner* self);
struct UnkEntryTable_le98090;
struct UnkShape_le91414;
// The record of an icon kind (a name and its tiles, UnkTU2566_LoadTiles_le91414.cpp), added with the kind's
// default when missing (UnkTU2566_SetKind_le98090.cpp).
UnkShape_le91414* fn_7100e98090(UnkEntryTable_le98090* self, u32 kind);
void fn_7100ea9b04(UnkMinimapModifiers* self, u32 size);  // resizes a list of modifiers
