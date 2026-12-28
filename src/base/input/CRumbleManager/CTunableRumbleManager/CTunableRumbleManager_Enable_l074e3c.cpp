// The rumble manager's unit (tools/tu_map.py unit 51, base::input::CRumbleManager::CTunableRumbleManager):
// sets the enabled flag at +0x2209 and, when it is cleared (disabled), fades out (0.2 s) every effect playing on any
// channel.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/input/UnkRumbleChannels.h"
#include "base/input/UnkRumbleManager.h"
#include "game/UnkTU50.h"
#include "types.h"

struct UnkRumbleEffect_l074e3c {
    u8 pad_0x0[0x54];
    u32 channel;  // 0x54
};

struct UnkTunableRumbleManager_l074e3c {
    u8 pad_0x0[0x2158];
    base::global::CRntVector<UnkRumbleEffect_l074e3c*> effects;  // 0x2158
    u8 pad_0x2180[0x2209 - 0x2180];
    bool enabled;  // 0x2209
};
static_assert(__builtin_offsetof(UnkTunableRumbleManager_l074e3c, enabled) == 0x2209, "layout");

// The manager as this function reads it (base/input/UnkRumbleManager.h spells out only its constructor's view).
void fn_7100074e3c(base::input::UnkRumbleManager* manager, bool enabled) {
    auto* self = reinterpret_cast<UnkTunableRumbleManager_l074e3c*>(manager);
    if (self->enabled == enabled)
        return;
    self->enabled = enabled;
    if (enabled)
        return;
    const UnkRumbleChannels channels = UnkRumbleChannelsAll();
    UnkRumbleEffect_l074e3c** it = self->effects.data;
    UnkRumbleEffect_l074e3c** end = it + self->effects.count;
    for (; it != end; ++it) {
        UnkRumbleEffect_l074e3c* effect = *it;
        u32 bit = 1u << effect->channel;
        if (channels.bits & bit)
            fn_7100072328(effect, 0.2f, 0.0f);
    }
}
