// GUI::CMapMenuController's unit (1689): selects the map menu's target area for the current platform
// and picks the next state from whether the map lists a given id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMapData.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdMenu;
void fn_7100b2ad0c(UnkIdMenu* self, const CStrId& a, const CStrId& b);

struct UnkMapMenuController_ovb0203;
void fn_7100b459e4(UnkMapMenuController_ovb0203*, bool);

struct UnkWorld_lb47280 {
    u8 pad_0x0[0xbc];
    u32 field_0xbc;
};

struct UnkAreaRef_lb47280 {
    u8 pad_0x0[0x30];
    CStrId field_0x30;
};

struct UnkAreaTarget_lb47280 {
    u8 pad_0x0[0x30];
    UnkAreaRef_lb47280* area_ref;  // 0x30
    u8 pad_0x38[0x550];
    u32 field_0x588;
};

struct UnkAreaHolder_lb47280 {
    u8 pad_0x0[0x10];
    UnkAreaTarget_lb47280* target;  // 0x10
};

struct UnkMapMenuEntry_lb47280 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkMapMenuScreen_lb47280 {
    u8 pad_0x0[0x234];
    u32 field_0x234;
    UnkIdMenu** field_0x238;  // a handle: its +0x10 is the id menu
    u8 pad_0x240[0x670];
    f32 field_0x8b0;
    u8 pad_0x8b4[0x74];
    UnkMapMenuEntry_lb47280* field_0x928;
};

struct UnkMapMenuEntryRef_lb47280 {
    u8 pad_0x0[0x10];
    UnkMapMenuScreen_lb47280* controller;  // 0x10
};

// The map data's tail: the menu entry and the list of ids it keeps.
struct UnkMapView_lb47280 {
    u8 pad_0x0[0xd63f40];
    UnkMapMenuEntryRef_lb47280* entry;  // 0xd63f40
    u8 pad_0xd63f48[0x4d8];
    s32* ids;  // 0xd64420
    u32 id_count;  // 0xd64428
};

struct UnkAreaSelect_lb47280 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    u8 pad_0x8[0x4];
    f32 field_0xc;
    u8 pad_0x10[0xd8];
    u32 field_0xe8;
    bool field_0xec;
    u8 pad_0xed[3];
    UnkAreaHolder_lb47280* holder;  // 0xf0
    u8 pad_0xf8[8];
    s32 field_0x100;
};

void fn_7100b47280(UnkAreaSelect_lb47280* self) {
    self->field_0xe8 = static_cast<UnkWorld_lb47280*>(g_unk_7101d47310->field_0x2228)->field_0xbc;
    if (self->field_0xec) {
        fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763d98);
        UnkMapMenuScreen_lb47280* current_menu =
            reinterpret_cast<UnkMapView_lb47280*>(fn_7100e8d8b0())->entry->controller;
        current_menu->field_0x234 = 2;
        UnkMapMenuEntry_lb47280* current = current_menu->field_0x928;
        fn_7100b3e5ac(reinterpret_cast<UnkMapMenuControllerClose*>(current_menu), current ? current->kind : 0x7fffffff,
                      1);
    }
    UnkMapView_lb47280* map = reinterpret_cast<UnkMapView_lb47280*>(fn_7100e8d8b0());
    UnkMapMenuScreen_lb47280* menu = map->entry ? map->entry->controller : nullptr;
    fn_7100b459e4(reinterpret_cast<UnkMapMenuController_ovb0203*>(menu), true);
    CStrId platform(self->holder->target->area_ref->field_0x30);
    if (platform.data != &g_string_pool->empty) {
        CStrId area(*reinterpret_cast<const CStrId*>(fn_7100e68f20(self->holder->target->field_0x588)));
        UnkIdMenu* id_menu = menu->field_0x238 ? menu->field_0x238[2] : nullptr;
        fn_7100b2ad0c(id_menu, *fn_7100de9bf8(g_unk_7101d47310), area);
        menu->field_0x8b0 = 0.5f;
        fn_7100b3feb8(reinterpret_cast<UnkMapTimersController_b43a3*>(menu), 2, true);
        bool listed = false;
        s32* it = map->ids;
        for (u64 left = map->id_count; left; --left, ++it) {
            if (*it == 2) {
                listed = true;
                break;
            }
        }
        if (listed) {
            self->field_0x100 = 2;
        } else {
            fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763d98);
            self->field_0xc = 1.8f;
            self->field_0x100 = 1;
        }
    } else {
        self->vf_0x20();
    }
}
