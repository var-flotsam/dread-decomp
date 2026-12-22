// Unit 1703 (tools/tu_map.py, no name hint): a title-style screen's set-up: resets its fade values, fades out
// its sound, checks the user data for the "GammaScreenShown" flag (sets it when missing), hands its root to the
// owner, enters the follow-up state and hides the "VersionLabel". Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/UnkSound.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2768.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::global::CStrId;

void fn_7100b52a80(void* self);
void fn_7100b52c54(void* self);

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172764740;

struct UnkGammaScreen_lb52674 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();  // builds the root
    UnkGuiDisplayObject* root;  // 0x8
    s32 field_0x10;
    s32 field_0x14;
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    f32 field_0x20;
    bool field_0x24;
    bool field_0x25;
    u8 pad_0x26[2];
    f32 field_0x28;
    u8 pad_0x2c[4];
    base::snd::SoundHandle sound;  // 0x30
    bool field_0x40;
};

struct UnkGammaOwner_lb52674 {
    u8 pad_0x0[0x268];
    UnkGuiDisplayObject* root;  // 0x268
    u8 pad_0x270[0xc];
    s32 field_0x27c;
};

struct UnkGameManagerState_lb52674 {
    u8 pad_0x0[0x38];
    bool field_0x38;
};

static inline UnkUserDataOwner* GetOwner() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return owner;
}

void fn_7100b52674(UnkGammaScreen_lb52674* self, UnkGammaOwner_lb52674* owner) {
    self->field_0x18 = -1.0f;
    self->field_0x20 = -1.0f;
    self->field_0x28 = -1.0f;
    self->field_0x1c = false;
    self->field_0x24 = false;
    self->field_0x25 = false;
    self->field_0x40 = true;
    if (self->sound.ref && self->sound.ref->serial == self->sound.serial && self->sound.serial != -1) {
        if (UnkSound* sound = self->sound.ref->object) {
            fn_7100105a80(sound, 0.2f, 0.0f);
            self->sound = g_unk_7108b6c460;
        }
    }

    {
        f32 one = 1.0f;
        fn_7100219294(g_unk_7101d47300, 0x1bfe5fabd24ae2a0, &one, 2);
    }
    fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172764740);

    CBlackboard* data = fn_710120384c(GetOwner());
    bool shown;
    {
        CStrId section("USER_DATA", true);
        CStrId key("GammaScreenShown", true);
        shown = fn_71010474f4(data, section, key);
    }
    if (!shown) {
        self->field_0x14 = 2;
        CStrId section("USER_DATA", true);
        CStrId key("GammaScreenShown", true);
        bool yes = true;
        if (CBlackboard::CSection* s = fn_71010472e0(data, section)) {
            if (!data->field_0xe8) {
                UnkTypedValue v;
                v.type = base::reflection::ValueType<bool>();
                v.value = &yes;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&key), &v);
            }
        }
        fn_7101203854(GetOwner());
        self->field_0x40 = false;
    } else {
        self->field_0x14 = 3;
    }

    if (!self->root)
        self->vf_0x10();
    owner->root = self->root;
    if (owner->field_0x27c == 6 || owner->field_0x27c == -1) {
        fn_7100b52a80(self);
    } else {
        fn_7100b52c54(self);
        self->field_0x25 = true;
        self->field_0x10 = 2;
    }
    owner->field_0x27c = -1;

    UnkGuiDisplayObject* version = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->root), CStrId("VersionLabel", true));
    if (version && !fn_710009d50c(version->GetClass(), fn_71011e8dfc()))
        version = nullptr;
    if (version)
        fn_71011cdce8(version, false);
    static_cast<UnkGameManagerState_lb52674*>(g_unk_7101d47310->field_0x498)->field_0x38 = false;
}
