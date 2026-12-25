// Unit 1428 (CMorphBallMovement's neighbourhood): plays the animation whose id is the id table's slot at
// +0x1d78 on the owner's (+0x30) animation (+0x220), with the time at 0x710164b968 and insert flag 2 set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/CAnimationComponent.h"
#include "types.h"

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

struct UnkPlayOwner_l94fb00 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkPlay_l94fb00 {
    u8 pad_0x0[0x30];
    UnkPlayOwner_l94fb00* owner;  // 0x30
};

void fn_710094fb00(UnkPlay_l94fb00* self) {
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    request.action = GameManagerIdTable().field_0x1d78.data->Key();
    request.time = g_action_blend_time_zero;
    request.insertFlags.bits |= 2;
    CAnimationComponent_SendActionRequestRecordToTrack(self->owner->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                  0xf4061ff25a2163d6);
}
