// GUI::CSprite: reflected setter that hands the given string id to the sprite as its image.
// Returns a status record {0, 0, 2, 1}. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkSetStatus.h"
#include "game/UnkValueArg.h"
#include "types.h"

using base::global::CStrId;

struct UnkSpriteHolder {
    u8 pad_0x0[0x8];
    UnkGuiDisplayObject* sprite;
};

UnkSetStatus fn_71011fa9d4(void* self, UnkSpriteHolder* holder, UnkValueArg* const* arg) {
    UnkGuiDisplayObject* sprite = holder->sprite;
    fn_71011f8bdc(sprite, (*arg)->Get<CStrId>());
    UnkSetStatus status;
    status.field_0x0 = 0;
    status.field_0x8 = 0;
    status.field_0x10 = 2;
    status.field_0x14 = 1;
    return status;
}
