// CSamusStandMovementState::CParams' unit: for kind 1 or 2, hands the movement at +0x38 an action request for
// the id table's slot +0xaf8 or +0xb00, with the default time and start. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

struct UnkMove_b152;
struct UnkRequest_7101176ea8;
bool fn_71009e8218(UnkMove_b152* self, const UnkRequest_7101176ea8* request, bool flag);

struct UnkStandState_ovb0103 {
    u8 pad_0x0[0x38];
    UnkMove_b152* movement;  // 0x38
};

// The id table's two slots this unit reads, which the shared layout does not name.
struct UnkStandIds_l9b4688 {
    u8 pad_0x0[0xaf8];
    base::global::CStrId field_0xaf8;
    base::global::CStrId field_0xb00;
};

void fn_71009b4688(UnkStandState_ovb0103* self, u32 kind) {
    switch (kind) {
    case 1: {
        UnkMove_b152* movement = self->movement;
        ActionInsertRequest request(
            reinterpret_cast<const UnkStandIds_l9b4688&>(GameManagerIdTable()).field_0xaf8.data->Key(),
            ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(), 0,
            base::global::timeline::AllLayers().bits);
        fn_71009e8218(movement, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), false);
        break;
    }
    case 2: {
        UnkMove_b152* movement = self->movement;
        ActionInsertRequest request(
            reinterpret_cast<const UnkStandIds_l9b4688&>(GameManagerIdTable()).field_0xb00.data->Key(),
            ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(), 0,
            base::global::timeline::AllLayers().bits);
        fn_71009e8218(movement, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), false);
        break;
    }
    }
}
