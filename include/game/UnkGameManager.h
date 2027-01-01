#pragma once

// The game manager singleton (reached through the GOT). Its accessors are the functions of the
// CGameManager unit (tools/tu_map.py puts fn_7100dec788, the player; fn_7100e033a8, the current
// main menu; fn_7100defcec, fn_7100defcd4, fn_7100deac84, fn_7100df5630, fn_7100de9540,
// fn_7100de94cc, fn_7100debbc8, fn_7100dffc58, fn_7100e03a78 ... in unit 2553, whose reflected
// classes are CGameManager::CTunableGameManager and its siblings), and the hand-written files
// pass it to them and read the members below. The pointer is at 0x7101d47310, after the string pools' holders
// (g_string_pool, g_file_path_pool). Only the members the hand-written files touch are spelled out; the names
// and the layout are placeholders. The object is 0x2b38 bytes (allocated in fn_7100adfb20 for the constructor
// fn_7100de4b98).
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The current CScenario (+0x608, created in fn_7100df0544): its +0x820 is the collision tracker that
// fn_7100d59994, fn_7100d5a304, fn_7100d5a930 and fn_7100d5abfc take (game_lo/fn_71008618cc, fn_7100863a8c).
struct UnkGameManagerSub_0x608 {
    u8 pad_0x0[0x820];
    void* field_0x820;
};

// The object behind +0x1af8: entries looked up by a u32 id (fn_7100ca719c, fn_7100ca7a64;
// game_s2/fn_71002b3828), with a flag at +0xdc that stops game_s7/fn_7100aaac80.
struct UnkGameManagerSub_0x1af8 {
    u8 pad_0x0[0xd0];
    void* field_0xd0;  // cleared by fn_7100cab1fc when it points at that object's +0x30
    u8 pad_0xd8[0x4];
    bool field_0xdc;
};

// Two arrays of string ids that share a count: the ids a lookup answers with and, at the same
// positions, the ids it matches (fn_7100dfbda4). The names are placeholders.
struct UnkGameManagerIdMap {
    base::global::CStrId* values;
    base::global::CStrId* keys;
    u32 count;

    // The answer for the first matching key, or values + count when there is none.
    base::global::CStrId* Find(const base::global::CStrId& id) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == id.data)
                return values + i;
        return values + count;
    }
};

// Objects found by an id (fn_7100deba8c): the id is the u64 at +0x30 of the key object each node
// holds, hashed as its two halves xor-ed and taken modulo `capacity`.
struct UnkGameManagerKey {
    u8 pad_0x0[0x30];
    u64 id;
};
struct UnkGameManagerNode {
    UnkGameManagerKey* key;
    void* value;
    u8 pad_0x10[0x10];
    UnkGameManagerNode* next;
};
struct UnkGameManagerHashMap {
    UnkGameManagerNode** buckets;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x38];
};
static_assert(sizeof(UnkGameManagerHashMap) == 0x48, "UnkGameManagerHashMap placeholder layout");

// A singly linked list of objects (+0x8 is the next link).
struct UnkGameManagerListNode {
    void* object;
    UnkGameManagerListNode* next;
};

// The weak handles of the objects registered under one id (0x28 bytes; fn_7100de9540 appends).
struct UnkGameManagerIdList {
    void** data;
    u32 count;
    u8 pad_0xc[0x1c];
};

// The lists by id, looked up as UnkGameManagerIdMap is.
struct UnkGameManagerIdLists {
    UnkGameManagerIdList* values;
    u64* keys;
    u32 count;

    // The list for the first matching key, or values + count when there is none.
    UnkGameManagerIdList* Find(const u64& id) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == id)
                return values + i;
        return values + count;
    }
};

class CCameraComponent;

namespace base::reflection {
struct ReflectedObject;
}

struct UnkGameManager {
    u8 pad_0x0[0x38];
    // An embedded object of unit 2592 (CPlayerInfo's by its reflection hint); its functions
    // (fn_7100f0e228, fn_7100f0e4cc, fn_7100f0e238, fn_7100f0d7b0 ...) take its address.
    u8 field_0x38[1];
    u8 pad_0x39[0x87];
    // A mode (1 or 2). For the objects fn_7100df5c38 accepts, fn_7100bc77ec compares it with a record's (when
    // that is not 0) if field_0xc8 or field_0x10c is set, and answers false when neither is.
    s32 field_0xc0;
    s32 field_0xc4;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
    u8 pad_0x10d[0x7b];
    // An embedded object of unit 2593 (CReserveTankInfo's, include/game/CReserveTankInfo.h); its
    // functions (fn_7100f10960, fn_7100f10bf4) take its address.
    u8 field_0x188[1];
    u8 pad_0x189[0x1f0 - 0x189];
    u8 field_0x1f0[1];
    u8 pad_0x1f1[0x498 - 0x1f1];
    // The current mode (fn_7100dee270 picks it); fn_7100b2de48 calls its vf_0x70, which flips a flag in the
    // in-game mode (fn_710118977c), unless its vf_0x68 says it is set.
    void* field_0x498;
    u8 pad_0x4a0[0x130];
    base::global::CRntString field_0x5d0;
    u8 pad_0x600[0x8];
    UnkGameManagerSub_0x608* field_0x608;
    base::global::CFilePathStrId field_0x610;  // a path (fn_7100e00b48)
    u8 pad_0x618[0x8];
    base::global::CRntString field_0x620;  // the root the level paths start with (fn_7100e01d98)
    u8 pad_0x650[0x7f0 - 0x650];
    base::global::CRntString field_0x7f0;
    // The profile blackboard (Lua's "ProfileBlackboard", fn_710109f390); it also has the archive flags
    // (fn_71009d2dc0).
    CBlackboard field_0x820;
    u8 pad_0x910[0x968 - 0x910];
    // The current game's blackboard ("current" in lua_bind::DeleteSection; fn_7101047208, fn_71010472e0,
    // fn_7101047270).
    CBlackboard field_0x968;
    u8 pad_0xa58[0xab0 - 0xa58];
    CBlackboard field_0xab0;
    u8 pad_0xba0[0xbf8 - 0xba0];
    u8 field_0xbf8[1];  // the save data's blackboard ("savedata" in lua_bind::DeleteSection), a CBlackboard
    u8 pad_0xbf9[0xd40 - 0xbf9];
    // A blackboard fn_710116c388 (CStartPointComponent's unit) writes a start point and position to; not
    // Lua's "checkpoint", which is +0xab0 (lua_bind::DeleteSection).
    CBlackboard field_0xd40;
    u8 pad_0xe30[0xe88 - 0xe30];
    base::global::CRntString field_0xe88;
    // The volatile blackboard (Lua's "VolatileBlackboard", fn_710109ff40: lua_bind::GetProp_caf7b0 and its
    // siblings).
    CBlackboard field_0xeb8;
    u8 pad_0xfa8[0x1000 - 0xfa8];
    UnkGameManagerIdMap field_0x1000;  // string ids replaced by others (fn_7100dfbda4)
    u8 pad_0x1018[0x28];
    u8 field_0x1040[1];  // an embedded screen fade (fn_7101053a98, fn_7101053a7c, fn_7101053a0c, fn_7101053850)
    u8 pad_0x1041[0xa67];
    bool field_0x1aa8;  // while set, unit 2734 pools no actors (fn_710119e4ec, fn_710119deb8)
    u8 pad_0x1aa9[0x47];
    bool field_0x1af0;
    u8 pad_0x1af1[0x7];
    UnkGameManagerSub_0x1af8* field_0x1af8;
    u8 pad_0x1b00[0x1da8 - 0x1b00];
    u8 field_0x1da8[1];
    u8 pad_0x1da9[0x20a8 - 0x1da9];
    // A callback set called with a position (fn_710056a010; CBombMovement and CGun call it,
    // CEventScenarioComponent registers with it).
    u8 field_0x20a8[1];
    u8 pad_0x20a9[0x7f];
    // +0x2128: a callback set CIngameMenu registers with (fn_7100b2f250); tutorials and boss defeats call it
    // with a message (fn_7100456b7c).
    u8 field_0x2128[1];
    u8 pad_0x2129[0x7f];
    // A callback set CPickableItemComponent registers with (fn_71009d0404); fn_7100dfd174 calls it with a
    // bool.
    u8 field_0x21a8[1];
    u8 pad_0x21a9[0x7f];
    // The CMinimapManager, built by fn_7100e8c114 in fn_7100deacd0 (fn_7100e9b464, fn_7100e9b1f8 and
    // fn_7100e9b4b0 are its unit's); its +0xd63f40 is a weak handle.
    void* field_0x2228;
    // An id: for a boss that of the actor its spawn point links at +0x60 (fn_71003ad8e4, fn_71003ae428,
    // fn_710074f6c4), "default" for an Emmy (fn_7100540430); emptied by CBossCameraCtrl (fn_710074f80c).
    base::global::CStrId field_0x2230;
    // An id fn_7100df5cec sets (fn_71003ad8e4 passes the boss definition's name, its +0x98); while it is not
    // empty fn_7100fce86c does nothing.
    base::global::CStrId field_0x2238;
    u8 pad_0x2240[0x18];
    // The weak handle (target at +0x10) of the GUI::CPopUpComposition, set by fn_7100e02c10; fn_7100b2de48
    // saves the composition's flag at +0xb5 and clears it.
    void* field_0x2258;
    u8 pad_0x2260[0x10];
    void* field_0x2270;  // the weak handle of the GUI::CTutorialComposition, set by fn_7100e03120
    u8 pad_0x2278[0xc];
    u32 field_0x2284;  // a stamp that caches compare against to see whether to rebuild (fn_71006f3494)
    u8 pad_0x2288[0x1b9];
    bool field_0x2441;
    u8 pad_0x2442[0x2];
    // The game time in seconds: fn_7100decdfc adds the time step to it; fn_7100a5ee80 compares sums of stored
    // times with it; fn_7101105990 copies it.
    f32 field_0x2444;
    u8 pad_0x2448[0x8];
    UnkGameManagerIdLists field_0x2450;  // objects by the id they register under (fn_7100de9540)
    u8 pad_0x2468[0x1a0];  // +0x24f8: a callback set CIngameMenu registers with (fn_7100b2f250)
    UnkGameManagerHashMap field_0x2608;  // objects by id (fn_7100deba8c)
    UnkGameManagerHashMap field_0x2650;  // more of them
    UnkGameManagerListNode* field_0x2698;  // more objects, each with its own string id at +0x30 (fn_7100deba8c)
    u8 pad_0x26a0[0xd8];
    // Objects waiting to leave the registries (fn_7100e02498 adds one, fn_7100decc8c hands each to
    // fn_7100dea304); fn_7100deba8c passes them over.
    UnkGameManagerListNode* field_0x2778;
    u8 pad_0x2780[0xc8];
    u8 field_0x2848[1];  // objects by character class kind, 0x100 bytes each (fn_7100d8ba60, fn_7100d8be38)
    u8 pad_0x2849[0x157];
    WeakHandle* field_0x29a0;
    u8 pad_0x29a8[0x18];
    u8 field_0x29c0;       // a flag that blocks fn_71002fe470
};
static_assert(__builtin_offsetof(UnkGameManager, field_0xc0) == 0xc0, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2444) == 0x2444, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x1f0) == 0x1f0, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x498) == 0x498, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x5d0) == 0x5d0, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x7f0) == 0x7f0, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0xab0) == 0xab0, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0xe88) == 0xe88, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x1000) == 0x1000, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x1040) == 0x1040, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x1af0) == 0x1af0, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x1af8) == 0x1af8, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x1da8) == 0x1da8, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2128) == 0x2128, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2238) == 0x2238, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2441) == 0x2441, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2450) == 0x2450, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2608) == 0x2608, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2650) == 0x2650, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2698) == 0x2698, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x2778) == 0x2778, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x29a0) == 0x29a0, "UnkGameManager placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager, field_0x29c0) == 0x29c0, "UnkGameManager placeholder layout");

extern UnkGameManager* g_unk_7101d47310;

// Maps `id` through field_0x1000: the id at the position of the first key equal to `id`, or `id`
// itself when no key is (src/game/CGameManager.cpp). Called with *g_unk_7101d47310, for example by
// lua_bind::GetScenarioBlackboardSectionID.
base::global::CStrId fn_7100dfbda4(UnkGameManager* self, const base::global::CStrId& id);

// Whether the object behind +0x498 is named "EDITOR"; false when there is none (src/game/CGameManager.cpp;
// called by fn_7100c79a80). It is the current mode, which fn_7100dee270 picks by name from the list at +0x478.
bool fn_7100deabe4(UnkGameManager* self);
// Whether `object` is the target (+0x10) of one of the four handles at +0x2998 (src/game/CGameManager.cpp).
bool fn_7100df5c38(UnkGameManager* self, const void* object);
// Whether that object is named "VIEWER" (src/game/CGameManager.cpp).
bool fn_7100deac04(UnkGameManager* self);
// Whether that object is named "INGAME" and its word at +0x260 is set (src/game/CGameManager.cpp).
bool fn_7100df5c94(UnkGameManager* self);

// The object fn_7100deac84 gives: the target of the reference at +0x2240, most likely the in-game
// menu (GUI::CIngameMenu's unit has fn_7100b30454, which takes it). Its +0x2d0 is an object of
// GUI::CHUD's unit (fn_71011e49fc takes it) whose flag at +0x236 pauses the minimap
// (fn_7100ea3f7c).
struct UnkIngameMenuHud {
    u8 pad_0x0[0x236];
    bool field_0x236;
};
struct UnkGuiDisplayObjectContainer;
struct UnkIngameMenu {
    u8 pad_0x0[0x2c0];
    UnkGuiDisplayObjectContainer* composition;  // the Samus menu's, built on first use
    u8 pad_0x2c8[0x8];
    UnkIngameMenuHud* field_0x2d0;
};
// The target of the reference at +0x2240 (its +0x10), or null when there is none. Not defined by
// hand.
UnkIngameMenu* fn_7100deac84(UnkGameManager* self);

// The entity with a camera component (CCameraComponent at +0x248) that fn_7100decab0 gives (also read by
// fn_7100e039e4); null when there is none.
struct UnkGameManagerCameraEntity {
    u8 pad_0x0[0x248];
    CCameraComponent* field_0x248;
};
UnkGameManagerCameraEntity* fn_7100decab0(UnkGameManager* self);

// Looks `*key` up in the current scenario's three arrays of groups (fn_7100e01680 looks up a start point by
// its name's hash); null when there is none.
void* fn_71011a3d74(UnkGameManagerSub_0x608* scenario, const u64* key);

// The pointer at +0x248 of the object fn_7100decab0 gives, or null when there is none
// (src/game/CGameManager.cpp).
CCameraComponent* fn_7100defcec(UnkGameManager* self);

// Finds the object `*id` names (-1 names none): in the two maps, else, when bit 2 of `*flags` is set, in
// the list at +0x2698. An object found in the maps is dropped for the fallback when it is on the list at
// +0x2778 (unless bit 3 is set). The fallback, with bit 1 set, is fn_71011a3d74 on +0x608; else null
// (src/game/CGameManager.cpp). The result's type is a guess.
base::reflection::ReflectedObject* fn_7100deba8c(UnkGameManager* self, const u64* id, const u32* flags);
// Registers `object` under the string id `id` (compared with the ids of the array at +0x2458): appends
// a weak handle to it (the one its vf_0x28 slot gives, created on first use) to the matching entry of
// the array at +0x2450. The components pass themselves
// (src/game/UnkTU2553/UnkTU2553_Register_lde9540.cpp).
void fn_7100de9540(UnkGameManager* manager, const base::global::CStrId& id, UnkWeakTarget* object);
// The list of the objects registered under `*id`, or an empty one when no object is
// (src/game/CGameManager.cpp).
UnkGameManagerIdList* fn_7100de94cc(UnkGameManager* self, const u64* id);

// Whether the archive of `scenario` is locked: its element of the "ArchivesLocked" list in the manager's
// second blackboard, true when the list has none
// (src/game/CPickableItemComponent/CPickableItemComponent_ArchiveLocked_l9d2dc0.cpp).
bool fn_71009d2dc0(const base::global::CStrId& scenario);
