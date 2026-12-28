#pragma once

// UnkTU2553: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2553,
// 0x7100de277c-0x7100e04d68). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/UnkDestructors.h"
#include "base/UnkNamedRegistry.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkEnergy_b0164;
struct UnkLuaVec3_b0164;
struct UnkResourceCache_ca4ec;
struct UnkSaveGamePair_b54;
struct UnkCamCtrl_ovb5;
struct CBlackboard;
struct UnkAbility;
struct UnkEnergyWavePlayer2_ovb22;
struct UnkGameManager;
struct UnkOwner;
struct UnkProfileSaveArg;
struct UnkRemovedValue_b60;
struct UnkSpawnGroupKey;
struct UnkVec;
struct UnkWeakTarget;
struct UnkScriptManager_ovb0085;
struct UnkObj_7100e01680;
struct UnkPlayer;
struct UnkStepCallback;
struct UnkStepCallbacks;
bool fn_7100df5874(UnkPlayer* self);
void fn_7100def888(char* p0);
void fn_7100df492c(void* self, void* a, const void* b, void* c);
void fn_7100df7468(void* arg, u32 value);
UnkStepCallback* fn_7100dfc428(UnkStepCallbacks* self, u32 index);
void* fn_7100e01680(UnkObj_7100e01680* self);
// The flags most callers of fn_7100deba8c (find an entity by id) and fn_7100debbc8 pass: 2 falls back to the
// scenario's own lookup, 4 also searches the list at +0x2690, 8 also gives objects on the list at +0x2778.
extern u32 g_unk_71727bebb8;
extern UnkScriptManager_ovb0085* g_unk_71727bed90;
UnkPlayer* fn_7100dec788(UnkGameManager*);
UnkOwner* fn_7100defcd4(UnkGameManager*);
UnkWeakTarget* fn_7100debbc8(UnkGameManager* manager, const u64* key, const u32* flags);
void* fn_7100df55e4(UnkGameManager*);
void fn_7100df5e50(UnkGameManager* manager, const char* name);
void fn_7100e038b0(UnkGameManager* manager, void* key, UnkVec* vec, u64 arg);
void* fn_7100df5460(UnkGameManager* manager);
void fn_7100df6c78(UnkGameManager* self, f32 a, f32 b);
bool fn_7100dfbe3c(UnkGameManager*);
void fn_7100e03a78(UnkGameManager*, void*);
void fn_7100de9730(UnkGameManager* manager, UnkSpawnGroupKey* key, void* object);
void fn_7100debc28(UnkGameManager*, UnkRemovedValue_b60*);
void fn_7100df6d3c(UnkGameManager* self, void* settings, f32 a, f32 b);
s32 fn_7100df99f8(UnkGameManager* self, u32 a, const UnkProfileSaveArg* arg, bool);
void fn_7100de6ee8(UnkGameManager* self);
bool fn_7100decc5c(UnkGameManager* self);
bool fn_7100df5a4c(UnkGameManager* self);
bool fn_7100ded930(UnkGameManager* self);
void fn_7100dee46c(UnkGameManager* self);
void* fn_7100df5440(UnkGameManager* manager);
UnkAbility* fn_7100df554c(UnkGameManager* manager);
bool fn_7100df5630(UnkGameManager* manager);
s32 fn_7100dffc58(UnkGameManager* manager);
bool fn_7100deabc4(UnkGameManager* manager);
void fn_7100decc74(UnkGameManager* self);
bool fn_7100df5740(UnkGameManager*);
void* fn_7100df57f4(UnkGameManager* manager);
bool fn_7100df5c20(UnkGameManager* manager, UnkEnergyWavePlayer2_ovb22* player);
void fn_7100df5cec(UnkGameManager* manager, void* target);
bool fn_7100dfbe78(UnkGameManager* manager, void* text);
void fn_7100dffc3c(UnkGameManager* self, f32 v);
void fn_7100dffd48(UnkGameManager* manager);
base::reflection::ReflectedObject* fn_7100e033a8(UnkGameManager* manager);
// The base of the game manager's named objects ("MAINMENU", "INGAME", ...).
struct UnkNamedMode {
    void* vtable;
    base::global::CRntString name;  // 0x8
    u8 pad_0x38[0x18];
};
static_assert(sizeof(UnkNamedMode) == 0x50, "");
// The manager's object of the given name.
UnkNamedMode* fn_7100deab70(UnkGameManager* manager, const base::global::CRntString& name);
bool fn_7100dfaf88(UnkGameManager* self, void* name, const base::global::CRntString& tag, bool flag);
const base::global::CStrId* fn_7100de9bf8(UnkGameManager* self);
void fn_7100deac9c(UnkGameManager* manager, const base::global::CRntString& mode);
// Starts loading the profile `name` into the blackboard at +0x820, and the one at +0xbf8 when
// `second_blackboard`.
s32 fn_7100df78cc(UnkGameManager* manager, const base::global::CRntString& name, bool second_blackboard, bool flag);
base::global::CStrId fn_7100de9c30(UnkGameManager*);
void fn_7100df31b8(UnkGameManager* self, bool a, bool keep, u32 value, base::global::CStrId id, bool c);
void fn_7100df28d0(UnkGameManager* manager, const base::global::CRntString& a, const base::global::CRntString& b, const base::global::CRntString& c, const base::global::CStrId& id, u32 flag, const base::global::CRntString& d, const base::global::CStrId& e, u32 f, void* g, f32 h);
s32 fn_7100dfd174(UnkGameManager* self, base::global::CRntString* name, base::global::CRntString* tag, bool flag, bool e, const UnkSaveGamePair_b54& extra);
UnkCamCtrl_ovb5* fn_7100df2404(UnkGameManager* manager, const base::global::CStrId& id);
base::global::CRntString fn_7100dfb330(UnkGameManager* self);
bool fn_7100dfc0c8(UnkGameManager* self, const base::UnkNamedEntry* a, const base::UnkNamedEntry* b, bool c, bool d, bool e, bool f, u32 slot, s32 mode);
bool fn_7100dfc344(UnkGameManager* manager, const char* const& a, const char* const& b, const base::global::CRntString& name, bool flag);
void fn_7100dfc638(UnkGameManager* self, CBlackboard* blackboard, const base::global::CRntString* name, const base::global::CRntString* tag);
s32 fn_7100dff1a8(UnkGameManager* self, const base::UnkNamedEntry* key, bool a, bool b);
UnkAbility* fn_7100df5928(UnkPlayer* self);
extern const u32 g_unk_7101648434[] __attribute__((visibility("hidden")));
bool fn_7100df59a8(UnkGameManager*);
extern u8 g_unk_71727be8a8[];
extern UnkGameManagerIdList g_unk_71727bebc0;
bool fn_7100deac24(UnkGameManager* self);
base::global::CRntString fn_7100df703c(u32 index);
s32 fn_7100df97b4(UnkGameManager* self, const base::global::CRntString& name, bool a, bool b);
const base::global::CRntString* fn_7100def670(UnkGameManager* self);  // The data root.
void fn_7100df9728(UnkGameManager* self);
void fn_7100def930(UnkGameManager* self, u32 flags);
void fn_7100e00b48(UnkGameManager* self);
s32 fn_7100dfecec(UnkGameManager* manager, s32 flag);
void fn_7100dfee18(UnkGameManager*);
bool fn_7100de9460(char* self, const base::UnkStrIdMember* key);
// Shuts the game manager's session down. All five calls pass false; the body never reads it.
void fn_7100e01164(UnkGameManager* self, bool flag);
// Runs fn_7100de9f78 on every entity of the list at +0x2690, empties it, then runs fn_7100232938 and
// fn_710023298c (virtual steps of the entity and its children) on those not flagged at +0x1b2.
void fn_7100dec088(UnkGameManager* self);
void fn_7100e02984(UnkGameManager* manager);
extern UnkResourceCache_ca4ec* g_unk_71727bed88;
void fn_7100df3418(UnkGameManager* manager, bool a, bool b, void* x3);
void fn_7100df2dd4(UnkGameManager* self, const base::global::CStrId& a, u8 b1, u8 b2, u8 b3, u8 b4, u8 b5, const base::global::CStrId& c, const base::global::CStrId& d, const UnkLuaVec3_b0164& v);
void fn_7100dec69c(UnkGameManager* self, f32 value, bool flag);
void fn_7100dff93c(UnkGameManager* manager);
void fn_7100dfef0c(UnkGameManager*);
void fn_7100e010a0(UnkGameManager* self, u32 value);
s32 fn_7100df71d4(UnkGameManager* manager, const base::global::CRntString& name);
struct UnkMgr_0xf18;
// Of the music manager's unit (2637), not this one.
void fn_7100fdd250(UnkMgr_0xf18* manager, u32 kind, f32 time);
void fn_7100dffe04(UnkGameManager* manager, s32 value);
void fn_7100e01fc8(UnkGameManager* self);
void* fn_7100dea8d0(UnkGameManager* manager, const char* name, void* char_class, bool flag);
bool fn_7100df34c8(UnkGameManager* self, void* a, void* b, void* c, void* d, bool e, bool f);
bool fn_7100df5b00(UnkGameManager* gm);
// Destroys the record of a profile operation (load, delete, save), which its callback gets.
struct UnkProfileOpResult;
void fn_7100de8ac4(UnkProfileOpResult* self);
struct UnkSmallFunction_b205;
UnkEnergy_b0164* fn_7100df55c8(UnkGameManager* self);
// Runs a callback over the manager's entities.
void fn_7100dec38c(UnkGameManager* self, UnkSmallFunction_b205* f, f32 dt, bool with_target, bool with_extra,
                   bool in_viewer);
void* fn_7100dec7a0(void* self);
// Whether the in-game mode is running and one of four buttons is held down.
bool fn_7100de4a60();
struct UnkResetManager_ldfe560;
// Resets the scenario state and loads the scenario the blackboard at `index` names, if any.
void fn_7100dfe560(UnkResetManager_ldfe560* self, u32 index);
struct PropertyBag;  // game/PropertyBag.h
// Calls the script function `name` with the arguments `fmt` describes, collecting what it returns in `results`;
// true when the call returned 1.
bool CallScriptFunctionByName(PropertyBag* results, const char* name, const char* fmt, ...);
bool fn_7100df2568(UnkGameManager* manager);
void fn_7100df6cd0(UnkGameManager* self, f32 a, f32 b);
UnkAbility* fn_7100df59cc(UnkPlayer* self);
