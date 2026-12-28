// GUI::CRumbleTunableButton's unit: sets the button up (rumble flag from the manager, overridden by the
// saved "RumbleTunable" user data setting) and sets its "on"/"off" label.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "game/CBlackboard.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CLabel.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2768.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::input::UnkRumbleManager;

using UnkGuiObj = UnkGuiDisplayObject;
// As src/game/GUI/CMissionLog/CMissionLog_Lifecycle_ovb0079.cpp declares it: the button's label.
struct UnkMissionLogButton_ovb0079;

struct UnkRumbleTunableButton_ovb0085 {
    u8 unk_0x0[0x2a1];
    bool enabled;  // 0x2a1
};

// The manager's flags at +0x2208 (the header has them as one u16 for now): the second says whether
// rumble is enabled.
struct UnkRumbleManagerFlags_l06cea8 {
    u8 pad_0x0[0x2209];
    bool enabled;  // 0x2209
};

// The button's base setup.

static inline UnkGuiObj* Label(UnkRumbleTunableButton_ovb0085* self) {
    return fn_71011c08dc(reinterpret_cast<UnkMissionLogButton_ovb0079*>(self));
}

static inline UnkRumbleManager* RumbleManager() {
    UnkRumbleManager* manager = g_unk_7101d47348;
    if (!manager) {
        manager = static_cast<UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(manager);
        g_unk_7101d47348 = manager;
    }
    return manager;
}

void fn_7100b654d0(UnkRumbleTunableButton_ovb0085* self) {
    fn_71011bf3a0(self);
    self->enabled = reinterpret_cast<UnkRumbleManagerFlags_l06cea8*>(RumbleManager())->enabled;
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    CBlackboard* blackboard = fn_710120384c(owner);
    if (fn_71010474f4(blackboard, CStrId("USER_DATA", true), CStrId("RumbleTunable", true))) {
        bool* out = &self->enabled;
        {
            CStrId section("USER_DATA", true);
            CStrId name("RumbleTunable", true);
            if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
                fn_710006d11c(s, &name, out);
        }
        fn_7100074e3c(RumbleManager(), *out);
    }
    bool enabled = self->enabled;
    UnkGuiObj* label = Label(self);
    if (enabled)
        fn_71011ec424(label, CRntString("#GUI_OPTIONS_LABEL_RUMBLE_ON"));
    else
        fn_71011ec424(label, CRntString("#GUI_OPTIONS_LABEL_RUMBLE_OFF"));
    fn_71011cd5a0(Label(self));
}
