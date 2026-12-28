// A message handler: for a message that carries a non-empty string id (the one in the message's
// payload, or the default id), runs fn_710038cd5c when a kind-1 message's id is the one stored at
// +0x70, or when a kind-2 message arrives while the owner's attack at +0x220 is a graze track.
// Always returns 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMessage.h"
#include "game/UnkPayload.h"
#include "game/behaviortree/CInPathPatrolAction.h"
#include "types.h"

using base::global::CStrId;

using UnkAttack = UnkAnimationComponent;

struct UnkOwner {
    u8 pad_0x0[0x38];
    u8 field_0x38[1];
    u8 pad_0x39[0x1e7];
    UnkAttack* field_0x220;
};

struct UnkHandler_38d520 {
    u8 pad_0x0[0x18];
    UnkOwner* field_0x18;
    u8 pad_0x20[0x50];
    base::global::StringPoolEntry* field_0x70;
};

u32 fn_710038d520(UnkHandler_38d520* self, UnkMessage* message) {
    const CStrId* id = &base::global::CStrId::Empty();
    if (message->field_0x8) {
        UnkPayload* inner = message->field_0x8->field_0x10;
        id = inner ? &reinterpret_cast<UnkPayload*>(inner)->field_0x38 : id;
    }
    base::global::StringPoolEntry* data = id->data;
    if (data == &g_string_pool->empty)
        return 1;
    u32 kind = message->field_0x0;
    if (kind != 2) {
        if (kind != 1 || data != self->field_0x70)
            return 1;
    } else {
        UnkAttack* attack = self->field_0x18->field_0x220;
        if (!attack || !fn_710117b348(attack, fn_7100c219b8()))
            return 1;
    }
    fn_710038cd5c(self);
    return 1;
}
