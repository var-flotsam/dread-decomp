// Unit 1691: opens the boss rush screen on its menu: sets up the background for the state the menu comes
// from, shows the screen's labels and lays out its entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CBlackboard.h"
#include "game/GUI/CList.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1691.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2768.h"
#include "game/UnkVec_710048a194.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172763fe0;

char* fn_710120164c(char* p0, u32 p1);

struct UnkScreenRoot_lb4ba04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8(const char* name, u32 value);
};

struct UnkScreenList_lb4ba04 {
    u8 pad_0x0[0x262];
    bool field_0x262;
    bool field_0x263;

    void Enable() {
        field_0x262 = true;
        field_0x263 = true;
    }
};

struct UnkBossRushScreen_lb4ba04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();  // builds the root

    UnkScreenRoot_lb4ba04* root;  // 0x8
    u32 mode;                     // 0x10
    u8 pad_0x14[0xc];
    UnkScreenList_lb4ba04* list;  // 0x20
    UnkGuiDisplayObject* field_0x28;
    UnkGuiDisplayObject* field_0x30;
    UnkGuiDisplayObject* field_0x38;
    u8 pad_0x40[0x48];
    WeakHandle* field_0x88;
    WeakHandle* field_0x90;
    WeakHandle* field_0x98;
    WeakHandle* field_0xa0;
    WeakHandle* field_0xa8;
    u8 pad_0xb0[0x24];
    f32 field_0xd4;  // 0xd4
};

struct UnkBossRushMenu_lb4ba04 {
    u8 pad_0x0[0x268];
    UnkScreenRoot_lb4ba04* screen;  // 0x268
    u8 pad_0x270[0xc];
    u32 state;  // 0x27c
};

static inline UnkGuiDisplayObject* DisplayOf(const WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr;
}

static inline UnkUserDataOwner* GetUserDataOwner() {
    if (!g_unk_7101d47308) {
        UnkUserDataOwner* owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return g_unk_7101d47308;
}

void fn_7100b4ba04(UnkBossRushScreen_lb4ba04* self, UnkBossRushMenu_lb4ba04* menu) {
    if (!self->root)
        self->vf_0x10();
    self->list->Enable();
    self->root->vf_0x1e8("SamusIconAnim", 0);

    switch (menu->state) {
    case 3: {
        f32 value = 1.0f;
        fn_7100219294(g_unk_7101d47300, 0xede73d1953baf654, &value, 2);
        fn_7101201558(reinterpret_cast<char*>(self->list), 0);
        self->mode = 0;
        g_unk_7172763fc4 = 0;
        fn_7100b4b4a8(reinterpret_cast<char*>(self));
        break;
    }
    case 13: {
        void* effects = g_unk_7101d47310->field_0x1040;
        fn_7101053850(effects,
                      reinterpret_cast<UnkVec_710048a194*>(const_cast<base::math::CVector3D*>(&g_unk_710164779c)), 1,
                      0.0f, 1.0f);
        fn_7101053c14(effects, 0.1f, 0.3f, &g_unk_710164779c, 1.0f);
    }
    default:
        fn_710120164c(reinterpret_cast<char*>(self->list), g_unk_7172763fc4);
        self->mode = g_unk_7172763fc4;
        fn_7100b4b4a8(reinterpret_cast<char*>(self));
        break;
    }

    fn_71011cdce8(DisplayOf(self->field_0xa0), true);
    fn_71011cdce8(DisplayOf(self->field_0xa8), true);
    fn_71011cdce8(DisplayOf(self->field_0x88), false);
    fn_71011cdce8(DisplayOf(self->field_0x90), false);
    fn_71011cdce8(DisplayOf(self->field_0x98), false);

    self->field_0xd4 = -1.0f;
    bool flag = false;
    {
        CBlackboard* blackboard = fn_710120384c(GetUserDataOwner());
        CStrId key("USER_DATA", true);
        CBlackboard::CSection* section = fn_7101047270(blackboard, key);
        if (section)
            fn_710006d11c(section, reinterpret_cast<const CStrId*>(&g_unk_71727bd298), &flag);
    }
    if (flag) {
        self->field_0xd4 = 0.3f;
        fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763fe0);
    }

    menu->screen = self->root;
    menu->state = 4;

    f32 y = 0.0f;
    if (self->field_0x28) {
        fn_71011ccd20(self->field_0x28, y);
        y += 0.1f;
    }
    if (self->field_0x38) {
        fn_71011ccd20(self->field_0x38, y);
        y += 0.1f;
    }
    if (self->field_0x30)
        fn_71011ccd20(self->field_0x30, y);
}
