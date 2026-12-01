// Unit 1698 (tools/tu_map.py, no name hint): a GUI screen's set-up: hands its root to the owner, resets its
// fade values, and when the user data asks for any mode or rush pop-up, clears its word and adds its key to
// the GUI root's key list; then shows its three children. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2768.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

void fn_7100df8288(UnkGameManager* self);

extern StrIdBase g_unk_71727bd268;  // "ShowBossRushPopUp"
extern StrIdBase g_unk_71727bd280;  // "ShowDreadRushPopUp"
extern StrIdBase g_unk_71727bd298;  // "ShowSurvivalPopUp"
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172764688;

struct UnkPopUpScreen_lb4fff4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();  // builds the root
    UnkGuiDisplayObject* root;  // 0x8
    f32 field_0x10;
    f32 field_0x14;
    bool field_0x18;
    u8 pad_0x19[0x17];
    UnkGuiDisplayObject* field_0x30;
    UnkGuiDisplayObject* field_0x38;
    UnkGuiDisplayObject* field_0x40;
};

struct UnkPopUpOwner_lb4fff4 {
    u8 pad_0x0[0x268];
    UnkGuiDisplayObject* root;  // 0x268
    u8 pad_0x270[0xc];
    s32 field_0x27c;
};

struct UnkGameManagerState_lb4fff4 {
    u8 pad_0x0[0x38];
    bool field_0x38;
};

static inline UnkUserDataOwner* GetOwner() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(fn_71000839a0(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return owner;
}

void fn_7100b4fff4(UnkPopUpScreen_lb4fff4* self, UnkPopUpOwner_lb4fff4* owner) {
    if (!self->root)
        self->vf_0x10();
    owner->root = self->root;
    self->field_0x10 = -1.0f;
    self->field_0x14 = 0.3f;
    self->field_0x18 = false;
    fn_7100df8288(g_unk_7101d47310);

    // Each read leaves `shown` as it was when the flag is missing.
    bool shown = false;
    bool pending = false;
    {
        CBlackboard* data = fn_710120384c(GetOwner());
        CStrId section("USER_DATA", true);
        CStrId key("ShowEasyModePopUp", true);
        if (CBlackboard::CSection* s = fn_7101047270(data, section))
            fn_710006d11c(s, &key, &shown);
    }
    pending |= shown;
    {
        CBlackboard* data = fn_710120384c(GetOwner());
        CStrId section("USER_DATA", true);
        CStrId key("ShowHardModePopUp", true);
        if (CBlackboard::CSection* s = fn_7101047270(data, section))
            fn_710006d11c(s, &key, &shown);
    }
    pending |= shown;
    {
        CBlackboard* data = fn_710120384c(GetOwner());
        CStrId section("USER_DATA", true);
        CStrId key("ShowExpertModePopUp", true);
        if (CBlackboard::CSection* s = fn_7101047270(data, section))
            fn_710006d11c(s, &key, &shown);
    }
    pending |= shown;
    {
        CBlackboard* data = fn_710120384c(GetOwner());
        CStrId section("USER_DATA", true);
        if (CBlackboard::CSection* s = fn_7101047270(data, section))
            fn_710006d11c(s, static_cast<const CStrId*>(&g_unk_71727bd268), &shown);
    }
    pending |= shown;
    {
        CBlackboard* data = fn_710120384c(GetOwner());
        CStrId section("USER_DATA", true);
        if (CBlackboard::CSection* s = fn_7101047270(data, section))
            fn_710006d11c(s, static_cast<const CStrId*>(&g_unk_71727bd280), &shown);
    }
    pending |= shown;
    {
        CBlackboard* data = fn_710120384c(GetOwner());
        CStrId section("USER_DATA", true);
        if (CBlackboard::CSection* s = fn_7101047270(data, section))
            fn_710006d11c(s, static_cast<const CStrId*>(&g_unk_71727bd298), &shown);
    }
    pending |= shown;
    if (pending) {
        self->field_0x10 = 0.0f;
        fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172764688);
    }

    fn_71011cdc30(self->field_0x30, true);
    fn_71011cdc30(self->field_0x38, true);
    fn_71011cdc30(self->field_0x40, true);
    owner->field_0x27c = 1;
    static_cast<UnkGameManagerState_lb4fff4*>(g_unk_7101d47310->field_0x498)->field_0x38 = true;
}
