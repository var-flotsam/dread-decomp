// CSluggerSpitAttack's unit: a message handler; for the spit id, a kind-3 message moves to state 2 and
// aims with the owner's angles, a kind-1 message moves to state 4. Always returns true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CSluggerSpitAttack.h"
#include "game/UnkActor.h"
#include "game/UnkMessage.h"
#include "game/UnkPayload.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172707bf0;

struct UnkSluggerSpitAttack_b46a2;

struct UnkSluggerSpitMsg_l6c389c {
    u8 pad_0x0[0x8];
    UnkActor* actor;  // 0x8
    u8 pad_0x10[0x20];
    u32 state;  // 0x30
    u8 pad_0x34[0xd0 - 0x34];
    u32 field_0xd0;
    u32 field_0xd4;
};


bool fn_71006c389c(UnkSluggerSpitMsg_l6c389c* self, UnkMessage* message) {
    const CStrId* id = &CStrId::Empty();
    if (message->field_0x8) {
        UnkPayload* inner = message->field_0x8->field_0x10;
        id = inner ? &inner->field_0x38 : id;
    }
    base::global::StringPoolEntry* data = id->data;
    if (data == &g_string_pool->empty)
        return true;
    switch (message->field_0x0) {
    case 3:
        if (data == g_unk_7172707bf0.data && self->state != 2) {
            UnkActor* actor = self->actor;
            self->state = 2;
            base::math::Vector3 angles = reinterpret_cast<Transform*>(actor->field_0x38)->GetAngle();
            fn_71006c0e38(reinterpret_cast<UnkSluggerSpitAttack_b46a2*>(self), true, &angles);
            self->field_0xd4 = self->field_0xd0;
        }
        break;
    case 1:
        if (data == g_unk_7172707bf0.data && self->state != 4) {
            self->state = 4;
            fn_71006c2290(reinterpret_cast<UnkSluggerSpitAttack_l6c2290*>(self));
        }
        break;
    }
    return true;
}
