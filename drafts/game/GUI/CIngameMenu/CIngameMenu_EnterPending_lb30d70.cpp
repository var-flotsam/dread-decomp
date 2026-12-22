// CIngameMenu (unit 1681): hides and releases the menu at 0x288, then makes the pending state current
// and enters it, showing its menu; returns false when a "Content" child is being watched instead.
// Names and layouts are placeholders.
#include "UnkArmMemberFn.h"
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;

using UnkWatchSet = base::DeferredSet<void>;

struct UnkCountRef {
    s32 count;
};
struct UnkWatched {
    u8 unk_0x0[0x18];
    UnkWatchSet set;
};
struct UnkGuiChild {
    void** vtable;
    u8 unk_0x8[0x28];
    UnkCountRef** field_0x30;

    UnkWatched* Watched() { return reinterpret_cast<UnkWatched* (*)(UnkGuiChild*)>(vtable[0x1f8 / 8])(this); }
};

struct UnkComposition {
    void** vtable;
    u8 unk_0x8[0xac];
    bool field_0xb4;
    bool flag;

    const CClass* Type() { return reinterpret_cast<const CClass* (*)(UnkComposition*)>(vtable[0])(this); }
    void SendEvent(const char* name, bool flag) {
        reinterpret_cast<void (*)(UnkComposition*, const char*, bool)>(vtable[0x1e8 / 8])(this, name, flag);
    }
};
struct UnkFlagRef {
    u8 unk_0x0[0x10];
    UnkComposition* holder;
};
struct UnkObject_b2de48 {
    void** vtable;

    const CClass* Type() { return reinterpret_cast<const CClass* (*)(UnkObject_b2de48*)>(vtable[0])(this); }
};
struct UnkObjRef {
    u8 unk_0x0[0x10];
    UnkObject_b2de48* obj;
};

struct UnkStateOwner {
    u8 unk_0x0[0x248];
    UnkWatchSet* watch;
    u8 unk_0x250[0x10];
    UnkWatchSet* field_0x260;
    u8 unk_0x268[0x10];
    bool field_0x278;
    bool field_0x279;
    u8 unk_0x27a[0x6];
    UnkComposition* current;
    UnkComposition* field_0x288;
    UnkComposition* field_0x290;
    u8 unk_0x298[0x8];
    UnkComposition* field_0x2a0;
    UnkComposition* field_0x2a8;
    UnkComposition* field_0x2b0;
    u8 unk_0x2b8[0x8];
    UnkComposition* field_0x2c0;
    UnkComposition* field_0x2c8;
    UnkComposition* field_0x2d0;
    f32 field_0x2d8;
    bool field_0x2dc;
    bool field_0x2dd;
    bool field_0x2de;
    u8 unk_0x2df[0x1];
    s32 field_0x2e0;
    s32 field_0x2e4;
    s32 field_0x2e8;
    u8 unk_0x2ec[0x94];
    struct UnkStateTable* field_0x380;
    u8 unk_0x388[0x108];
    UnkObjRef* field_0x490;

    UnkObject_b2de48* MissionMenu() const { return field_0x490 ? field_0x490->obj : nullptr; }
};

struct UnkStateFns {
    void (UnkStateOwner::*enter)();
    void (UnkStateOwner::*exit)();
    void (UnkStateOwner::*field_0x20)();

    UnkStateFns() { __builtin_memset(this, 0, sizeof(*this)); }
    UnkStateFns(UnkStateFns&& other) { __builtin_memcpy(this, &other, sizeof(*this)); }
};
struct UnkStateTable;
UnkStateFns* fn_7100b2f03c(UnkStateTable** table, s32 state);

struct UnkHighlight {
    u8 unk_0x0[0x2e1];
    bool field_0x2e1;
};

extern base::global::CStrId g_unk_7172762fd8 __attribute__((visibility("hidden")));

static inline UnkComposition* GetHolder(void* p) {
    UnkFlagRef* ref = static_cast<UnkFlagRef*>(p);
    return ref ? ref->holder : nullptr;
}

bool fn_7100b30d70(UnkStateOwner* self) {
    if (self->field_0x288) {
        fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(self->field_0x288), false);
        fn_71011cd5a0(reinterpret_cast<UnkGuiDisplayObject*>(self->field_0x288));
    }
    s32 next = self->field_0x2e8;
    self->field_0x2e4 = self->field_0x2e0;
    self->field_0x2e0 = next;
    if ((u32)next > 9)
        return true;
    DREAD_CALL_MEMBER(self, fn_7100b2f03c(&self->field_0x380, next)->enter)();
    self->current->SendEvent("Background_Highlight", false);
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172762fd8);
    if (self->field_0x2e0 == 7)
        return true;
    if (!self->current->field_0xb4) {
        UnkComposition* menu = self->current;
        void** vtable = menu->vtable;
        const char* name = self->field_0x279 ? "OnShowFromGame" : "OnShow";
        reinterpret_cast<void (*)(UnkComposition*, const char*, bool)>(vtable[0x1e8 / 8])(menu, name, false);
        fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(self->current), true);
        UnkGuiChild* content = reinterpret_cast<UnkGuiChild*>(
            fn_71011d94d4(reinterpret_cast<UnkGuiDisplayObjectContainer*>(self->current), CStrId("Content", true)));
        if (content && content->field_0x30 && (*content->field_0x30)->count >= 2 && !self->field_0x260) {
            fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172762fd8);
            UnkWatched* watched = content->Watched();
            if (self->field_0x260) {
                fn_71004f3ea4(self->field_0x260, &self->field_0x260);
                self->field_0x260 = nullptr;
            }
            self->field_0x260 = &watched->set;
            fn_71004f3cf0(&watched->set, &self->field_0x260);
            return false;
        }
    }
    fn_71011cf2a4(reinterpret_cast<UnkGuiDisplayObject*>(self->current), true);
    UnkComposition* highlight = GetHolder(g_unk_7101d47310->field_0x2258);
    if (highlight && !reinterpret_cast<UnkHighlight*>(highlight)->field_0x2e1)
        return true;
    fn_71011b6bbc(g_unk_717271e8f8, reinterpret_cast<UnkGuiDisplayObject*>(self->current), false);
    return true;
}
