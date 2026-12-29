// CEmmyGrabSamusAttack's unit: plays the "grab hand two" vibration on the attack's owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/UnkDefaultRumbleParams.h"
#include "game/UnkHandle.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkHandleTarget;
struct UnkEntityWithSound;
struct UnkRumbleParams;
UnkHandle fn_7100d7c650(UnkEntityWithSound* self, const UnkRumbleParams* params, bool a, bool b, bool c);

struct UnkEmmyGrabAttack_l50ed80 {
    u8 pad_0x0[0x8];
    UnkEntityWithSound* owner;
};

void CEmmyGrabSamusAttack_PlayGrabHandTwoRumble(UnkEmmyGrabAttack_l50ed80* self) {
    static CFilePathStrId s_path("actors/emmy/grabhandtwo_emmy_01.bnvib", true);
    UnkDefaultRumbleParams params;
    params.field_0x10 = 3;
    params.path = s_path;
    params.field_0x28 = 2.0f;
    fn_7100d7c650(self->owner, reinterpret_cast<const UnkRumbleParams*>(&params), false, true, true);
}
