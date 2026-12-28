// Unit 1452 (tools/tu_map.py): plays the animation whose key is the id table's (fn_7100031894) string id at
// +0x1298 on the owner's (fn_710097f1b8) animation (+0x220) through fn_7101176ea8, with the default time and
// blend, flags 0x10 (bit 0 from the caller's flag) and the mask of all timeline layers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1450.h"
#include "types.h"

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

struct UnkAnimOwner_l981aac {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;
};

void fn_7100981aac(UnkUnit1452_b56* self, bool flag) {
    u64 id = GameManagerIdTable().field_0x1298.data->Key();
    ActionBlendTime time = ActionInsertRequest::DefaultTime();
    AnimTimeRef start = ActionInsertRequest::DefaultStart();
    u32 mask = base::global::timeline::AllLayers().bits;
    UnkStruct_7101176ea8* animation = reinterpret_cast<UnkAnimOwner_l981aac*>(fn_710097f1b8(self))->animation;
    ActionInsertRequest req(id, time, start, flag ? 0x11u : 0x10u, mask);
    CAnimationComponent_SendActionRequestRecordToTrack(animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&req), 0xf4061ff25a2163d6);
}
