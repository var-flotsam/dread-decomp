// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's set-up, leave and quit steps, its quit prompt, its
// highlight, and the helpers beside them (saved rumble setting, GUI packs, whether the menu may open, adding an
// object to the GUI root), with the unit's statics they share. Names and layouts are placeholders.
#include <new>

#include "../../game_s7/PropertyBagS7.h"
#include "../../game_s7/UnkGuiS7.h"
#include "base/UnkAtExit.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "engine/scene/UnkToggle.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CInputComponent.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkModeFlags.h"
#include "game/UnkMusicMode.h"
#include "game/UnkObj_71011a50cc.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU223.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2538.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2572.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2725.h"
#include "game/UnkTU2726.h"
#include "game/UnkTU2728.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2737.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU287.h"
#include "game/UnkTU315.h"
#include "game/UnkTU39.h"
#include "game/UnkTU441.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "game/nn/time.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::input::UnkRumbleManager;

struct UnkCamComp7_ovb5;
struct UnkGuiComposition_ovb0090;
struct UnkMapCallback_ovb0090;
struct UnkMinimapVec3;
struct UnkResourceGroup;
struct UnkRush_b0195;
struct UnkSoundMgr;
struct UnkStruct_710020a5a0;
struct UnkStruct_71011ebdb4;
struct UnkUserDataOwner;

// The in-game menu (the members its leave and highlight steps touch).
struct UnkIngameMenu_ovb0168 {
    u8 pad_0x0[0x48];
    void (*field_0x48)();
    u8 pad_0x50[0x100 - 0x50];
    WeakHandle* field_0x100;  // the highlighted object's handle
    u8 pad_0x108[0xc8];
    u8 field_0x1d0[8];
};
static_assert(__builtin_offsetof(UnkIngameMenu_ovb0168, field_0x1d0) == 0x1d0, "layout");

struct UnkColorStore_l1898b4 {
    f32 r, g, b, a;
};
struct UnkColor4_l1898b4 {
    f32 r, g, b, a;
    UnkColor4_l1898b4(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};
extern UnkColorStore_l1898b4 g_unk_710164d1cc;

struct UnkMenuLabelView_l187000 {
    u8 pad_0x0[0x13c];
    s32 color;  // 0x13c
    u8 pad_0x140[0x46];
    bool field_0x186;
    u8 pad_0x187[0x2f8 - 0x187];
    u32 field_0x2f8;
};

struct UnkNamedObject_ovb0168 {
    UnkGuiDisplayObject* Object() { return reinterpret_cast<UnkGuiDisplayObject*>(this); }
    u8 pad_0x0[0x130];
    CStrId id;  // 0x130
    u8 pad_0x138[0x4c];
    bool field_0x184;
    u8 pad_0x185[0x2];
    bool field_0x187;
    bool field_0x188;
};

struct UnkPromptHolder_l1898b4 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObjectContainer* prompt;  // 0x10
};

// The game manager (the members the unit's menu steps touch).
struct UnkGame_l1898b4 {
    u8 pad_0x0[0x600];
    u32 field_0x600;
    u8 pad_0x604[0x2258 - 0x604];
    UnkPromptHolder_l1898b4* holder;  // 0x2258
};
static_assert(__builtin_offsetof(UnkGame_l1898b4, holder) == 0x2258, "layout");

struct UnkPromptCallback_l1898b4 {
    void* owner;
    char* (*fn)(char*);
};

struct UnkModes_l1898b4 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
    u8 pad_0xb9;
    bool field_0xba;
    bool field_0xbb;
};

struct UnkSceneState_l1898b4 {
    u8 pad_0x0[0x11c];
    f32 field_0x11c;
};

struct UnkMenuFlag_ovb0168 {
    u8 pad_0x0[0x50];
    u8 field_0x50;
};

struct UnkPlayerSub_ovb0168 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkPlayerInfo_ovb0168 {
    u8 pad_0x0[0x1c0];
    UnkPlayerSub_ovb0168* field_0x1c0;
    u8 pad_0x1c8[0x10];
    void* field_0x1d8;
};

struct UnkHostState_ovb0168 {
    u8 pad_0x0[0xb14];
    u8 field_0xb14;
};

struct UnkGuardedId_ovb0168 {
    CStrId id;
    u64 guard;
};
extern UnkGuardedId_ovb0168 g_unk_7172a0b900 __attribute__((visibility("hidden")));
extern CRntString g_unk_7172a0b978 __attribute__((visibility("hidden")));

// The language the items were made for.
extern s32 g_unk_7101cb51b0 __attribute__((visibility("hidden")));

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);
// Returns a flag: the caller tests it as a bool (the lifted scaffolding gives it a u32 result).
bool fn_7100dcc0c8(char* p0, u32 p1);
void fn_7100df6c48(UnkGameManager* manager);
void fn_7100df6c6c(UnkGameManager* self);
void fn_7100defe10(UnkGameManager* self);
void fn_7100ecb00c(UnkResourceGroup* self);
void fn_71010e21f0(char* p0);
void fn_7101187644(char* self);
void fn_7101187c30();
void fn_710118aabc(UnkIngameMenu_ovb0168* self);
void fn_710118f948(char* p0, char* p1, u32 p2);
void fn_710118f9b8(void* list, UnkIngameMenu_ovb0168** self);
char* fn_710118fd20(char* p0);
char* fn_710118fd24(char* p0);
char* fn_710118fd28(char* p0);
char* fn_710118fd2c(char* p0);
void fn_7101198654(void* manager);
bool fn_7101198674(void* manager);
void fn_71011a5648(UnkObj_71011a50cc* self);

// The unit's own statics (the last ids its initialiser fn_710118fe30 builds, in its order): the prompts' text ids,
// the game over pictures by language, the two labels and the two render items. The compiler merges them into one
// block, so their order and number place the labels.
static CStrId s_prompt_text asm("g_unk_7172a0b870")(" ", true);
static CStrId s_back_death_text asm("g_unk_7172a0b878")("#GUI_B_BACK_DEATH", true);
static CStrId s_accept_death_text asm("g_unk_7172a0b880")("#GUI_A_ACCEPT_DEATH", true);
static CStrId s_restart_text asm("g_unk_7172a0b888")("#GUI_BOSSRUSH_A_RESTART", true);
static CStrId s_back_text asm("g_unk_7172a0b890")("#GUI_B_BACK", true);
static CStrId s_accept_text asm("g_unk_7172a0b898")("#GUI_A_ACCEPT", true);
static CFilePathStrId s_game_over asm("g_unk_7172a0b8a0")("system/engine/textures/localized/default/gameover.bctex",
                                                          true);
static CFilePathStrId s_game_over_sp asm("g_unk_7172a0b8a8")("system/engine/textures/localized/sp/gameover.bctex", true);
static CFilePathStrId s_game_over_fr asm("g_unk_7172a0b8b0")("system/engine/textures/localized/fr/gameover.bctex", true);
static CFilePathStrId s_game_over_ru asm("g_unk_7172a0b8b8")("system/engine/textures/localized/ru/gameover.bctex", true);
static CFilePathStrId s_escape asm("g_unk_7172a0b8c0")(
    "system/engine/textures/localized/default/escape_gameover.bctex", true);
static CFilePathStrId s_escape_sp asm("g_unk_7172a0b8c8")("system/engine/textures/localized/sp/escape_gameover.bctex",
                                                          true);
static CFilePathStrId s_escape_fr asm("g_unk_7172a0b8d0")("system/engine/textures/localized/fr/escape_gameover.bctex",
                                                          true);
static CFilePathStrId s_escape_ru asm("g_unk_7172a0b8d8")("system/engine/textures/localized/ru/escape_gameover.bctex",
                                                          true);
static UnkGuiDisplayObject* s_continue_label asm("g_unk_7172a0b8e0");
static UnkGuiDisplayObject* s_quit_label asm("g_unk_7172a0b8e8");
static UnkMenuItem_l187f44* s_items[2] asm("unk_7172a0b8f0");
// The same two items under the name the unit's other sources (its destructor, the code that makes the items) reach
// them by, until those are in this file too.
extern UnkMenuItem_l187f44* g_unk_7172a0b8f0[2] __attribute__((alias("unk_7172a0b8f0"), visibility("hidden")));

static inline UnkLanguage* Language_l186a80() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

static inline UnkMenuItem_l187f44* CreateItem_l186a80(const CFilePathStrId* path) {
    UnkRenderManager* manager = g_unk_7101d47300;
    UnkQuadNode_ovb0259* created = nullptr;
    fn_710035d9e0(manager->field_0x218, path, &created, &g_empty_str_id);
    fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(created), 2);
    return reinterpret_cast<UnkMenuItem_l187f44*>(created);
}

static inline void CreateItems_l186a80(const CFilePathStrId* game_over, const CFilePathStrId* escape) {
    s_items[0] = CreateItem_l186a80(game_over);
    s_items[1] = CreateItem_l186a80(escape);
}

// Hides an item and places it.
static inline void PlaceItem_l186a80(UnkMenuItem_l187f44*& item, const base::math::CVector2D* scale) {
    fn_710020ac34(&item->toggle, false);
    fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(&item->toggle), scale);
    fn_710020ad90(&item->toggle, -2004);
    base::math::Vector3 position(0.0f, -0.25f, 0.0f);
    fn_710020a4c4(&item->toggle, reinterpret_cast<const UnkMinimapVec3&>(position));
    fn_710019c564(item->holder->camera, 1.0f, 1.0f, 1.0f, 0.0f);
}

// Creates the two render items from the pictures of the current language, hidden.
void fn_7101186a80() {
    g_unk_7101cb51b0 = fn_710119c9f4(Language_l186a80());
    switch (g_unk_7101cb51b0) {
    case 2:
    case 8:
        CreateItems_l186a80(&s_game_over_sp, &s_escape_sp);
        break;
    case 9:
        CreateItems_l186a80(&s_game_over_fr, &s_escape_fr);
        break;
    case 14:
        CreateItems_l186a80(&s_game_over_ru, &s_escape_ru);
        break;
    default:
        CreateItems_l186a80(&s_game_over, &s_escape);
        break;
    }

    base::math::CVector2D scale = {0.64f, 0.16f};
    PlaceItem_l186a80(s_items[0], &scale);
    PlaceItem_l186a80(s_items[1], &scale);
}

static inline void AddLabel_l187000(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

// Sets the menu up. Unless started in the editor, builds the "GameOverContinue" and "GameOverQuit" labels and adds
// them to the GUI menu.
void fn_7101187000(char* self, const CRntString* mode) {
    fn_7100218a1c(g_unk_7101d47300, false);
    fn_7100218b68(g_unk_7101d47300, 1);
    fn_7100df6c6c(g_unk_7101d47310);
    reinterpret_cast<void (*)(char*, const CRntString*)>(fn_71011867ec)(self, mode);
    if (!g_unk_7101d47340) {
        UnkSoundHolder* holder = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    {
        CStrId ingame("Ingame", true);
    }
    fn_71011b3768(g_unk_717271e8f8);
    if (CRntString_EqualsCString(mode, "EDITOR"))
        return;
    if (CRntString_EqualsCString(mode, "LOADING")) {
        void* camera = fn_7100defcec(g_unk_7101d47310);
        if (camera) {
            fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(camera), true);
            fn_71010e21f0(static_cast<char*>(camera));
            fn_71010e51e4(reinterpret_cast<UnkCamComp7_ovb5*>(camera));
        }
    }
    fn_7100df5e50(g_unk_7101d47310, "MainCamera");
    fn_7101187644(self);
    fn_7101187c30();
    fn_71011995c0(g_unk_7101d47330, {self, reinterpret_cast<void (*)()>(fn_710118f948)});
    g_unk_7172a0b7f8 = g_unk_710164d1cc;

    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id("GameOverContinue", true);
            auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label)
                AddLabel_l187000(root, label, id);
            s_continue_label = label;
        }
        fn_71011d0088(s_continue_label, true);
        fn_71011eec50(s_continue_label, 1.0f);
        {
            UnkGuiDisplayObject* label = s_continue_label;
            CStrId font("digital_medium", true);
            CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
        }
        fn_71011ed018(static_cast<UnkGuiLabel*>(s_continue_label), 1);
        fn_71011ed084(s_continue_label, 1);
        fn_71011d968c(g_unk_717271e8f8->menu, s_continue_label);
        fn_71011ecfbc(static_cast<UnkGuiLabel*>(s_continue_label),
                      reinterpret_cast<const char32_t*>(&s_accept_death_text));
        fn_71011cdce8(s_continue_label, false);
        fn_71011cdc30(s_continue_label, false);
        auto* view = reinterpret_cast<UnkMenuLabelView_l187000*>(s_continue_label);
        view->color = -0x7d4;
        view->field_0x186 = true;
        base::math::CVector2D position;
        position.x = 0.0f;
        position.y = 0.0f;
        fn_71011cde64(s_continue_label, &position, 1, 1);
        fn_71011cde44(s_continue_label, 2);
        s_continue_label->vf_0xa0();
        reinterpret_cast<UnkMenuLabelView_l187000*>(s_continue_label)->field_0x2f8 = 3;
    }

    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id("GameOverQuit", true);
            auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label)
                AddLabel_l187000(root, label, id);
            s_quit_label = label;
        }
        fn_71011d0088(s_quit_label, true);
        fn_71011eec50(s_quit_label, 1.0f);
        {
            UnkGuiDisplayObject* label = s_quit_label;
            CStrId font("digital_medium", true);
            CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
        }
        fn_71011ed018(static_cast<UnkGuiLabel*>(s_quit_label), 1);
        fn_71011ed084(s_quit_label, 1);
        fn_71011d968c(g_unk_717271e8f8->menu, s_quit_label);
        fn_71011ecfbc(static_cast<UnkGuiLabel*>(s_quit_label), reinterpret_cast<const char32_t*>(&s_back_death_text));
        fn_71011cdce8(s_quit_label, false);
        fn_71011cdc30(s_quit_label, false);
        auto* view = reinterpret_cast<UnkMenuLabelView_l187000*>(s_quit_label);
        view->color = -0x7d4;
        view->field_0x186 = true;
        base::math::CVector2D position;
        position.x = 0.0f;
        position.y = 0.06f;
        fn_71011cde64(s_quit_label, &position, 1, 1);
        fn_71011cde44(s_quit_label, 2);
        s_quit_label->vf_0xa0();
        reinterpret_cast<UnkMenuLabelView_l187000*>(s_quit_label)->field_0x2f8 = 3;
    }
}

// Applies the saved rumble setting, if the user data holds one.
void fn_7101187c30() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    CBlackboard* blackboard = fn_710120384c(owner);
    bool known;
    {
        CStrId section("USER_DATA", true);
        CStrId name("RumbleTunable", true);
        known = fn_71010474f4(blackboard, section, name);
    }
    if (!known)
        return;
    bool enabled = true;
    {
        CStrId section("USER_DATA", true);
        CStrId name("RumbleTunable", true);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
            fn_710006d11c(s, &name, &enabled);
    }
    UnkRumbleManager* manager = g_unk_7101d47348;
    if (!manager) {
        manager = static_cast<UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(manager);
        g_unk_7101d47348 = manager;
    }
    fn_7100074e3c(manager, enabled);
}

// Mounts the in-game and GUI packs.
void fn_7101187e2c() {
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    {
        CFilePathStrId path("packs/gui/ingame.pkg", true);
        fn_710008987c(device, &path, 0);
    }
    UnkSoundMgr* sound = g_unk_7101d4d820;
    {
        CFilePathStrId path("packs/gui/gui.pkg", true);
        fn_7100108c94(sound, &path);
    }
}

struct UnkZero_l18cdfc {
    u32 value;
    UnkZero_l18cdfc() : value(0) {}
};

// Every rumble channel: the complement of a zero, limited to five bits.
inline const UnkZero_l18cdfc& RumbleChannelsNone_l18cdfc() {
    static UnkZero_l18cdfc s_value;
    return s_value;
}
inline u32 RumbleChannelsAll_l18cdfc() {
    static u32 s_mask = ~RumbleChannelsNone_l18cdfc().value & 0x1f;
    return s_mask;
}

inline void SetGameMode_l187f44(u32 mode) {
    reinterpret_cast<UnkGame_l1898b4*>(g_unk_7101d47310)->field_0x600 = mode;
}

inline void Refresh_l187f44() {
    UnkObj_71011a50cc* object = g_unk_71727bc260;
    if (!object) {
        object = static_cast<UnkObj_71011a50cc*>(AllocateObject(0x98, 0x3f));
        fn_71011a50cc(object);
        g_unk_71727bc260 = object;
    }
    fn_71011a5648(object);
}

// Leaves for another mode: drops the menu's GUI objects, releases the resources, resets the render and rumble
// state and then, by the mode named, starts loading, the credits or the editor, or shuts the game down.
void fn_7101187f44(UnkIngameMenu_ovb0168* self, const CRntString* mode) {
    fn_71011b57c4(g_unk_717271e8f8, s_continue_label);
    s_continue_label = nullptr;
    fn_71011b57c4(g_unk_717271e8f8, s_quit_label);
    s_quit_label = nullptr;
    fn_710020ac34(&s_items[0]->toggle, false);
    fn_710020ac34(&s_items[1]->toggle, false);

    UnkResourceCache_ca4ec* cache = g_unk_71727bed88;
    if (!cache) {
        cache = static_cast<UnkResourceCache_ca4ec*>(AllocateObject(0xd8, 0x3f));
        fn_7100eca4ec(cache);
        g_unk_71727bed88 = cache;
    }
    fn_7100ecb00c(reinterpret_cast<UnkResourceGroup*>(cache));

    fn_7100218a1c(g_unk_7101d47300, true);
    fn_7100218b68(g_unk_7101d47300, 0);

    UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    alignas(8) u32 channels = RumbleChannelsAll_l18cdfc();
    fn_7100074f94(rumble, &channels);

    fn_7100df6c48(g_unk_7101d47310);

    void* lists = g_unk_7172758b20;
    if (!lists) {
        lists = AllocateObject(0x40, 0x3f);
        fn_7101192628(lists);
        g_unk_7172758b20 = lists;
    }
    fn_7101192a4c(lists);

    if (CRntString_EqualsCString(mode, "LOADING")) {
        void* music = g_unk_71726bc560;
        if (!music) {
            music = AllocateObject(0xf18, 0x3f);
            fn_7100fd3804(music);
            g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
        }
        fn_7100fdbd84(static_cast<UnkMgr_0xf18*>(music), 0);
        SetGameMode_l187f44(6);
        fn_7100defe10(g_unk_7101d47310);
        Refresh_l187f44();
    } else if (CRntString_EqualsCString(mode, "CREDITS") || CRntString_EqualsCString(mode, "EDITOR")) {
        if (CRntString_EqualsCString(mode, "CREDITS")) {
            fn_710118aabc(self);
            fn_7101187e2c();
        }
        SetGameMode_l187f44(0);
        fn_7100e01164(g_unk_7101d47310, false);
    } else {
        fn_710118aabc(self);
        fn_7101187e2c();
        SetGameMode_l187f44(7);
        fn_7100e01164(g_unk_7101d47310, false);
        fn_7100e02984(g_unk_7101d47310);
        Refresh_l187f44();
    }

    fn_7101199818(g_unk_7101d47330, self);
    if (self->field_0x48)
        self->field_0x48();
}

static inline UnkGuiDisplayObject* Highlighted(UnkIngameMenu_ovb0168* self) {
    return reinterpret_cast<UnkGuiDisplayObject*>(self->field_0x100->target);
}

// Sets the highlight to the opposite of its state when `on`, clears it otherwise.
static inline void Apply(UnkIngameMenu_ovb0168* self, bool on) {
    UnkGuiDisplayObject* object = Highlighted(self);
    bool flag = object->field_0xb4;
    if (on)
        fn_71011cdce8(object, !flag);
    else if (flag)
        fn_71011cdce8(object, false);
}

void fn_71011897c4(UnkIngameMenu_ovb0168* self) {
    bool on = fn_710002fb70(self->pad_0x108);
    if (on || Highlighted(self)->field_0xb4) {
        Apply(self, on);
        return;
    }
    Apply(self, fn_7101198674(g_unk_7101d47330));
}

void fn_710118984c(UnkIngameMenu_ovb0168* self) {
    if (Highlighted(self)->field_0xb4) {
        fn_7101198654(g_unk_7101d47330);
        UnkIngameMenu_ovb0168* slot = self;
        fn_710118f9b8(self->field_0x1d0, &slot);
        WeakHandle* handle = self->field_0x100;
        fn_71011cdce8(handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr, false);
    }
}

static inline UnkModes_l1898b4* Modes() {
    return reinterpret_cast<UnkModes_l1898b4*>(g_unk_71726bc570);
}

static inline UnkStruct_0x128* Scene() {
    if (!g_unk_7101d47320) {
        auto* state = static_cast<UnkStruct_0x128*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(state);
        g_unk_7101d47320 = state;
    }
    return g_unk_7101d47320;
}

static inline UnkSceneState_l1898b4* SceneState() {
    return reinterpret_cast<UnkSceneState_l1898b4*>(Scene());
}

static inline void* Music() {
    if (!g_unk_71726bc560) {
        void* music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    return g_unk_71726bc560;
}

// Saves the fade screen's colour and turns it black, once (while the saved colour is still the default).
static void DarkenFadeScreen(UnkGuiDisplayObjectContainer* prompt) {
    UnkColorStore_l1898b4& color = g_unk_7172a0b7f8;
    if (color.a == g_unk_710164d1cc.a) {
        UnkGuiDisplayObject* fade;
        {
            CStrId name("FadeScreen", true);
            fade = fn_71011d98ec(prompt, name.data->Key());
        }
        if (fade && fn_710009d50c(fade->GetClass(), fn_71011f6890())) {
            color = *reinterpret_cast<UnkColorStore_l1898b4*>(fade->field_0xa0);
            UnkColor4_l1898b4 black(0.0f, 0.0f, 0.0f, 1.0f);
            unk_gui::fn_71011cfc24(fade, reinterpret_cast<const unk_gui::UnkColor&>(black), true);
        }
    }
}

// The quit step. In boss rush it shows the rewards screen; otherwise it raises the confirm prompt (setting the
// scene and music up the first time), shows the matching label and tints the fade screen.
void fn_71011898b4(UnkMenu_l18a284* self) {
    if (Modes()->field_0xb8) {
        if (!Modes()->field_0xbb) {
            fn_7101189e6c(self);
            return;
        }
        fn_7101189cdc(self);
        fn_7100dcd070(reinterpret_cast<UnkRush_b0195*>(Modes()));
        fn_7100deac9c(g_unk_7101d47310, CRntString("BOSSRUSHREWARDS"));
        return;
    }

    UnkMusicMode mode;
    UnkPromptHolder_l1898b4* holder = reinterpret_cast<UnkGame_l1898b4*>(g_unk_7101d47310)->holder;
    if (!holder)
        return;
    UnkGuiDisplayObjectContainer* prompt = holder->prompt;
    if (!prompt)
        return;
    fn_71011cdce8(prompt, true);

    if (self->field_0x2b8 < 0.0f) {
        if (!fn_7100f00a24(Scene(), 0x4c)) {
            fn_7100f003e8(Scene(), -2002);
            fn_7100f01838(Scene(), 0x4c);
            SceneState()->field_0x11c = 0.0f;
        }
        self->field_0x2b8 = 1.5f;
        void* music = Music();
        mode.kind = 6;
        fn_7100fd90d8(-1.0f, -1.0f, music, &g_unk_7172a0b978, 6, &mode, 0, 0, nullptr);
        fn_7100fdd250(static_cast<UnkMgr_0xf18*>(Music()), 0, 0.0f);
    }

    UnkPromptCallback_l1898b4 accept = {self, fn_710118fd20};
    UnkPromptCallback_l1898b4 back = {self, fn_710118fd24};
    CPopUpComposition_ShowAcceptBackPrompt(reinterpret_cast<UnkGuiComposition_ovb0090*>(prompt), &s_prompt_text,
                                           &s_accept_death_text, &s_back_death_text,
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&accept),
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&back), 0, 0.0f);
    fn_71011cdce8(s_continue_label, true);
    fn_71011cdc30(s_continue_label, true);
    fn_71011cdce8(s_quit_label, true);
    fn_71011cdc30(s_quit_label, true);

    if (!s_items[0]->toggle.flag_0xf9 && !s_items[1]->toggle.flag_0xf9) {
        fn_710020ac34(&s_items[0]->toggle, true);
        fn_710020ac34(&s_items[1]->toggle, false);
        UnkCamera_l1898b4* camera = s_items[0]->holder->camera;
        fn_710019c564(camera, camera->x, camera->y, camera->z, 0.0f);
    }

    UnkModes_l1898b4* modes = Modes();
    const CStrId* text = &s_accept_death_text;
    if (modes->field_0xb8) {
        if (modes->field_0xbb || modes->field_0xba)
            text = &s_restart_text;
        else if (fn_7100dcc0c8(reinterpret_cast<char*>(modes), static_cast<u32>(-1)))
            text = &s_restart_text;
    }
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(s_continue_label), reinterpret_cast<const char32_t*>(text));
    DarkenFadeScreen(prompt);
}

// Shows the quit prompt.
void fn_710118a4c0(UnkIngameMenu_ovb0168* self) {
    UnkPromptHolder_l1898b4* holder = reinterpret_cast<UnkGame_l1898b4*>(g_unk_7101d47310)->holder;
    if (!holder)
        return;
    UnkGuiDisplayObject* prompt = holder->prompt;
    if (!prompt)
        return;
    fn_71011cdce8(prompt, true);
    CStrId text(g_unk_71726bc570->field_0xb8 ? "#GUI_BOSSRUSH_PROMPT_QUIT_BOSSRUSH" : "#GUI_OPTIONS_PROMPT_QUIT", true);
    UnkPromptCallback_l1898b4 yes = {self, fn_710118fd28};
    UnkPromptCallback_l1898b4 no = {self, fn_710118fd2c};
    CPopUpComposition_ShowAcceptBackPrompt(reinterpret_cast<UnkGuiComposition_ovb0090*>(prompt), &text,
                                           &s_accept_text, &s_back_text,
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&yes),
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&no), 0, 1.0f);
}

// Whether the menu may open.
bool fn_710118a8d0(UnkPlacedObj* placed) {
    if (reinterpret_cast<UnkMenuFlag_ovb0168*>(placed)->field_0x50)
        return false;
    if (fn_71011b3838(g_unk_717271e8f8))
        return false;
    UnkGameManager* manager = g_unk_7101d47310;
    if (void* cameras = fn_7100defcec(manager)) {
        if (UnkCameraCtrl* camera = fn_71010e2080(cameras)) {
            if (fn_710009d50c(camera->vf_0x0(), fn_71010e7f90()))
                return false;
        }
    }
    char* state = reinterpret_cast<char*>(g_unk_7101d47310) + 0x1040;
    if (fn_7101053a7c(state) || fn_7101053a0c(state))
        return false;
    if (UnkPlayerInfo_ovb0168* player = reinterpret_cast<UnkPlayerInfo_ovb0168*>(fn_7100dec788(g_unk_7101d47310))) {
        void* object = player->field_0x1d8;
        if (object) {
            if (!fn_710024fbc8(object))
                return false;
            if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7172a0b900.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
                if (__cxa_guard_acquire(&g_unk_7172a0b900.guard)) {
                    new (&g_unk_7172a0b900.id) CStrId("EmmyAbilityObtained", true);
                    fn_7100000250(CStrId_Destroy, &g_unk_7172a0b900.id, g_unk_7101a19000);
                    __cxa_guard_release(&g_unk_7172a0b900.guard);
                }
            }
            if (fn_71008723f4(object, &g_unk_7172a0b900.id))
                return false;
        }
        if (player->field_0x1c0 && player->field_0x1c0->state == 2)
            return false;
    }
    if (!fn_7101196fd8(g_unk_7101d47330) && !reinterpret_cast<UnkHostState_ovb0168*>(g_unk_7101d47330)->field_0xb14)
        return true;
    return false;
}

// Names a display object and registers it with the GUI root (as fn_7100affe40,
// src/game/GUI/CDebugMenuEntryItemRenderer/CDebugMenuEntryItemRenderer_Layout_ovb0112.cpp).
void fn_710118fd30(UnkGuiRoot* root, UnkWeakTarget* object, const CStrId& name, PropertyBag* bag) {
    UnkNamedObject_ovb0168* item = reinterpret_cast<UnkNamedObject_ovb0168*>(object);
    if (!item)
        return;
    item->id = name;
    if (bag)
        fn_71011cd424(item->Object(), bag);
    if (!item->field_0x187 &&
        (item->field_0x188 || item->field_0x184 ||
         (fn_71011cde14(item->Object())->field_0x3c &&
          (fn_71011ceac0(item->Object()) || fn_71011ceb34(item->Object())))))
        fn_71011b5598(root, item->Object());
}
