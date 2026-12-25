// GUI::CAmiiboComposition's unit (unit 1650): the composition's update. It runs the amiibo reader and, once a
// figure is read, plays the scan's sound and rumble and gives its reward; when the reading fails, it opens the
// message for the error.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkAmiiboCallback_laf0d38.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkHandle.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::input::UnkRumbleManager;
using base::math::CVector3D;
using unk_static_init::UnkEnumType;

struct UnkNewGameScreen;
struct UnkComposition;
struct UnkPopUpComposition_ovb0085;

// The amiibo reader, created on first use.
struct UnkAmiiboSingleton_laf0d38;
extern UnkAmiiboSingleton_laf0d38* g_unk_717275c378;
void fn_710002a028(UnkAmiiboSingleton_laf0d38* self);  // constructor
void fn_710002a074(UnkAmiiboSingleton_laf0d38* self, f32 dt);
u32 fn_710002a52c(UnkAmiiboSingleton_laf0d38* self);   // the figure read
void fn_710002a540(UnkAmiiboSingleton_laf0d38* self);
bool fn_710002a580(UnkAmiiboSingleton_laf0d38* self);  // whether a figure is read
u32 fn_710002a5b4(UnkAmiiboSingleton_laf0d38* self);   // its state
bool fn_710002a5cc(UnkAmiiboSingleton_laf0d38* self);
bool fn_710002a5d4(UnkAmiiboSingleton_laf0d38* self);  // whether its state is an error
bool fn_710002a5e4(UnkAmiiboSingleton_laf0d38* self);

// What gives the figures' rewards, created on first use.
struct UnkAmiiboRewards_laf1044;
extern UnkAmiiboRewards_laf1044* g_unk_717275c388;
void fn_7100daf6d8(UnkAmiiboRewards_laf1044* self);  // constructor
u32 fn_7100daf6dc(UnkAmiiboRewards_laf1044* self, u32 reward);

struct UnkAmiiboComposition_laf0d38;
void fn_7100af1d78(UnkAmiiboComposition_laf0d38* self);
void fn_7100af1e1c(UnkGuiDisplayObject* self);
void fn_7100af1bfc(UnkComposition* composition);
void fn_7100b6026c(UnkPopUpComposition_ovb0085* self, bool value);

extern UnkEnumType g_unk_71729f0270;

struct UnkAmiiboMessages_laf0d38 {
    u8 pad_0x0[0x2e3];
    bool field_0x2e3;
    u8 pad_0x2e4[0x14];
    u32 field_0x2f8;
};

struct UnkAmiiboGuiRef_laf0d38 {
    u8 pad_0x0[0x10];
    UnkAmiiboMessages_laf0d38* messages;  // 0x10
};

struct UnkAmiiboChild_laf0d38 {
    void** vtable;

    void PlayAnimation(const char* name, bool flag) {
        reinterpret_cast<void (*)(UnkAmiiboChild_laf0d38*, const char*, bool)>(vtable[0x1e8 / 8])(this, name, flag);
    }
};

struct UnkAmiiboComposition_laf0d38 {
    u8 pad_0x0[0x230];
    bool field_0x230;
    u8 pad_0x231[7];
    UnkAmiiboChild_laf0d38* child;  // 0x238
};

// What a rumble is played from (UnkRumbleParams), with its defaults.
struct UnkRumbleTunableParams_lb6575c {
    CFilePathStrId path;
    u64 field_0x8;
    u32 field_0x10;
    CVector3D field_0x14;
    f32 field_0x20[4];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    bool field_0x40;
    bool field_0x41;

    UnkRumbleTunableParams_lb6575c()
        : path(g_empty_file_path_id), field_0x8(0), field_0x10(0x7fffffff), field_0x14(g_unk_710164779c),
          field_0x20{0.0f, 0.0f, 1.0f, 1.0f}, field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(false), field_0x41(false) {}
    ~UnkRumbleTunableParams_lb6575c() asm("fn_7100af1b94");
};
static_assert(sizeof(UnkRumbleTunableParams_lb6575c) == 0x48, "layout");

// Statics of this TU that aren't reconstructed: padding.
namespace {
alignas(8) char unk_statics_0[0x10];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 16 bytes of statics between the scan paths and their params
void refl_UnkStaticsUse_7100af1044(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline UnkAmiiboSingleton_laf0d38* Reader() {
    UnkAmiiboSingleton_laf0d38* p = g_unk_717275c378;
    if (!p) {
        p = static_cast<UnkAmiiboSingleton_laf0d38*>(AllocateObject(0x18, 0x3f));
        fn_710002a028(p);
        g_unk_717275c378 = p;
    }
    return p;
}

// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline UnkAmiiboRewards_laf1044* Rewards() {
    UnkAmiiboRewards_laf1044* p = g_unk_717275c388;
    if (!p) {
        p = static_cast<UnkAmiiboRewards_laf1044*>(AllocateObject(1, 0x3f));
        fn_7100daf6d8(p);
        g_unk_717275c388 = p;
    }
    return p;
}

// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline UnkRumbleManager* RumbleManager() {
    UnkRumbleManager* manager = g_unk_7101d47348;
    if (!manager) {
        manager = static_cast<UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(manager);
        g_unk_7101d47348 = manager;
    }
    return manager;
}

// The pop-up messages, when there are any.
// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline UnkAmiiboMessages_laf0d38* Messages() {
    auto* ref = static_cast<UnkAmiiboGuiRef_laf0d38*>(g_unk_7101d47310->field_0x2258);
    return ref ? ref->messages : nullptr;
}

// Opens the message `text`; `on_close` is called when it closes.
// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline void ShowError(UnkAmiiboComposition_laf0d38* self, CStrId text,
                             void (*on_close)(UnkAmiiboComposition_laf0d38*), bool flag) {
    UnkAmiiboMessages_laf0d38* messages = Messages();
    if (flag)
        messages->field_0x2e3 = true;
    fn_7100b5fd9c(messages, text, UnkAmiiboCallback_laf0d38(self, on_close), !self->field_0x230, false);
}

// CLEANUP(steering): padding: the unit's unwritten 16 bytes of statics between the scan paths and their params
void fn_7100af1044(UnkAmiiboComposition_laf0d38* self, f32 dt) {
    fn_71011d8fe4(reinterpret_cast<UnkNewGameScreen*>(self), dt);
    UnkAmiiboSingleton_laf0d38* reader = Reader();
    fn_710002a074(reader, dt);

    // The message that is open closes once the figure is taken away.
    if (self->field_0x230 && !fn_710002a580(reader)) {
        fn_7100b6026c(reinterpret_cast<UnkPopUpComposition_ovb0085*>(Messages()), true);
        self->field_0x230 = false;
    }
    if (self->field_0x230 || fn_710002a5e4(reader))
        return;

    if (fn_710002a580(reader)) {
        fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(self->child), false);
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0278), self);
        {
            static CFilePathStrId s_path("generic/amiibo_scan.bnvib", true);
            static UnkRumbleTunableParams_lb6575c s_params;
            s_params.path = s_path;
            s_params.field_0x10 = 1;
            s_params.field_0x20[2] = 1.0f;
            s_params.field_0x34 = 0.1f;
            fn_7100074354(RumbleManager(), reinterpret_cast<const UnkRumbleParams*>(&s_params));
        }

        u32 figure = fn_710002a52c(reader);
        if (!fn_710002a5d4(reader))
            fn_7100af1bfc(reinterpret_cast<UnkComposition*>(self));
        switch (figure) {
        case 0:
            fn_7100daf6dc(Rewards(), 2);
            break;
        case 1:
            fn_7100daf6dc(Rewards(), 4);
            break;
        case 2:
            fn_7100daf6dc(Rewards(), 6);
            break;
        case 3:
            fn_7100daf6dc(Rewards(), 7);
            break;
        case 4:
            fn_7100daf6dc(Rewards(), 5);
            break;
        case 5:
            fn_7100daf6dc(Rewards(), 3);
            break;
        case 6:
            fn_7100daf6dc(Rewards(), 0);
            break;
        case 7:
            fn_7100daf6dc(Rewards(), 1);
            break;
        }
    }

    if (fn_710002a5d4(reader)) {
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0270), self);
        {
            static CFilePathStrId s_path("generic/amiibo_scan.bnvib", true);
            static UnkRumbleTunableParams_lb6575c s_params;
            s_params.path = s_path;
            s_params.field_0x10 = 1;
            s_params.field_0x20[2] = 1.0f;
            s_params.field_0x34 = 0.1f;
            fn_7100074354(RumbleManager(), reinterpret_cast<const UnkRumbleParams*>(&s_params));
        }

        if (fn_710002a5cc(reader)) {
            fn_710002a540(Reader());
            switch (fn_710002a5b4(reader)) {
            case 0x10:
                ShowError(self, CStrId("#ERROR_CODE_2115-0064", true),
                          reinterpret_cast<void (*)(UnkAmiiboComposition_laf0d38*)>(fn_7100af1e1c), true);
                break;
            case 0x11:
                ShowError(self, CStrId("#ERROR_CODE_2115-0080", true),
                          reinterpret_cast<void (*)(UnkAmiiboComposition_laf0d38*)>(fn_7100af1e1c), false);
                break;
            case 0x12:
                ShowError(self, CStrId("#ERROR_CODE_2115-0144", true), fn_7100af1d78, false);
                break;
            case 0x14:
                ShowError(self, CStrId("#ERROR_CODE_2115-0176", true), fn_7100af1d78, false);
                break;
            case 0x13:
                ShowError(self, CStrId("#ERROR_CODE_2115-0184", true), fn_7100af1d78, false);
                break;
            case 0x15:
                ShowError(self, CStrId("#GUI_AMIIBO_STATE_ERROR_READ", true), fn_7100af1d78, false);
                break;
            }
        }
    }
}
