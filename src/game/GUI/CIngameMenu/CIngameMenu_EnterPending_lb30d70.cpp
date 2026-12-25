// CIngameMenu (unit 1681): hides and releases the menu at 0x288, then makes the pending state current
// and enters it, showing its menu; returns false when a "Content" child is being watched instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkArmMemberFn.h"
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "game/GUI/CIngameMenu.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CStrId;

struct UnkWatched_lb30d70 {
    u8 pad_0x0[0x18];
    base::DeferredSet<void> set;  // 0x18
};

struct UnkContentInfo_lb30d70 {
    s32 count;
};

struct UnkContent_lb30d70 {
    u8 pad_0x0[0x30];
    UnkContentInfo_lb30d70** field_0x30;

    UnkWatched_lb30d70* GetWatched() {
        using Fn = UnkWatched_lb30d70* (*)(UnkContent_lb30d70*);
        return (*reinterpret_cast<Fn**>(this))[0x1f8 / 8](this);
    }
};

struct UnkComposition_lb30d70 : UnkGuiDisplayObjectContainer {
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
    virtual void SendEvent(const char* name, bool flag);  // vf_0x1e8
};

struct UnkHighlight_lb30d70 {
    u8 pad_0x0[0x2e1];
    bool field_0x2e1;
};

struct UnkHighlightRef_lb30d70 {
    u8 pad_0x0[0x10];
    UnkHighlight_lb30d70* holder;
};

struct UnkStateOwner_lb30d70 {
    u8 pad_0x0[0x260];
    base::DeferredSet<void>* field_0x260;
    u8 pad_0x268[0x11];
    bool field_0x279;
    u8 pad_0x27a[0x6];
    UnkComposition_lb30d70* current;
    UnkGuiDisplayObject* field_0x288;
    u8 pad_0x290[0x50];
    s32 field_0x2e0;
    s32 field_0x2e4;
    s32 field_0x2e8;
    u8 pad_0x2ec[0x94];
    struct UnkStateTable_lb30d70* field_0x380;
};

struct UnkStateFns_lb30d70 {
    void (UnkStateOwner_lb30d70::*enter)();
    void (UnkStateOwner_lb30d70::*exit)();
    void (UnkStateOwner_lb30d70::*field_0x20)();
};

UnkStateFns_lb30d70* fn_7100b2f03c(UnkStateTable_lb30d70** table, s32 state);

static inline UnkHighlight_lb30d70* GetHolder(void* p) {
    UnkHighlightRef_lb30d70* ref = static_cast<UnkHighlightRef_lb30d70*>(p);
    return ref ? ref->holder : nullptr;
}

struct UnkLoadCheckPointMenu_ovb0118;

// The second parameter is passed by a caller and not read here.
bool fn_7100b30d70(UnkLoadCheckPointMenu_ovb0118* menu, bool) {
    UnkStateOwner_lb30d70* self = reinterpret_cast<UnkStateOwner_lb30d70*>(menu);
    if (self->field_0x288) {
        fn_71011cdce8(self->field_0x288, false);
        fn_71011cd5a0(self->field_0x288);
    }
    s32 next = self->field_0x2e8;
    self->field_0x2e4 = self->field_0x2e0;
    self->field_0x2e0 = next;
    if (static_cast<u32>(next) > 9)
        return true;
    DREAD_CALL_MEMBER(self, fn_7100b2f03c(&self->field_0x380, next)->enter)();
    self->current->SendEvent("Background_Highlight", false);
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172762fd8);
    if (self->field_0x2e0 == 7)
        return true;
    if (!self->current->field_0xb4) {
        if (self->field_0x279)
            self->current->SendEvent("OnShowFromGame", false);
        else
            self->current->SendEvent("OnShow", false);
        fn_71011cdce8(self->current, true);
        UnkContent_lb30d70* content =
            reinterpret_cast<UnkContent_lb30d70*>(fn_71011d94d4(self->current, CStrId("Content", true)));
        if (content && content->field_0x30 && (*content->field_0x30)->count >= 2 && !self->field_0x260) {
            fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172762fd8);
            UnkWatched_lb30d70* watched = content->GetWatched();
            if (self->field_0x260) {
                fn_71004f3ea4(self->field_0x260, &self->field_0x260);
                self->field_0x260 = nullptr;
            }
            self->field_0x260 = &watched->set;
            fn_71004f3cf0(&watched->set, &self->field_0x260);
            return false;
        }
    }
    fn_71011cf2a4(self->current, true);
    UnkHighlight_lb30d70* highlight = GetHolder(g_unk_7101d47310->field_0x2258);
    if (highlight && !highlight->field_0x2e1)
        return true;
    fn_71011b6bbc(g_unk_717271e8f8, self->current, false);
    return true;
}
