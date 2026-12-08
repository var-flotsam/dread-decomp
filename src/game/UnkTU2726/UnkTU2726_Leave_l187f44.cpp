// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu leaves for another mode. It drops its GUI
// objects, releases the resources, resets the render and rumble state and then, by the mode named, starts
// loading, the credits or the editor, or shuts the game down. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkObj_71011a50cc.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU2538.h"
#include "game/UnkTU2553.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkTU2728.h"
#include "game/UnkTU2730.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

struct UnkResourceCache_ca4ec;
struct UnkResourceGroup;
extern UnkResourceCache_ca4ec* g_unk_71727bed88;
void fn_7100eca4ec(UnkResourceCache_ca4ec* self);
void fn_7100ecb00c(UnkResourceGroup* self);
void fn_7100218a1c(UnkRenderManager* self, bool flag);
void fn_7100218b68(UnkRenderManager* manager, s32 mode);
void fn_7100df6c48(UnkGameManager* manager);
void fn_7101192a4c(void* self);
void fn_7100defe10(UnkGameManager* self);
void fn_7100e02984(UnkGameManager* manager);
void fn_7101187e2c();
void fn_71011a50cc(UnkObj_71011a50cc* self);
void fn_71011a5648(UnkObj_71011a50cc* self);

// A menu item with its visibility toggle at +0x18.
struct UnkMenuItem_l187f44 {
    u8 pad_0x0[0x18];
    UnkToggle toggle;  // 0x18
};

// The in-game menu's GUI objects: two added to the GUI root and two toggled items.
struct UnkMenuObjects_l187f44 {
    void* field_0x0;
    void* field_0x8;
    UnkMenuItem_l187f44* items[2];  // 0x10
};
__attribute__((visibility("hidden"))) extern UnkMenuObjects_l187f44 g_unk_7172a0b8e0;

struct UnkGameManagerView_l187f44 {
    u8 pad_0x0[0x600];
    u32 field_0x600;
};

struct UnkIngameMenu_l187f44 {
    u8 pad_0x0[0x48];
    void (*field_0x48)();
};

void fn_710118aabc(UnkIngameMenu_l187f44* self);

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
    reinterpret_cast<UnkGameManagerView_l187f44*>(g_unk_7101d47310)->field_0x600 = mode;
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

void fn_7101187f44(UnkIngameMenu_l187f44* self, const base::global::CRntString* mode) {
    UnkMenuObjects_l187f44& objects = g_unk_7172a0b8e0;
    fn_71011b57c4(g_unk_717271e8f8, objects.field_0x0);
    objects.field_0x0 = nullptr;
    fn_71011b57c4(g_unk_717271e8f8, objects.field_0x8);
    objects.field_0x8 = nullptr;
    fn_710020ac34(&objects.items[0]->toggle, false);
    fn_710020ac34(&objects.items[1]->toggle, false);

    UnkResourceCache_ca4ec* cache = g_unk_71727bed88;
    if (!cache) {
        cache = static_cast<UnkResourceCache_ca4ec*>(AllocateObject(0xd8, 0x3f));
        fn_7100eca4ec(cache);
        g_unk_71727bed88 = cache;
    }
    fn_7100ecb00c(reinterpret_cast<UnkResourceGroup*>(cache));

    fn_7100218a1c(g_unk_7101d47300, true);
    fn_7100218b68(g_unk_7101d47300, 0);

    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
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
