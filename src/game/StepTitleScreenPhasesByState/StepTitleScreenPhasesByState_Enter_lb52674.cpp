// Unit 1703 (title screen): on entering, resets the screen's fade values, fades out its sound, notes the
// "GammaScreenShown" flag in the user data, shows its root and hides the "VersionLabel". Names and layouts
// are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2768.h"
#include "game/UnkTitleScreenA.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

void fn_7100b52a80(UnkTitleScreenA* self);
void fn_7100b52c54(UnkTitleScreenA* self);

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172764740;

struct UnkGammaScreen_lb52674 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();  // builds the root
    UnkGuiDisplayObject* root;       // 0x8
    s32 state;                       // 0x10
    s32 field_0x14;                  // 0x14
    f32 field_0x18;                  // 0x18
    bool field_0x1c;                 // 0x1c
    u8 pad_0x1d[0x3];
    f32 delay;                       // 0x20
    bool done;                       // 0x24
    bool notify;                     // 0x25
    u8 pad_0x26[0x2];
    f32 field_0x28;                  // 0x28
    u8 pad_0x2c[0x4];
    base::snd::SoundHandle sound;    // 0x30
    bool field_0x40;                 // 0x40
};

struct UnkGammaOwner_lb52674 {
    u8 pad_0x0[0x268];
    UnkGuiDisplayObject* root;  // 0x268
    u8 pad_0x270[0xc];
    s32 field_0x27c;  // 0x27c
};

struct UnkGameManagerState_lb52674 {
    u8 pad_0x0[0x38];
    bool field_0x38;
};

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

static inline UnkUserDataOwner* GetOwner() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return owner;
}

static inline void StoreFlag(CBlackboard* data, const CStrId& section_id, const CStrId& name, const bool& value) {
    if (CBlackboard::CSection* section = fn_71010472e0(data, section_id)) {
        if (!data->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = const_cast<bool*>(&value);
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

// The object when it is of the class `Type` returns (or derives from it), else null.
template <const base::reflection::CClass* (*Type)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* o) {
    return o && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(o->GetClass()),
                              reinterpret_cast<const base::reflection::CType*>(Type()))
               ? o
               : nullptr;
}

void fn_7100b52674(UnkGammaScreen_lb52674* self, UnkGammaOwner_lb52674* owner) {
    self->field_0x18 = -1.0f;
    self->delay = -1.0f;
    self->field_0x28 = -1.0f;
    self->field_0x1c = false;
    self->done = false;
    self->notify = false;
    self->field_0x40 = true;
    if (UnkSound* sound = self->sound.Get()) {
        fn_7100105a80(sound, 0.2f, 0.0f);
        self->sound = g_unk_7108b6c460;
    }

    f32 one = 1.0f;
    fn_7100219294(g_unk_7101d47300, 0x1bfe5fabd24ae2a0, &one, 2);
    fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172764740);

    CBlackboard* data = fn_710120384c(GetOwner());
    if (fn_71010474f4(data, CStrId("USER_DATA", true), CStrId("GammaScreenShown", true))) {
        self->field_0x14 = 3;
    } else {
        self->field_0x14 = 2;
        StoreFlag(data, CStrId("USER_DATA", true), CStrId("GammaScreenShown", true), true);
        fn_7101203854(GetOwner());
        self->field_0x40 = false;
    }

    if (!self->root)
        self->vf_0x10();
    owner->root = self->root;
    if (owner->field_0x27c == 6 || owner->field_0x27c == -1) {
        fn_7100b52a80(reinterpret_cast<UnkTitleScreenA*>(self));
    } else {
        fn_7100b52c54(reinterpret_cast<UnkTitleScreenA*>(self));
        self->notify = true;
        self->state = 2;
    }
    owner->field_0x27c = -1;

    UnkGuiDisplayObject* version = As<fn_71011e8dfc>(fn_71011d94d4(
        static_cast<UnkGuiDisplayObjectContainer*>(self->root), CStrId("VersionLabel", true)));
    if (version)
        fn_71011cdce8(version, false);
    static_cast<UnkGameManagerState_lb52674*>(g_unk_7101d47310->field_0x498)->field_0x38 = false;
}
