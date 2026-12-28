// CSamusAirMovementState::CParams unit (tools/tu_map.py, unit 1455): builds a request, asks fn_710098abc0
// with the update context's three words at +0xc4/+0xd4/+0xe4 and, when that holds, passes the request on
// (fn_710098ae04).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/CSamusAirMovementState/CParams.h"
#include "game/CSamusAirMovementState/UnkAirConfig_l989278.h"
#include "game/CSamusAirMovementState/UnkAirGrab_l989278.h"
#include "game/CSamusAirMovementState/UnkAirMachine_l989278.h"
#include "game/CSamusAirMovementState/UnkAirMovement_l989278.h"
#include "game/CSamusAirMovementState/UnkAirOwner_l989278.h"
#include "game/CSamusAirMovementState/UnkAirState_l989278.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkTU1455.h"
#include "types.h"

// The update context: its first word is the frame's dt; three words further on are read here.
struct UnkAirUpdate_l989ba4 {
    f32 dt;
    u8 pad_0x4[0xc4 - 0x4];
    u32 field_0xc4;
    u8 pad_0xc8[0xd4 - 0xc8];
    u32 field_0xd4;
    u8 pad_0xd8[0xe4 - 0xd8];
    u32 field_0xe4;
};

struct UnkAirTarget_B71a6;

bool fn_710098abc0(UnkAirState_l989278* self, const UnkAirWords_B71a6* words, UnkAirRequest_B71a6* req, bool a,
                   bool b);

void fn_7100989ba4(UnkAirState_l989278* self, const f32* dt) {
    const auto* update = reinterpret_cast<const UnkAirUpdate_l989ba4*>(dt);
    UnkAirRequest_B71a6 req;
    u32 a = update->field_0xc4, b = update->field_0xd4, c = update->field_0xe4;
    UnkAirWords_B71a6 words;
    words.a = a;
    words.b = b;
    words.c = c;
    if (fn_710098abc0(self, &words, &req, false, false))
        fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->machine), &req);
}
