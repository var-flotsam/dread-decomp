// Unit 2553 (CGameManager::CTunableGameManager): resets the game manager's scenario state: detaches the handles'
// objects from the scenario, restarts the music, resets the player info and, when the blackboard at the given
// index has the game section, reads three strings from it and loads that scenario. Names and layouts are
// placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"
#include "../../../src/game_aca57c/UnkBufferString.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkEntityGuarded;
struct UnkPlayerInfo_lf0bf10;
void fn_7100d7b238(UnkEntityGuarded* self, void* a);
void fn_7100f0bf10(UnkPlayerInfo_lf0bf10* self);
void fn_7100df2b68(void* self);
void fn_7100dff948(void* manager, u32 index);
void fn_71007c5b1c();

struct UnkBlackboardSlot_ldfe560 {
    CBlackboard blackboard;
    u8 pad_0xf0[0x58];
};
static_assert(sizeof(UnkBlackboardSlot_ldfe560) == 0x148, "layout");

struct UnkHandle_ldfe560 {
    u8 pad_0x0[0x10];
    UnkEntityGuarded* target;
};

struct UnkResetManager_ldfe560 {
    u8 pad_0x0[0x38];
    char field_0x38[1];
    u8 pad_0x39[0x608 - 0x39];
    UnkGameManagerSub_0x608* field_0x608;
    u8 pad_0x610[0x968 - 0x610];
    UnkBlackboardSlot_ldfe560 slots[21];  // 0x968
    u8 pad_0x2450[0x2478 - 0x2450];
    u8 field_0x2478[8];
    u8 pad_0x2480[0x2998 - 0x2480];
    UnkHandle_ldfe560* field_0x2998;
    UnkHandle_ldfe560* field_0x29a0;
    UnkHandle_ldfe560* field_0x29a8;
    UnkHandle_ldfe560* field_0x29b0;
    UnkHandle_ldfe560* field_0x29b8;
};
static_assert(__builtin_offsetof(UnkResetManager_ldfe560, slots) == 0x968, "layout");
static_assert(__builtin_offsetof(UnkResetManager_ldfe560, field_0x29b8) == 0x29b8, "layout");

static inline UnkEntityGuarded* TargetOf(UnkHandle_ldfe560* handle) {
    return handle ? handle->target : nullptr;
}

static inline UnkMgr_0xf18* MusicManager() {
    UnkMgr_0xf18* manager = g_unk_71726bc560;
    if (!manager) {
        manager = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(manager);
        g_unk_71726bc560 = manager;
    }
    return manager;
}

// Reads the string the property `def` names in the blackboard section `section` into `out`.
static inline bool ReadString_ldfe560(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                      CRntString* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        return fn_7100395c38(s, &qid.id, out);
    return false;
}

void fn_7100dfe560(UnkGameManager* manager, u32 index) {
    auto* self = reinterpret_cast<UnkResetManager_ldfe560*>(manager);
    fn_7100dff948(self, index);
    fn_7100df31b8(manager, false, true, 1, CStrId::Empty(), false);
    if (self->field_0x608) {
        if (self->field_0x2998 && self->field_0x2998->target)
            fn_71011a2a24(self->field_0x608, self->field_0x2998->target);
        if (self->field_0x29a0 && self->field_0x29a0->target)
            fn_71011a2a24(self->field_0x608, self->field_0x29a0->target);
    }
    fn_7100fdbd84(MusicManager(), 0);
    fn_7100fdb9e0(MusicManager(), 1, 0, -1.0f, 0.5f);

    CBlackboard* first = &self->slots[0].blackboard;
    CBlackboard* chosen = &self->slots[index].blackboard;
    UnkEntityGuarded* a = TargetOf(self->field_0x29b8);
    UnkEntityGuarded* c = a == TargetOf(self->field_0x2998) ? TargetOf(self->field_0x29a0) : TargetOf(self->field_0x2998);
    if (a)
        fn_7100d7b238(a, first);
    if (c)
        fn_7100d7b238(c, first);
    fn_7100f0bf10(reinterpret_cast<UnkPlayerInfo_lf0bf10*>(self->field_0x38));
    bool on = true;
    fn_71000303c0(reinterpret_cast<base::DeferredSet<base::DeferredCallback<bool>>*>(self->field_0x2478), &on);
    fn_71007c5b1c();

    if (!fn_7101047208(chosen, GameManagerIdTable().field_0x1148))
        return;
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> scenario(g_empty_text);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> spawn(g_empty_text);
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> target(g_empty_text);
    CStrId section = GameManagerIdTable().field_0x1bd0;
    bool ok = section.data->Key() != ~0ull && ReadString_ldfe560(chosen, section, g_unk_71727599d0, scenario.Str()) &&
              ReadString_ldfe560(chosen, section, g_unk_7172759a10, spawn.Str()) &&
              ReadString_ldfe560(chosen, section, g_unk_7172759a50, target.Str());
    fn_7100df2b68(self);
    if (ok)
        fn_7100df28d0(manager, *scenario.Str(), *spawn.Str(), *target.Str(), CStrId::Empty(), 1, CRntString(g_empty_text),
                      CStrId::Empty(), 0, nullptr, 0.0f);
}
