// GUI::CMapMenuController's unit (1689): refreshes the map menu's platform-less area id from its
// target's name and, when the target has an area, points the map composition at it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMapData.h"
#include "game/UnkTU112.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::refl_RntStringOf;

struct UnkMapComposition_ovb0109;
struct UnkMapTarget_ovb0109 {
    u64 field_0x0;
    u64 field_0x8;
};
void fn_7100b2a898(UnkMapComposition_ovb0109* self, const CStrId& scenario, const CStrId& area, const CStrId& room,
                   const CStrId& marker, const UnkMapTarget_ovb0109& target);
char* fn_7100b48c3c(char* p0, u32 p1);

struct UnkWorld_lb46a4c {
    u8 pad_0x0[0xbc];
    u32 field_0xbc;
};

struct UnkAreaRef_lb46a4c {
    u8 pad_0x0[0x30];
    CStrId field_0x30;
};

struct UnkAreaTarget_lb46a4c {
    u8 pad_0x0[0x30];
    UnkAreaRef_lb46a4c* area_ref;  // 0x30
    u8 pad_0x38[0x510];
    CStrId first;   // 0x548
    CStrId second;  // 0x550
    u8 pad_0x558[0x30];
    u32 field_0x588;
};

struct UnkAreaHolder_lb46a4c {
    u8 pad_0x0[0x10];
    UnkAreaTarget_lb46a4c* target;  // 0x10
};

struct UnkMapMenuEntry_lb46a4c {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkMapMenuScreen_lb46a4c {
    u8 pad_0x0[0x234];
    u32 field_0x234;
    UnkMapComposition_ovb0109** field_0x238;  // a handle: its +0x10 is the composition
    u8 pad_0x240[0x670];
    f32 field_0x8b0;
    u8 pad_0x8b4[0x74];
    UnkMapMenuEntry_lb46a4c* field_0x928;
};

struct UnkMapMenuEntryRef_lb46a4c {
    u8 pad_0x0[0x10];
    UnkMapMenuScreen_lb46a4c* controller;  // 0x10
};

// Ids are equal when they share the pooled string.
static inline bool IsSameEntry_lb46a4c(const void* a, const void* b) {
    return a == b;
}

struct UnkAreaRefresh_lb46a4c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    u8 pad_0x8[0xe0];
    u32 field_0xe8;
    bool field_0xec;
    u8 pad_0xed[3];
    UnkAreaHolder_lb46a4c* holder;  // 0xf0
    CStrId field_0xf8;
    u8 pad_0x100[4];
    s32 state;  // 0x104

    // What the menu points at, or null when its holder is gone.
    UnkAreaTarget_lb46a4c* Target() const { return holder ? holder->target : nullptr; }
};

// The object and the function the map composition calls back with.
struct UnkMapCallback_lb46a4c : UnkMapTarget_ovb0109 {
    UnkMapCallback_lb46a4c(void* object, char* (*function)(char*, u32)) {
        field_0x0 = reinterpret_cast<u64>(object);
        field_0x8 = reinterpret_cast<u64>(function);
    }
    UnkMapCallback_lb46a4c(const UnkMapCallback_lb46a4c& other) {
        field_0x0 = other.field_0x0;
        field_0x8 = other.field_0x8;
    }
};

static inline void ShowArea(UnkMapComposition_ovb0109* composition, const CStrId& scenario, const CStrId& area,
                            const CStrId& room, UnkMapCallback_lb46a4c callback) {
    fn_7100b2a898(composition, scenario, area, room, area, callback);
}

// The map menu's screen, or null when its entry is gone.
static inline UnkMapMenuScreen_lb46a4c* MapMenu() {
    auto* entry = reinterpret_cast<UnkMapMenuEntryRef_lb46a4c*>(fn_7100e8d8b0()->field_0xd63f40);
    return entry ? entry->controller : nullptr;
}

// NON_MATCHING(minor): the callee-saved registers of self/platform and of the game manager/string pool are swapped;
// proved equivalent by tools/equiv_test.py.
void fn_7100b46a4c(UnkAreaRefresh_lb46a4c* self) {
    self->field_0xe8 = static_cast<UnkWorld_lb46a4c*>(g_unk_7101d47310->field_0x2228)->field_0xbc;
    if (self->field_0xec) {
        fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763d98);
        UnkMapMenuScreen_lb46a4c* menu =
            reinterpret_cast<UnkMapMenuEntryRef_lb46a4c*>(fn_7100e8d8b0()->field_0xd63f40)->controller;
        menu->field_0x234 = 2;
        UnkMapMenuEntry_lb46a4c* current = menu->field_0x928;
        fn_7100b3e5ac(reinterpret_cast<UnkMapMenuControllerClose*>(menu), current ? current->kind : 0x7fffffff, 1);
    }
    UnkMapMenuScreen_lb46a4c* menu = MapMenu();
    CStrId platform(self->Target()->area_ref->field_0x30);
    {
        UnkTunableLine name =
            ReplaceAllSubstrings(&refl_RntStringOf(self->holder->target->second), "_platform", g_empty_text);
        CStrId id(*name.Str(), true);
        self->field_0xf8.ReleaseAndTake(id);
    }
    if (IsSameEntry_lb46a4c(self->field_0xf8.data, self->Target()->second.data)) {
        UnkTunableLine name =
            ReplaceAllSubstrings(&refl_RntStringOf(self->holder->target->second), "_Platform", g_empty_text);
        CStrId id(*name.Str(), true);
        self->field_0xf8.ReleaseAndTake(id);
    }
    if (platform.data != &g_string_pool->empty) {
        CStrId area(*reinterpret_cast<const CStrId*>(fn_7100e68f20(self->Target()->field_0x588)));
        UnkMapComposition_ovb0109* composition = menu->field_0x238 ? menu->field_0x238[2] : nullptr;
        ShowArea(composition, *fn_7100de9bf8(g_unk_7101d47310), area, self->Target()->first,
                 UnkMapCallback_lb46a4c(self, &fn_7100b48c3c));
        menu->field_0x8b0 = 0.5f;
        fn_7100b3feb8(reinterpret_cast<UnkMapTimersController_b43a3*>(menu), 2, true);
        self->state = 1;
    } else {
        self->vf_0x20();
    }
}
