// Unit 2666 Lua bindings: each reads its arguments from the script stack (fn_71010c0270) and forwards them to
// the game manager, the render manager, the sound manager or a script manager; most find an object by the
// hash of a name argument (fn_7100deba8c) or build a string key or id from it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/UnkNamedRegistry.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CCollisionMaterialCacheComponent.h"
#include "game/CDrop.h"
#include "game/CFXComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CSpawnGroupComponent.h"
#include "game/CThermalReactionComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2669.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU315.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct lua_State;

inline void* FindByName_b0158(UnkGameManager* manager, const char* name) {
    u32 flags_value = g_unk_71727bebb8;
    u64 key = StringCrc64(name, strlen(name));
    alignas(8) u32 flags = flags_value;
    return fn_7100deba8c(manager, &key, &flags);
}

struct UnkEntityState;

namespace lua_bind {
s32 EnableEntity(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    if (!object)
        return 1;
    fn_7100232864(static_cast<UnkEntityState*>(object), true);
    return 0;
}

s32 DisableEntity(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    if (!object)
        return 1;
    fn_7100232864(static_cast<UnkEntityState*>(object), false);
    return 0;
}

s32 Exists(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    return fn_71010c0b40(L, "b", object != nullptr);
}
}  // namespace lua_bind

struct UnkVtable_b0158 {
    void (*slots[0x80])(void* self);
};
struct UnkVirtual_b0158 {
    UnkVtable_b0158* vtable;
};

namespace lua_bind {
s32 DeleteEntity(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    if (!object)
        return 1;
    static_cast<UnkVirtual_b0158*>(object)->vtable->slots[0xe0 / 8](object);
    return 0;
}
}  // namespace lua_bind

struct UnkWeakTarget;
struct UnkThermalComponent_ovb0097;
struct UnkStruct_710024fa0c;
void fn_710111b634(void* p);

namespace lua_bind {
s32 OnTeleportApproached(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        void* object = FindByName_b0158(g_unk_7101d47310, name);
        if (object) {
            if (UnkThermalComponent_ovb0097* target = fn_7100a2933c(static_cast<UnkWeakTarget*>(object)))
                reinterpret_cast<UnkVirtual_b0158*>(target)->vtable->slots[0x190 / 8](target);
        }
    }
    return 0;
}

s32 DisableSpawnGroup(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    if (!object)
        return 1;
    if (void* target = fn_71007c04f0(object)) {
        fn_7101119a50(target);
        return 0;
    }
    return 1;
}

s32 ResetSpawnGroup(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    if (!object)
        return 1;
    if (void* target = fn_71007c04f0(object)) {
        fn_710111b634(target);
        return 0;
    }
    return 1;
}

s32 PrintAnims(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        void* object = FindByName_b0158(g_unk_7101d47310, name);
        if (object) {
            if (void* target = fn_71007e4924(object))
                GetDefaultAllocator();
        }
    }
    return 0;
}

s32 SetActorSelectedFXEnabled(lua_State* L) {
    const char* name;
    bool flag;
    if (fn_71010c0270(L, "sb", &name, &flag)) {
        void* object = FindByName_b0158(g_unk_7101d47310, name);
        if (object) {
            if (void* target = fn_7100798eec(object))
                fn_7101152008(target, flag);
        }
    }
    return 0;
}
}  // namespace lua_bind

struct UnkFlagTarget_b0158 {
    u8 pad_0x0[0x13f];
    bool field_0x13f;
};

namespace lua_bind {
s32 DesaturateSpawnGroup(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    if (!object)
        return 1;
    if (UnkFlagTarget_b0158* target = static_cast<UnkFlagTarget_b0158*>(fn_71007c04f0(object))) {
        target->field_0x13f = false;
        return 0;
    }
    return 1;
}

s32 SaturateSpawnGroup(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    void* object = FindByName_b0158(g_unk_7101d47310, name);
    if (!object)
        return 1;
    if (UnkFlagTarget_b0158* target = static_cast<UnkFlagTarget_b0158*>(fn_71007c04f0(object))) {
        target->field_0x13f = true;
        return 0;
    }
    return 1;
}
}  // namespace lua_bind

struct UnkUserDataOwner;

bool fn_7101203760(UnkUserDataOwner* self);
bool fn_7100dfe364(UnkGameManager* self);

namespace lua_bind {
s32 IsSaveDataBusy(lua_State* L) {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    bool value = true;
    if (!fn_7101203760(owner))
        value = fn_7100dfe364(g_unk_7101d47310);
    return fn_71010c0b40(L, "b", value);
}
}  // namespace lua_bind

struct UnkIngameGui_b0158 {
    u8 pad_0x0[0xb8];
    CRntString field_0xb8;
};

namespace lua_bind {
s32 SetIngameMenuNextGUIPath(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkIngameGui_b0158* gui = reinterpret_cast<UnkIngameGui_b0158*>(fn_7100deab70(manager, CRntString("INGAME")));
        if (gui) {
            CRntString value(name);
            CRntString_Assign(&gui->field_0xb8, &value);
        }
    }
    return 0;
}

s32 LoadGameFromAssets(lua_State* L) {
    const char* name;
    bool value = false;
    if (fn_71010c0270(L, "s", &name)) {
        UnkGameManager* manager = g_unk_7101d47310;
        base::UnkNamedEntry key;
        CRntString_ConstructFromCString(&key, name);
        value = fn_7100dff1a8(manager, &key, true, true) == 0;
        CRntString_Destroy(reinterpret_cast<CRntString*>(&key));
    }
    return fn_71010c0b40(L, "b", value);
}

s32 SaveGameToSnapshot(lua_State* L) {
    const char* name;
    bool value = false;
    if (fn_71010c0270(L, "s", &name) && fn_7100dfbe3c(g_unk_7101d47310)) {
        UnkGameManager* manager = g_unk_7101d47310;
        base::UnkNamedEntry key;
        CRntString_ConstructFromCString(&key, name);
        auto check = reinterpret_cast<bool (*)(UnkGameManager*, const base::UnkNamedEntry*)>(fn_7100dfbe78);
        value = check(manager, &key);
        CRntString_Destroy(reinterpret_cast<CRntString*>(&key));
    }
    return fn_71010c0b40(L, "b", value);
}

s32 LoadProfile(lua_State* L) {
    const char* name;
    bool flag;
    s32 result = 5;
    if (fn_71010c0270(L, "sb", &name, &flag)) {
        UnkGameManager* manager = g_unk_7101d47310;
        base::UnkNamedEntry key;
        CRntString_ConstructFromCString(&key, name);
        result = fn_7100df78cc(manager, *reinterpret_cast<const CRntString*>(&key), flag, false);
        CRntString_Destroy(reinterpret_cast<CRntString*>(&key));
    }
    return fn_71010c0b40(L, "i", result);
}

s32 GetProfileDescription(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    UnkGameManager* manager = g_unk_7101d47310;
    union Slot {
        Slot() {}
        ~Slot() {}
        CRntString string;
    } result;
    base::UnkNamedEntry key;
    CRntString_ConstructFromCString(&key, name);
    auto lookup = reinterpret_cast<CRntString (*)(UnkGameManager*, const base::UnkNamedEntry*)>(fn_7100dfb330);
    new (&result.string) CRntString(lookup(manager, &key));
    CRntString_Destroy(reinterpret_cast<CRntString*>(&key));
    const char* text = result.string.data ? result.string.data : g_empty_text;
    s32 ret = fn_71010c0b40(L, "s", text);
    CRntString_Destroy(&result.string);
    return ret;
}
}  // namespace lua_bind

struct UnkSoundMgr;
struct UnkPathNode_CEntity_2;

void fn_7100df21e8(UnkGameManager* self, CStrId* id);

namespace lua_bind {
s32 SetCameraEnemy(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        UnkGameManager* manager = g_unk_7101d47310;
        CStrId id(name, true);
        fn_7100df5cec(manager, &id);
    }
    return 0;
}

s32 StopCameraFXPreset(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        UnkGameManager* manager = g_unk_7101d47310;
        CStrId id(name, true);
        fn_7100e03a78(manager, &id);
    }
    return 0;
}

s32 DeleteLogicCamera(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name) == 1) {
        UnkGameManager* manager = g_unk_7101d47310;
        CStrId id(name, true);
        fn_7100df21e8(manager, &id);
    }
    return 0;
}

s32 PreloadSound(lua_State* L) {
    const char* name;
    if (fn_71010c0270(L, "s", &name)) {
        UnkSoundMgr* sound = g_unk_7101d4d820;
        CFilePathStrId id(name, true);
        fn_710010808c(sound, reinterpret_cast<UnkPathNode_CEntity_2*>(&id));
    }
    return 0;
}
}  // namespace lua_bind

struct UnkScriptManager_ovb0085;

bool fn_7100219c7c(UnkRenderManager* self, u64 layer, bool arg);

namespace lua_bind {
s32 SetSceneGroupEnabledByName(lua_State* L) {
    const char* name;
    bool enable;
    if (fn_71010c0270(L, "sb", &name, &enable)) {
        auto show = reinterpret_cast<u32 (*)(UnkRenderManager*, bool, u64, u32, bool)>(fn_7100219c6c);
        while (show(g_unk_7101d47300, enable, StringCrc64(name, strlen(name)), 0, false) == 2) {
        }
    }
    return 0;
}

s32 HideScenarioItemByName(lua_State* L) {
    const char* name;
    bool enable;
    bool flag = true;
    if (fn_71010c0270(L, "sb|b", &name, &enable, &flag)) {
        UnkRenderManager* manager = g_unk_7101d47300;
        bool value = enable;
        fn_7100219c5c(manager, value, reinterpret_cast<void*>(StringCrc64(name, strlen(name))), 0, flag);
    }
    return 0;
}

s32 GetSceneGroupEnabledByName(lua_State* L) {
    const char* name;
    bool result = false;
    if (fn_71010c0270(L, "s", &name, &result)) {
        UnkRenderManager* manager = g_unk_7101d47300;
        result = fn_7100219c7c(manager, StringCrc64(name, strlen(name)), false);
    }
    return fn_71010c0b40(L, "b", result);
}
}  // namespace lua_bind

u32 fn_710109e1ac(UnkScriptManager_ovb0085* self, const base::UnkNamedEntry* key, bool, bool flag);

namespace lua_bind {
s32 ImportLibrary(lua_State* L) {
    bool flag = true;
    const char* name;
    if (fn_71010c0270(L, "s|b", &name, &flag)) {
        UnkScriptManager_ovb0085* manager = g_unk_71727bed90;
        if (!manager) {
            manager = static_cast<UnkScriptManager_ovb0085*>(AllocateObject(0x88, 0x3f));
            fn_710109d810(manager);
            g_unk_71727bed90 = manager;
        }
        base::UnkNamedEntry key;
        CRntString_ConstructFromCString(&key, name);
        fn_710109e1ac(manager, &key, 0, flag);
        CRntString_Destroy(reinterpret_cast<CRntString*>(&key));
    }
    return 0;
}
}  // namespace lua_bind

struct UnkSettings_b0158 {
    void* field_0x0 = nullptr;
    void* field_0x8 = nullptr;
    u64 field_0x10 = 0;
    u64 field_0x18 = 0xf;
    base::IAllocator* field_0x20;
    u64 field_0x28;
};

namespace lua_bind {
s32 SetSendReports(lua_State* L) {
    bool flag = true;
    if (fn_71010c0270(L, "b", &flag)) {
        UnkSettings_b0158* settings = g_unk_71726bc568;
        if (!settings) {
            settings = static_cast<UnkSettings_b0158*>(AllocateObject(0x30, 0x3f));
            new (settings) UnkSettings_b0158;
            *reinterpret_cast<u32*>(&settings->field_0x10) = 10;
            reinterpret_cast<u8*>(settings)[0x14] = 1;
            settings->field_0x20 = nullptr;
            settings->field_0x28 = 0;
            settings->field_0x20 = GetDefaultAllocator();
            reinterpret_cast<u8*>(settings)[0x28] = 1;
            g_unk_71726bc568 = settings;
        }
        reinterpret_cast<u8*>(settings)[0x28] = flag;
    }
    return 0;
}
}  // namespace lua_bind

struct UnkInventory;
struct UnkPlayer;

struct UnkSuitPlayer_b0158 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

static inline f64 ItemAmount_b0158(UnkPropertyEx<>& item) {
    f64 amount = 0.0;
    if (UnkSuitPlayer_b0158* player = reinterpret_cast<UnkSuitPlayer_b0158*>(fn_7100dec788(g_unk_7101d47310))) {
        if (UnkInventory* inventory = player->inventory) {
            CGameBBPropID& qid = ItemQualifiedId(item);
            if (qid.id.data == &g_string_pool->empty)
                fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
            amount = fn_7101142928(inventory, qid);
        }
    }
    return amount;
}

namespace lua_bind {
s32 GetVariaSuitOn(lua_State* L) {
    return fn_71010c0b40(L, "f", ItemAmount_b0158(g_unk_717275a498));
}

s32 GetGravitySuitOn(lua_State* L) {
    return fn_71010c0b40(L, "f", ItemAmount_b0158(g_unk_717275a458));
}

s32 GetHyperSuitOn(lua_State* L) {
    return fn_71010c0b40(L, "f", ItemAmount_b0158(g_unk_717275a418));
}
}  // namespace lua_bind
