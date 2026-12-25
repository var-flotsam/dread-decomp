// CSamusStandMovementState::CParams unit: for kind 1 or 2, has the movement play the id table's action for that kind,
// with the default time and start.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

struct UnkMove_b152;
struct UnkRequest_7101176ea8;
bool fn_71009e8218(UnkMove_b152* self, const UnkRequest_7101176ea8* request, bool flag);

struct UnkStandOwner_ovb0103;
struct UnkStandMovement_ovb0103;
struct UnkStandState_ovb0103 {
    u8 pad_0x0[0x30];
    UnkStandOwner_ovb0103* owner;  // 0x30
    UnkStandMovement_ovb0103* movement;  // 0x38
    u8 pad_0x40[0x194 - 0x40];
    f32 field_0x194;
    u8 pad_0x198[0x1a0 - 0x198];
    f32 field_0x1a0;
};

// The id table's two slots this unit reads, which the shared layout does not name.
struct UnkStandIds_l9b4688 {
    u8 pad_0x0[0xaf8];
    CStrId field_0xaf8;
    CStrId field_0xb00;
};

static inline const UnkStandIds_l9b4688& StandIds() {
    return reinterpret_cast<const UnkStandIds_l9b4688&>(GameManagerIdTable());
}

// Plays the action on the movement, with the default time and start.
static inline void Play(UnkStandMovement_ovb0103* movement, const CStrId& action) {
    alignas(ActionInsertRequest) u8 storage[sizeof(ActionInsertRequest)];
    const UnkRequest_7101176ea8* request = reinterpret_cast<const UnkRequest_7101176ea8*>(storage);
    new (storage) ActionInsertRequest(action.data->Key(), ActionInsertRequest::DefaultTime(),
                                      ActionInsertRequest::DefaultStart(), 0, base::global::timeline::AllLayers().bits);
    fn_71009e8218(reinterpret_cast<UnkMove_b152*>(movement), request, false);
}

void fn_71009b4688(UnkStandState_ovb0103* self, u32 kind) {
    switch (kind) {
    case 1:
        Play(self->movement, StandIds().field_0xaf8);
        break;
    case 2:
        Play(self->movement, StandIds().field_0xb00);
        break;
    }
}
