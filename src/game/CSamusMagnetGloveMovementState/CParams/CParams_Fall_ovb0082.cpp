// In the CSamusMagnetGloveMovementState::CParams unit: fn_71009a9434 builds the fall request (the reflected
// params with the wall or ceiling track id), lets the current CCharClassTweakFallActionTrack fill it in, forces
// flag bit 0 and the time descriptor g_action_blend_time_zero, and passes it to the target at +0x8 (fn_710098ae04).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStateParams.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTrackOwner_ovb0082.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "types.h"

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

struct UnkTrackId_ovb0082 {
    u64 hash;
    UnkTrackId_ovb0082(u64 h) : hash(h) {}
    UnkTrackId_ovb0082(const UnkTrackId_ovb0082& other) : hash(other.hash) {}
};

struct UnkMagnetFallState_ovb0082 {
    u8 unk_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 unk_0x10[0x20];
    UnkTrackOwner_ovb0082* owner;  // 0x30
    u8 unk_0x38[0x188];
    s32 surface;  // 0x1c0
};

void fn_71009a9434(UnkMagnetFallState_ovb0082* self) {
    UnkTrackId_ovb0082 ceiling(0x519ba7a1e35e9102);
    UnkTrackId_ovb0082 wall(0xbf7cd046ae83b513);
    UnkStateParams req(g_unk_7101a22ce8 + 0x10);
    req.request.action = (self->surface == 0 ? ceiling : wall).hash;
    UnkTrackQuery query = {fn_7100d2fa08(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    u32 flags;
    if (query.result) {
        reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(&req.request);
        flags = req.request.insertFlags.bits | 1;
    } else {
        flags = 1;
    }
    reinterpret_cast<u32*>(&req.field_0x3c)[1] = 0;
    req.request.time = g_action_blend_time_zero;
    req.request.insertFlags.bits = flags;
    fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
}
